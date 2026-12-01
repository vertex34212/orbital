#include "functions_internal.h"

// Модуль отвечает за красивый вывод данных в консоль.

// Печатает заголовок таблицы курсов.
void printRateHeader() {
    cout << left
         << setw(14) << "Дата" << setw(10) << "EUR" << setw(10) << "USD"
         << setw(10) << "RUB" << setw(10) << "UAH" << setw(10) << "RON" << "\n"
         << string(64, '-') << "\n";
}

// Печатает одну строку таблицы курсов.
void printRate(const Rate& r) {
    cout << fixed << setprecision(2) << left
         << setw(14) << r.date << setw(10) << r.eur << setw(10) << r.usd
         << setw(10) << r.rub << setw(10) << r.uah << setw(10) << r.ron << "\n";
}

// Печатает заголовок таблицы транзакций.
void printTxHeader() {
    cout << left
         << setw(8) << "Код" << setw(14) << "Дата"
         << setw(10) << "Валюта" << setw(12) << "Сумма" << "\n"
         << string(44, '-') << "\n";
}

// Печатает одну строку таблицы транзакций.
void printTx(const Transaction& t) {
    cout << fixed << setprecision(2) << left
         << setw(8) << t.code << setw(14) << t.date
         << setw(10) << t.currency << setw(12) << t.amount << "\n";
}

// Пункт меню 1: показывает все курсы из памяти.
void showAllRates(const vector<Rate>& rates) {
    cout << "\n=== ВСЕ КУРСЫ ВАЛЮТ ===\n";
    if (rates.empty()) {
        cout << "Нет данных.\n";
        return;
    }

    printRateHeader();
    for (const Rate& r : rates) printRate(r);
}

// Пункт меню 2: показывает все транзакции из памяти.
void showAllTransactions(const vector<Transaction>& txs) {
    cout << "\n=== ВСЕ ТРАНЗАКЦИИ ===\n";
    if (txs.empty()) {
        cout << "Нет данных.\n";
        return;
    }

    printTxHeader();
    for (const Transaction& t : txs) printTx(t);
}
