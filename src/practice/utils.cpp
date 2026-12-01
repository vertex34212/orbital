#include "functions_internal.h"
#include <sstream>

// Очищает экран консоли.
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Приостанавливает программу до нажатия Enter.
void pause() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(10000, '\n');
    cin.get();
}

// Убирает пробелы, табуляции и переносы строк по краям строки.
string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    return (a == string::npos) ? "" : s.substr(a, b - a + 1);
}

// Переводит латинские буквы строки в верхний регистр.
void makeUpper(string& s) {
    for (char& c : s)
        if (c >= 'a' && c <= 'z')
            c = char(c - 'a' + 'A');
}

// Читает одно целое число. Буквы и смешанный ввод вроде "12abc" считаются ошибкой.
bool readInt(const string& prompt, int& value) {
    string input;
    cout << prompt;
    if (!(cin >> input)) return false;

    stringstream ss(input);
    int parsed;
    char extra;
    if (!(ss >> parsed) || (ss >> extra)) {
        cout << "Ошибка: нужно ввести целое число.\n";
        return false;
    }

    value = parsed;
    return true;
}

// Читает целое число, которое обязательно должно быть больше нуля.
bool readPositiveInt(const string& prompt, int& value) {
    if (!readInt(prompt, value)) return false;
    if (value <= 0) {
        cout << "Ошибка: число должно быть больше нуля.\n";
        return false;
    }

    return true;
}

// Читает положительное вещественное число.
bool readPositiveDouble(const string& prompt, double& value) {
    string input;
    cout << prompt;
    if (!(cin >> input)) return false;

    stringstream ss(input);
    double parsed;
    char extra;
    if (!(ss >> parsed) || (ss >> extra)) {
        cout << "Ошибка: нужно ввести число.\n";
        return false;
    }

    if (parsed <= 0) {
        cout << "Ошибка: число должно быть больше нуля.\n";
        return false;
    }

    value = parsed;
    return true;
}

// Проверяет дату в формате ДД.ММ.ГГГГ и базовые границы дня/месяца.
bool readDate(const string& prompt, string& date) {
    string input;
    cout << prompt;
    if (!(cin >> input)) return false;

    if (input.size() != 10 || input[2] != '.' || input[5] != '.') {
        cout << "Ошибка: дата должна быть в формате ДД.ММ.ГГГГ.\n";
        return false;
    }

    for (size_t i = 0; i < input.size(); i++) {
        if (i == 2 || i == 5) continue;
        if (input[i] < '0' || input[i] > '9') {
            cout << "Ошибка: дата должна содержать только цифры и точки.\n";
            return false;
        }
    }

    int day = (input[0] - '0') * 10 + (input[1] - '0');
    int month = (input[3] - '0') * 10 + (input[4] - '0');
    int year = (input[6] - '0') * 1000 + (input[7] - '0') * 100
             + (input[8] - '0') * 10 + (input[9] - '0');

    if (year <= 0 || month < 1 || month > 12) {
        cout << "Ошибка: некорректная дата.\n";
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (leap) daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1]) {
        cout << "Ошибка: некорректный день месяца.\n";
        return false;
    }

    date = input;
    return true;
}

// Читает валюту и принимает только поддерживаемые коды.
bool readCurrency(const string& prompt, string& currency) {
    string input;
    cout << prompt;
    if (!(cin >> input)) return false;

    makeUpper(input);
    if (input != "EUR" && input != "USD" && input != "RUB" &&
        input != "UAH" && input != "RON") {
        cout << "Ошибка: валюта должна быть EUR, USD, RUB, UAH или RON.\n";
        return false;
    }

    currency = input;
    return true;
}
