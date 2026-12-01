#ifndef FUNCTIONS_INTERNAL_H
#define FUNCTIONS_INTERNAL_H

#include "functions.h"

// Внутренний заголовок для функций, которые нужны нескольким .cpp файлам,
// но не вызываются напрямую из main.cpp.

// Общие утилиты для обработки ввода.
void makeUpper(string& s);

// Общие помощники для работы с курсами валют.
double getRate(const Rate& r, const string& cur);
const Rate* findRate(const vector<Rate>& rates, const string& date);

// Общие функции форматированного вывода таблиц.
void printRateHeader();
void printRate(const Rate& r);
void printTxHeader();
void printTx(const Transaction& t);

#endif
