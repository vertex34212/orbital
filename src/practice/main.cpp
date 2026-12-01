#include "functions.h"

// Выводит главное меню в консоль
static void printMenu() {
    cout << "\n"
         << "================================================\n"
         << "|          СИСТЕМА ОБМЕНА ВАЛЮТ (MDL)          |\n"
         << "================================================\n"
         << "|  1.  Показать все курсы валют                |\n"
         << "|  2.  Показать все транзакции                 |\n"
         << "|  3.  Добавить курс валют                     |\n"
         << "|  4.  Добавить транзакцию                     |\n"
         << "|  5.  Удалить курс по дате                    |\n"
         << "|  6.  Удалить транзакцию по коду              |\n"
         << "|  7.  Изменить курс по дате                   |\n"
         << "|  8.  Изменить транзакцию по коду             |\n"
         << "|  9.  Создать файл Profit.txt                 |\n"
         << "|  10. Транзакции по убыванию суммы            |\n"
         << "|  11. Дата с минимальной суммой транзакций    |\n"
         << "|  12. Средний курс для выбранной валюты       |\n"
         << "|  0.  Выход                                   |\n"
         << "================================================\n"
         << "Введите пункт: ";
}

int main() {
    // Загружаем данные из файлов в векторы при старте программы
    vector<Rate>        rates = loadRates();
    vector<Transaction> txs   = loadTransactions();

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!readInt("", choice)) {
            continue;
        }

        switch (choice) {
            case 1:  showAllRates(rates);                              break;
            case 2:  showAllTransactions(txs);                         break;
            case 3:  addRate(rates);        rates = loadRates();       break;
            case 4:  addTransaction(txs);   txs   = loadTransactions();break;
            case 5:  deleteRateByDate(rates); rates = loadRates();     break;
            case 6:  deleteTransactionByCode(txs); txs = loadTransactions(); break;
            case 7:  editRateByDate(rates); rates = loadRates();       break;
            case 8:  editTransactionByCode(txs); txs = loadTransactions(); break;
            case 9:  createProfitFile(txs, rates);                     break;
            case 10: showTransactionsSortedByAmount(txs);              break;
            case 11: showDateWithMinTotal(txs);                        break;
            case 12: showAverageRate(rates);                           break;
            case 0:  cout << "До свидания!\n";                        break;
            default: cout << "Неверный выбор. Попробуйте снова.\n";
        }

        if (choice != 0) pause();
    }
    return 0;
}
