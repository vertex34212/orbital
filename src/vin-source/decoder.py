"""Сервис оркестрации валидации, декодирования и анализа VIN."""

import logging

from sqlalchemy.ext.asyncio import AsyncSession

from vin_checker.adapters.base import BaseSourceAdapter
from vin_checker.core.privacy import mask_vin
from vin_checker.domain.entities import VehicleReport
from vin_checker.domain.enums import MarketRegion, RecallCheckType, SourceStatus
from vin_checker.domain.vin import VIN
from vin_checker.infrastructure.db.repository import DatabaseRepository

logger = logging.getLogger("vin_checker.services.decoder")


def _is_cacheable(report: VehicleReport) -> bool:
    """Не сохраняет и не возвращает из кэша отчёты с ошибками источника."""
    return (
        report.specification_status == SourceStatus.SUCCESS
        and report.is_specification_available
        and report.recalls_status
        in {SourceStatus.SUCCESS, SourceStatus.NOT_FOUND, SourceStatus.NOT_SUPPORTED}
    )


class VINDecoderService:
    """Сервис декодирования транспортного средства."""

    def __init__(self, primary_adapter: BaseSourceAdapter) -> None:
        if primary_adapter is None:
            raise ValueError("primary_adapter is required and cannot be None")
        self._adapter = primary_adapter

    async def decode(
        self,
        raw_vin: str,
        db_session: AsyncSession | None = None,
        db_repo: DatabaseRepository | None = None,
    ) -> VehicleReport:
        """Валидирует VIN и формирует отчет со спецификацией и отзывами.

        Проверяет наличие отчета в кэше базы данных перед сетевым обращением.
        """
        # 1. Доменная валидация
        vin = VIN.parse(raw_vin, strict_north_america=True)

        # 2. Проверка локального кэша
        if db_session is not None and db_repo is not None:
            cached_report = await db_repo.get_cached_report(db_session, vin.value)
            if cached_report is not None and _is_cacheable(cached_report):
                logger.info("Отчет для VIN %s получен из локального кэша БД", mask_vin(vin.value))
                return cached_report

        report = VehicleReport(vin=vin)

        # 3. Получение технических характеристик
        try:
            spec, spec_status = await self._adapter.fetch_specification(vin)
            report.specification = spec
            report.specification_status = spec_status
            report.sources_statuses[self._adapter.source_name] = spec_status
        except Exception as exc:
            logger.error("Ошибка получения спецификации для VIN %s: %s", mask_vin(vin.value), exc)
            report.specification_status = SourceStatus.ERROR
            report.sources_statuses[self._adapter.source_name] = SourceStatus.ERROR
            report.warning_notes.append(
                "Не удалось получить технические характеристики из-за сбоя внешнего сервиса."
            )

        # 4. Получение отзывных кампаний безопасности
        try:
            recalls, recalls_status, check_type = await self._adapter.fetch_recalls(
                vin, report.specification
            )
            report.recalls = recalls
            report.recalls_status = recalls_status
            report.recall_check_type = check_type
        except Exception as exc:
            logger.warning("Ошибка получения отзывов для VIN %s: %s", mask_vin(vin.value), exc)
            report.recalls_status = SourceStatus.ERROR
            report.recall_check_type = RecallCheckType.UNAVAILABLE

        # 5. Анализ доменных предупреждений
        self._analyze_warnings(report)

        # 6. Сохранение успешного результата в кэш БД
        if db_session is not None and db_repo is not None and _is_cacheable(report):
            try:
                await db_repo.save_report_to_cache(db_session, report)
                logger.debug("Отчет для VIN %s успешно закэширован", mask_vin(vin.value))
            except Exception as exc:
                logger.warning("Не удалось сохранить отчет в кэш: %s", exc)

        return report

    @staticmethod
    def _analyze_warnings(report: VehicleReport) -> None:
        """Формирует важные примечания и предупреждения о расхождениях."""
        vin = report.vin

        # Предупреждение о контрольной цифре для европейских/азиатских рынков
        if vin.market_region != MarketRegion.NORTH_AMERICA and not vin.is_check_digit_valid:
            report.warning_notes.append(
                "ℹ️ Контрольный символ (9-я позиция) не совпадает с формулой расчета США/Канады. "
                "Для автомобилей европейского и азиатского рынков это допустимо согласно стандарту ISO 3779."
            )

        # Сверка модельного года по 10-й позиции с официальным ответом API
        if report.specification and report.specification.model_year and vin.estimated_model_year:
            # Цикл ISO 3779 повторяется раз в 30 лет (например, 1984 и 2014)
            diff = abs(report.specification.model_year - vin.estimated_model_year)
            if diff != 0 and diff != 30:
                report.warning_notes.append(
                    f"⚠️ Внимание: Заявленный модельный год по базе данных ({report.specification.model_year}) "
                    f"отличается от закодированного в 10-м символе VIN ({vin.estimated_model_year})."
                )
