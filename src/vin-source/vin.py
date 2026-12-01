"""Модель валидации и парсинга VIN-кода (ISO 3779 / ISO 3780)."""

import re
from dataclasses import dataclass

from vin_checker.domain.enums import MarketRegion
from vin_checker.domain.exceptions import CheckDigitMismatchError, InvalidVINFormatError

# Весовые коэффициенты позиций с 1 по 17
_VIN_WEIGHTS = (8, 7, 6, 5, 4, 3, 2, 10, 0, 9, 8, 7, 6, 5, 4, 3, 2)

# Числовые эквиваленты символов по стандарту FMVSS 115 / ISO 3779
_CHAR_VALUES: dict[str, int] = {
    "0": 0,
    "1": 1,
    "2": 2,
    "3": 3,
    "4": 4,
    "5": 5,
    "6": 6,
    "7": 7,
    "8": 8,
    "9": 9,
    "A": 1,
    "B": 2,
    "C": 3,
    "D": 4,
    "E": 5,
    "F": 6,
    "G": 7,
    "H": 8,
    "J": 1,
    "K": 2,
    "L": 3,
    "M": 4,
    "N": 5,
    "P": 7,
    "R": 9,
    "S": 2,
    "T": 3,
    "U": 4,
    "V": 5,
    "W": 6,
    "X": 7,
    "Y": 8,
    "Z": 9,
}

# Маппинг модельных годов для рынка Северной Америки (FMVSS 115 / 49 CFR 565)
# 7-й знак цифровой -> цикл 1980–2009; 7-й знак буквенный -> цикл 2010–2039
_YEAR_MAP_1980_2009: dict[str, int] = {
    "A": 1980,
    "B": 1981,
    "C": 1982,
    "D": 1983,
    "E": 1984,
    "F": 1985,
    "G": 1986,
    "H": 1987,
    "J": 1988,
    "K": 1989,
    "L": 1990,
    "M": 1991,
    "N": 1992,
    "P": 1993,
    "R": 1994,
    "S": 1995,
    "T": 1996,
    "V": 1997,
    "W": 1998,
    "X": 1999,
    "Y": 2000,
    "1": 2001,
    "2": 2002,
    "3": 2003,
    "4": 2004,
    "5": 2005,
    "6": 2006,
    "7": 2007,
    "8": 2008,
    "9": 2009,
}

_YEAR_MAP_2010_2039: dict[str, int] = {
    "A": 2010,
    "B": 2011,
    "C": 2012,
    "D": 2013,
    "E": 2014,
    "F": 2015,
    "G": 2016,
    "H": 2017,
    "J": 2018,
    "K": 2019,
    "L": 2020,
    "M": 2021,
    "N": 2022,
    "P": 2023,
    "R": 2024,
    "S": 2025,
    "T": 2026,
    "V": 2027,
    "W": 2028,
    "X": 2029,
    "Y": 2030,
    "1": 2031,
    "2": 2032,
    "3": 2033,
    "4": 2034,
    "5": 2035,
    "6": 2036,
    "7": 2037,
    "8": 2038,
    "9": 2039,
}


