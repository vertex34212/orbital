#include "functions_internal.h"

// Модуль создаёт отчёт Profit.txt по транзакциям.

// Пункт меню 9: считает сумму транзакций по датам в MDL и записывает отчёт.
void createProfitFile(const vector<Transaction>& txs, const vector<Rate>& rates) {
    vector<string> dates;
    vector<double> profit;

    for (const Transaction& t : txs) {
        // Если курс на дату найден, переводим сумму транзакции в MDL.
        // Если курс не найден, оставляем исходную сумму как в старой логике программы.
        double mdl = t.amount;
        const Rate* rate = findRate(rates, t.date);
        if (rate) {
            double r = getRate(*rate, t.currency);
            if (r > 0) mdl *= r;
        }

        // dates[i] и profit[i] связаны по индексу: дата и её накопленная сумма.
        bool found = false;
        for (size_t i = 0; i < dates.size(); i++)
            if (dates[i] == t.date) {
                profit[i] += mdl;
                found = true;
                break;
            }

        if (!found) {
            dates.push_back(t.date);
            profit.push_back(mdl);
        }
    }

    // Записываем готовый отчёт в Profit.txt.
    ofstream f(PROFIT_FILE);
    f << left << setw(14) << "Дата" << setw(16) << "Сумма (MDL)" << "\n"
      << string(30, '-') << "\n";
    for (size_t i = 0; i < dates.size(); i++)
        f << fixed << setprecision(2) << left
          << setw(14) << dates[i] << setw(16) << profit[i] << "\n";

    cout << "Файл " << PROFIT_FILE << " создан.\n";
}
