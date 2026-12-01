#include "functions_internal.h"

// Модуль содержит операции, связанные с транзакциями обмена.

// Пункт меню 4: добавляет новую транзакцию и сразу сохраняет файл.
void addTransaction(vector<Transaction>& txs) {
    Transaction t;
    cout << "\n=== ДОБАВЛЕНИЕ ТРАНЗАКЦИИ ===\n";
    if (!readPositiveInt("Код транзакции: ", t.code)) return;
    for (const Transaction& existing : txs) {
        if (existing.code == t.code) {
            cout << "Ошибка: транзакция с таким кодом уже существует.\n";
            return;
        }
    }

    if (!readDate("Дата (ДД.ММ.ГГГГ): ", t.date)) return;
    if (!readCurrency("Валюта (EUR/USD/RUB/UAH/RON): ", t.currency)) return;
    if (!readPositiveDouble("Сумма: ", t.amount)) return;

    txs.push_back(t);
    saveTransactions(txs);
    cout << "Транзакция добавлена.\n";
}

// Пункт меню 6: удаляет транзакцию по уникальному коду.
void deleteTransactionByCode(vector<Transaction>& txs) {
    int code;
    cout << "\n=== УДАЛЕНИЕ ТРАНЗАКЦИИ ===\n";
    if (!readPositiveInt("Введите код транзакции: ", code)) return;

    // Собираем новый список без транзакции с выбранным кодом.
    vector<Transaction> updated;
    for (const Transaction& t : txs)
        if (t.code != code) updated.push_back(t);

    // Если размер стал меньше, значит нужная транзакция была найдена.
    if (updated.size() < txs.size()) {
        txs = updated;
        saveTransactions(txs);
        cout << "Транзакция " << code << " удалена.\n";
    } else {
        cout << "Транзакция с кодом " << code << " не найдена.\n";
    }
}

// Пункт меню 8: находит транзакцию по коду и заменяет её данные.
void editTransactionByCode(vector<Transaction>& txs) {
    int code;
    cout << "\n=== ИЗМЕНЕНИЕ ТРАНЗАКЦИИ ===\n";
    if (!readPositiveInt("Введите код транзакции: ", code)) return;

    for (Transaction& t : txs) {
        if (t.code != code) continue;

        // Перед изменением показываем текущие значения.
        cout << "Текущие значения:\n";
        printTxHeader();
        printTx(t);

        Transaction updated = t;
        if (!readDate("Новая дата: ", updated.date)) return;
        if (!readCurrency("Новая валюта: ", updated.currency)) return;
        if (!readPositiveDouble("Новая сумма: ", updated.amount)) return;

        t = updated;
        saveTransactions(txs);
        cout << "Транзакция обновлена.\n";
        return;
    }

    cout << "Транзакция с кодом " << code << " не найдена.\n";
}

// Пункт меню 10: выводит копию списка, отсортированную по сумме.
void showTransactionsSortedByAmount(const vector<Transaction>& txs) {
    cout << "\n=== ТРАНЗАКЦИИ (по убыванию суммы) ===\n";
    if (txs.empty()) {
        cout << "Нет данных.\n";
        return;
    }

    vector<Transaction> sorted = txs;
    // Сортируем копию, чтобы исходный порядок транзакций в памяти не менялся.
    for (size_t i = 0; i < sorted.size(); i++)
        for (size_t j = i + 1; j < sorted.size(); j++)
            if (sorted[j].amount > sorted[i].amount)
                swap(sorted[i], sorted[j]);

    printTxHeader();
    for (const Transaction& t : sorted) printTx(t);
}

// Пункт меню 11: группирует суммы по датам и ищет дату с минимальным итогом.
void showDateWithMinTotal(const vector<Transaction>& txs) {
    cout << "\n=== ДАТА С МИНИМАЛЬНОЙ СУММОЙ ТРАНЗАКЦИЙ ===\n";
    if (txs.empty()) {
        cout << "Нет данных.\n";
        return;
    }

    vector<string> dates;
    vector<double> totals;
    for (const Transaction& t : txs) {
        // dates[i] и totals[i] связаны по индексу: дата и её накопленная сумма.
        bool found = false;
        for (size_t i = 0; i < dates.size(); i++)
            if (dates[i] == t.date) {
                totals[i] += t.amount;
                found = true;
                break;
            }

        if (!found) {
            dates.push_back(t.date);
            totals.push_back(t.amount);
        }
    }

    // После группировки ищем самый маленький итог.
    size_t minIdx = 0;
    for (size_t i = 1; i < totals.size(); i++)
        if (totals[i] < totals[minIdx]) minIdx = i;

    cout << fixed << setprecision(2)
         << "Дата: " << dates[minIdx] << "  Сумма: " << totals[minIdx] << "\n";
}
