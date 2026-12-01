#include "functions_internal.h"

// Модуль содержит операции, связанные с курсами валют.

// Возвращает курс конкретной валюты из записи Rate.
double getRate(const Rate& r, const string& cur) {
    if (cur == "EUR") return r.eur;
    if (cur == "USD") return r.usd;
    if (cur == "RUB") return r.rub;
    if (cur == "UAH") return r.uah;
    if (cur == "RON") return r.ron;
    return -1.0;
}

// Ищет курс по дате. nullptr означает, что дата не найдена.
const Rate* findRate(const vector<Rate>& rates, const string& date) {
    for (const Rate& r : rates)
        if (r.date == date) return &r;
    return nullptr;
}

// Пункт меню 3: добавляет новый курс и сразу сохраняет файл.
void addRate(vector<Rate>& rates) {
    Rate r;
    cout << "\n=== ДОБАВЛЕНИЕ КУРСА ВАЛЮТ ===\n";
    if (!readDate("Дата (ДД.ММ.ГГГГ): ", r.date)) return;
    if (findRate(rates, r.date) != nullptr) {
        cout << "Ошибка: курс за эту дату уже существует.\n";
        return;
    }

    if (!readPositiveDouble("Курс EUR (MDL): ", r.eur)) return;
    if (!readPositiveDouble("Курс USD (MDL): ", r.usd)) return;
    if (!readPositiveDouble("Курс RUB (MDL): ", r.rub)) return;
    if (!readPositiveDouble("Курс UAH (MDL): ", r.uah)) return;
    if (!readPositiveDouble("Курс RON (MDL): ", r.ron)) return;

    rates.push_back(r);
    saveRates(rates);
    cout << "Курс добавлен.\n";
}

// Пункт меню 5: удаляет курс по дате.
void deleteRateByDate(vector<Rate>& rates) {
    string date;
    cout << "\n=== УДАЛЕНИЕ КУРСА ===\n";
    if (!readDate("Введите дату (ДД.ММ.ГГГГ): ", date)) return;

    // Собираем новый список без удаляемой даты.
    vector<Rate> updated;
    for (const Rate& r : rates)
        if (r.date != date) updated.push_back(r);

    // Если размер стал меньше, значит запись была найдена и удалена.
    if (updated.size() < rates.size()) {
        rates = updated;
        saveRates(rates);
        cout << "Курс за " << date << " удалён.\n";
    } else {
        cout << "Курс за " << date << " не найден.\n";
    }
}

// Пункт меню 7: находит курс по дате и заменяет его значения.
void editRateByDate(vector<Rate>& rates) {
    string date;
    cout << "\n=== ИЗМЕНЕНИЕ КУРСА ===\n";
    if (!readDate("Введите дату (ДД.ММ.ГГГГ): ", date)) return;

    for (Rate& r : rates) {
        if (r.date != date) continue;

        // Показываем текущую запись, чтобы пользователь видел, что меняет.
        cout << "Текущие значения:\n";
        printRateHeader();
        printRate(r);

        Rate updated = r;
        if (!readPositiveDouble("Новый EUR: ", updated.eur)) return;
        if (!readPositiveDouble("Новый USD: ", updated.usd)) return;
        if (!readPositiveDouble("Новый RUB: ", updated.rub)) return;
        if (!readPositiveDouble("Новый UAH: ", updated.uah)) return;
        if (!readPositiveDouble("Новый RON: ", updated.ron)) return;

        r = updated;
        saveRates(rates);
        cout << "Курс обновлён.\n";
        return;
    }

    cout << "Курс за " << date << " не найден.\n";
}

// Пункт меню 12: считает средний курс выбранной валюты по всем датам.
void showAverageRate(const vector<Rate>& rates) {
    cout << "\n=== СРЕДНИЙ КУРС ВАЛЮТЫ ===\n";
    if (rates.empty()) {
        cout << "Нет данных о курсах.\n";
        return;
    }

    string cur;
    if (!readCurrency("Выберите валюту (EUR/USD/RUB/UAH/RON): ", cur)) return;

    double sum = 0.0;
    for (const Rate& r : rates) {
        double val = getRate(r, cur);
        if (val < 0) {
            cout << "Неизвестная валюта: " << cur << "\n";
            return;
        }
        sum += val;
    }

    cout << fixed << setprecision(4)
         << "Средний курс " << cur << ": " << sum / rates.size() << " MDL\n";
}