@dataclass(frozen=True)
class VIN:
    """Иммутабельный Value Object, представляющий верифицированный VIN-код."""

    value: str
    wmi: str
    vds: str
    vis: str
    check_digit: str
    calculated_check_digit: str
    is_check_digit_valid: bool
    market_region: MarketRegion
    estimated_model_year: int | None

    @classmethod
    def parse(cls, raw_vin: str, strict_north_america: bool = True) -> "VIN":
        """Парсит и валидирует сырую строку VIN.

        Args:
            raw_vin: Строка с кодом от пользователя.
            strict_north_america: Если True, для автомобилей рынка США/Канады/Мексики
                несовпадение контрольной цифры вызывает CheckDigitMismatchError.

        Returns:
            Экземпляр VIN с разобранными сегментами.

        Raises:
            InvalidVINFormatError: При нарушении длины или наличии недопустимых символов.
            CheckDigitMismatchError: Если контрольная цифра авто из США не совпала.
        """
        # 1. Очистка и нормализация
        cleaned = re.sub(r"[\s\-_]+", "", raw_vin).upper()

        if len(cleaned) != 17:
            raise InvalidVINFormatError(
                f"VIN должен содержать ровно 17 символов. Получено: {len(cleaned)}.",
                raw_vin=raw_vin,
            )

        # 2. Проверка на запрещенные буквы I, O, Q
        invalid_chars = [ch for ch in ("I", "O", "Q") if ch in cleaned]
        if invalid_chars:
            chars_str = ", ".join(f"'{ch}'" for ch in invalid_chars)
            raise InvalidVINFormatError(
                f"VIN содержит недопустимые символы ({chars_str}). "
                "По стандарту ISO 3779 буквы I, O, Q запрещены для предотвращения путаницы с 1 и 0.",
                raw_vin=raw_vin,
            )

        # 3. Проверка допустимого алфавита [A-HJ-NPR-Z0-9]
        if not re.fullmatch(r"^[A-HJ-NPR-Z0-9]{17}$", cleaned):
            raise InvalidVINFormatError(
                "VIN содержит недопустимые спецсимволы или нелатинские буквы.",
                raw_vin=raw_vin,
            )

        # 4. Расчет сегментов
        wmi = cleaned[0:3]
        vds = cleaned[3:9]
        vis = cleaned[9:17]
        check_digit = cleaned[8]

        # 5. Определение географического региона
        market_region = cls._detect_market_region(wmi)

        # 6. Расчет контрольного знака
        calculated_check_digit = cls._calculate_check_digit(cleaned)
        is_check_digit_valid = check_digit == calculated_check_digit

        # 7. Контроль для рынка Северной Америки (решение 1-А)
        if strict_north_america and market_region == MarketRegion.NORTH_AMERICA:
            if not is_check_digit_valid:
                raise CheckDigitMismatchError(
                    vin=cleaned,
                    expected_digit=calculated_check_digit,
                    actual_digit=check_digit,
                )

        estimated_model_year = cls._estimate_model_year(
            vin=cleaned,
            market_region=market_region,
        )

        return cls(
            value=cleaned,
            wmi=wmi,
            vds=vds,
            vis=vis,
            check_digit=check_digit,
            calculated_check_digit=calculated_check_digit,
            is_check_digit_valid=is_check_digit_valid,
            market_region=market_region,
            estimated_model_year=estimated_model_year,
        )

    @staticmethod
    def _estimate_model_year(vin: str, market_region: MarketRegion) -> int | None:
        """Определяет модельный год по 10-й позиции с учетом применимости по рынкам.

        Правило 7-й позиции (цифра -> 1980–2009, буква -> 2010–2039) стандартизировано
        только для рынка Северной Америки (FMVSS 115 / 49 CFR 565).
        Для остальных рынков (ISO 3779) 10-я позиция необязательна, а правило 7-й позиции
        не является универсальным, поэтому возвращается None во избежание ложной точности.
        """
        if market_region != MarketRegion.NORTH_AMERICA:
            return None

        seventh_char = vin[6]
        tenth_char = vin[9]
        if seventh_char.isdigit():
            return _YEAR_MAP_1980_2009.get(tenth_char)
        return _YEAR_MAP_2010_2039.get(tenth_char)

    @staticmethod
    def _calculate_check_digit(vin: str) -> str:
        """Вычисляет контрольную цифру по модулю 11 со стандартными весами."""
        total_sum = sum(
            _CHAR_VALUES[char] * weight for char, weight in zip(vin, _VIN_WEIGHTS, strict=True)
        )
        remainder = total_sum % 11
        return "X" if remainder == 10 else str(remainder)

    @staticmethod
    def _detect_market_region(wmi: str) -> MarketRegion:
        """Определяет географический регион происхождения по коду WMI (первый символ)."""
        first = wmi[0]
        if first in ("1", "2", "3", "4", "5"):
            return MarketRegion.NORTH_AMERICA
        if first in ("S", "T", "U", "V", "W", "X", "Y", "Z"):
            return MarketRegion.EUROPE
        if first in ("J", "K", "L", "M", "N", "P", "R"):
            return MarketRegion.ASIA
        if first in ("6", "7"):
            return MarketRegion.OCEANIA
        if first in ("8", "9"):
            return MarketRegion.SOUTH_AMERICA
        if first in ("A", "B", "C", "D", "E", "F", "G", "H"):
            return MarketRegion.AFRICA
        return MarketRegion.UNKNOWN
