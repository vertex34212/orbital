#include "functions_internal.h"

// Модуль отвечает только за чтение и сохранение данных в текстовые файлы.

// Читает файл Rates.txt и возвращает список курсов.
vector<Rate> loadRates() {
    vector<Rate> rates;
    ifstream f(RATES_FILE);
    if (!f.is_open()) {
        cerr << "[Ошибка] Не удалось открыть " << RATES_FILE << "\n";
        return rates;
    }

    string line;
    while (getline(f, line)) {
        // Каждая непустая строка должна иметь формат:
        // дата EUR USD RUB UAH RON.
        line = trim(line);
        if (line.empty()) continue;

        Rate r;
        char buf[32];
        if (sscanf(line.c_str(), "%s %lf %lf %lf %lf %lf",
                   buf, &r.eur, &r.usd, &r.rub, &r.uah, &r.ron) == 6) {
            r.date = buf;
            // Простая защита от строк с явно неправильными курсами.
            if (r.eur > 0 && r.usd > 0)
                rates.push_back(r);
        }
    }

    return rates;
}

// Перезаписывает Rates.txt из списка курсов.
void saveRates(const vector<Rate>& rates) {
    ofstream f(RATES_FILE);
    // Все курсы сохраняются в одном формате, чтобы файл было удобно читать снова.
    f << fixed << setprecision(2);
    for (const Rate& r : rates)
        f << r.date << " " << r.eur << " " << r.usd << " "
          << r.rub << " " << r.uah << " " << r.ron << "\n";
}

// Читает файл Transactions.txt и возвращает список транзакций.
vector<Transaction> loadTransactions() {
    vector<Transaction> txs;
    ifstream f(TRANSACTIONS_FILE);
    if (!f.is_open()) {
        cerr << "[Ошибка] Не удалось открыть " << TRANSACTIONS_FILE << "\n";
        return txs;
    }

    string line;
    while (getline(f, line)) {
        // Каждая непустая строка должна иметь формат:
        // код дата валюта сумма.
        line = trim(line);
        if (line.empty()) continue;

        Transaction t;
        char dateBuf[32], curBuf[16];
        if (sscanf(line.c_str(), "%d %s %s %lf", &t.code, dateBuf, curBuf, &t.amount) == 4) {
            t.date = dateBuf;
            t.currency = curBuf;
            // В список попадают только транзакции с положительным кодом и суммой.
            if (t.code > 0 && t.amount > 0)
                txs.push_back(t);
        }
    }

    return txs;
}

// Перезаписывает Transactions.txt из списка транзакций.
void saveTransactions(const vector<Transaction>& txs) {
    ofstream f(TRANSACTIONS_FILE);
    // Сохраняем две цифры после запятой для единообразия с исходными файлами.
    f << fixed << setprecision(2);
    for (const Transaction& t : txs)
        f << t.code << " " << t.date << " " << t.currency << " " << t.amount << "\n";
}
