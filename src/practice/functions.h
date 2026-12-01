#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// --- Имена файлов ---
const string RATES_FILE        = "Rates.txt";
const string TRANSACTIONS_FILE = "Transactions.txt";
const string PROFIT_FILE       = "Profit.txt";

// --- Курс валют на одну дату ---
struct Rate {
    string date;          // формат ДД.ММ.ГГГГ
    double eur, usd, rub, uah, ron;
};

// --- Одна транзакция обмена ---
struct Transaction {
    int    code;          // уникальный код
    string date;          // формат ДД.ММ.ГГГГ
    string currency;      // EUR, USD, RUB, UAH, RON
    double amount;        // сумма в иностранной валюте
};

// --- Утилиты ---
void   clearScreen();
void   pause();
string trim(const string& s);
bool   readInt(const string& prompt, int& value);
bool   readPositiveInt(const string& prompt, int& value);
bool   readPositiveDouble(const string& prompt, double& value);
bool   readDate(const string& prompt, string& date);
bool   readCurrency(const string& prompt, string& currency);

// --- Файловые операции ---
vector<Rate>        loadRates();
void                saveRates(const vector<Rate>& rates);
vector<Transaction> loadTransactions();
void                saveTransactions(const vector<Transaction>& txs);

// --- Пункты меню 1–12 ---
void showAllRates(const vector<Rate>& rates);
void showAllTransactions(const vector<Transaction>& txs);
void addRate(vector<Rate>& rates);
void addTransaction(vector<Transaction>& txs);
void deleteRateByDate(vector<Rate>& rates);
void deleteTransactionByCode(vector<Transaction>& txs);
void editRateByDate(vector<Rate>& rates);
void editTransactionByCode(vector<Transaction>& txs);
void createProfitFile(const vector<Transaction>& txs, const vector<Rate>& rates);
void showTransactionsSortedByAmount(const vector<Transaction>& txs);
void showDateWithMinTotal(const vector<Transaction>& txs);
void showAverageRate(const vector<Rate>& rates);

#endif
