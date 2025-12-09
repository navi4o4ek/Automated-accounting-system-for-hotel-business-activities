#include "Models.h"

//Очистка экрана
extern void clearScreen()
{
    system("cls");
}

//Шифрование пароля
string encrypt(const string& input) {
    hash<string> hasher;
    return to_string(hasher(input));
}

// Маскировка ввода пароля
extern string getPasswordHidden()
{
    string password;
    char ch;

    while (true)
    {
        ch = _getch();

        if (ch == '\r' && !password.empty())
        { // Enter + не пустой пароль
            cout << endl;
            return password;
        }
        else if (ch == '\b')
        { // Backspace
            if (!password.empty())
            {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else if (ch != '\r')
        { // Игнорируем Enter на пустой строке
            password.push_back(ch);
            cout << '*';
        }
    }
}

//Проверка условий пароля
bool isValidPassword(const string& password) {
    // Проверка на кириллицу
    for (unsigned char c : password) {
        if ((c >= 192 && c <= 255) || c == 168 || c == 184) {
            cout << "Ошибка: пароль не должен содержать русские буквы. Повторный ввод: ";
            return false;
        }
    }

    if (password.length() < 8) {
        cout << "Ошибка: пароль должен содержать не менее 8 символов. Повторный ввод: ";
        return false;
    }

    bool hasUpper = false, hasLower = false, hasDigit = false;

    for (unsigned char c : password)
    {
        if (isupper(c))
            hasUpper = true;
        else if (islower(c))
            hasLower = true;
        else if (isdigit(c))
            hasDigit = true;
    }

    if (!hasUpper) {
        cout << "Ошибка: пароль должен содержать хотя бы одну заглавную латинскую букву. Повторный ввод: ";
        return false;
    }

    if (!hasLower) {
        cout << "Ошибка: пароль должен содержать хотя бы одну строчную латинскую букву. Повторный ввод: ";
        return false;
    }

    if (!hasDigit) {
        cout << "Ошибка: пароль должен содержать хотя бы одну цифру. Повторный ввод: ";
        return false;
    }

    return true;
}

// Проверка номера телефона (упрощенная версия)
bool isValidPhone(const string& phone) {
    // Проверка на кириллицу
    for (unsigned char c : phone) {
        if ((c >= 192 && c <= 255) || c == 168 || c == 184) {
            cout << "Ошибка: телефон не должен содержать русские буквы. Повторный ввод: ";
            return false;
        }
    }

    // Проверяем, что номер состоит только из цифр и знаков +-()
    for (unsigned char c : phone) {
        if (!isdigit(c) && c != '+' && c != '-' && c != '(' && c != ')' && c != ' ') {
            cout << "Ошибка: телефон должен содержать только цифры и знаки + - ( ). Повторный ввод: ";
            return false;
        }
    }

    if (phone.length() < 7 || phone.length() > 20) {
        cout << "Ошибка: длина телефона должна быть от 7 до 20 символов. Повторный ввод: ";
        return false;
    }

    return true;
}

int readInt(const string& prompt, int min, int max) {
    int x;
    cout << prompt;
    cin >> x;
    while (x < min || x > max || cin.fail() || cin.peek() != '\n') {
        if (cin.fail() || cin.peek() != '\n') {
            cerr << "Ошибка ввода: введите целое число. ";
        }
        else if (x < min || x > max) {
            cerr << "Ошибка ввода: число должно быть в диапазоне [" << min << ", " << max << "]. ";
        }
        else {
            cerr << "Ошибка ввода: недопустимый ввод. ";
        }
        cerr << "Повторный ввод: ";
        cin.clear();
        cin.ignore(100, '\n');
        cin >> x;
    }
    cin.ignore(100, '\n');
    return x;
}

int readMenuChoice(int min, int max) {
    return readInt("", min, max);
}

double readDouble(const string& prompt, double min, double max) {
    double x;
    cout << prompt;
    cin >> x;
    while (x < min || x > max || cin.fail()) {
        if (cin.fail()) {
            cerr << "Ошибка ввода: введите число. ";
        }
        else if (x < min || x > max) {
            cerr << "Ошибка ввода: число должно быть в диапазоне [" << min << ", " << max << "]. ";
        }
        else {
            cerr << "Ошибка ввода: недопустимый ввод. ";
        }
        cerr << "Повторный ввод: ";
        cin.clear();
        cin.ignore(100, '\n');
        cin >> x;
    }
    cin.ignore(100, '\n');
    return x;
}

string readString(const string& prompt, bool allowEmpty) {
    string input;
    cout << prompt;

    getline(cin, input);

    if (!allowEmpty) {
        while (input.empty()) {
            cout << "Ошибка ввода: поле не может быть пустым. Повторный ввод: ";
            getline(cin, input);
        }
    }
    return input;
}

// Функция для обрезки строки с добавлением многоточия
string formatString(const string& str, size_t maxWidth) {
    if (str.length() <= maxWidth) {
        return str;
    }
    else {
        return str.substr(0, maxWidth - 2) + "..";
    }
}

// Форматирование номера телефона для красивого вывода
string formatPhoneNumber(const string& phone) {
    return formatString(phone, 15);
}

string formatPrice(double price) {
    stringstream ss;
    ss << fixed << setprecision(2) << price << " руб.";
    return ss.str();
}

string formatStatus(const string& status) {
    if (status == "free") return "Свободен";
    if (status == "occupied") return "Занят";
    if (status == "booked") return "Забронирован";
    if (status == "cleaning") return "На уборке";
    if (status == "maintenance") return "На ремонте";
    return status;
}

bool isValidDate(const string& date) {
    // Проверка формата ДД.ММ.ГГГГ
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;

    // Проверка, что все символы кроме точек - цифры
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return false;
    }

    // Извлечение компонентов даты
    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    // Базовые проверки
    if (year < 2024 || year > 2100) return false;
    if (month < 1 || month > 12) return false;

    // Проверка дней в месяце с учетом високосных годов
    int daysInMonth;

    switch (month) {
    case 2: {// Февраль
        // Проверка високосного года
        bool isLeapYear = (year % 400 == 0) ||
            (year % 100 != 0 && year % 4 == 0);
        daysInMonth = isLeapYear ? 29 : 28;
        break;
    }
    case 4: case 6: case 9: case 11: // Апрель, июнь, сентябрь, ноябрь
        daysInMonth = 30;
        break;
    default: // Остальные месяцы (январь, март, май, июль, август, октябрь, декабрь)
        daysInMonth = 31;
        break;
    }

    return (day >= 1 && day <= daysInMonth);
}

string getCurrentDate() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm.tm_mday << "."
        << setw(2) << setfill('0') << (1 + ltm.tm_mon) << "."
        << (1900 + ltm.tm_year);
    return ss.str();
}

string toLowerCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

string toUpperCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

bool containsIgnoreCase(const string& str, const string& substr) {
    string strLower = toLowerCase(str);
    string substrLower = toLowerCase(substr);
    return strLower.find(substrLower) != string::npos;
}

// Сравнение дат в формате ДД.ММ.ГГГГ
bool isDateGreater(const string& date1, const string& date2) {
    // Парсим первую дату
    int day1, month1, year1;
    char dot1, dot2;
    istringstream ss1(date1);
    ss1 >> day1 >> dot1 >> month1 >> dot2 >> year1;

    // Парсим вторую дату
    int day2, month2, year2;
    istringstream ss2(date2);
    ss2 >> day2 >> dot1 >> month2 >> dot2 >> year2;

    // Сравниваем годы
    if (year1 != year2) return year1 > year2;
    // Сравниваем месяцы
    if (month1 != month2) return month1 > month2;
    // Сравниваем дни
    return day1 > day2;
}

// Проверка, что date1 >= date2
bool isDateGreaterOrEqual(const string& date1, const string& date2) {
    if (date1 == date2) return true;
    return isDateGreater(date1, date2);
}

//admin Admin123 администратор
//sokol sokolS123 пользователь
//jaric Sergey65 пользователь
//jernuk Jernova345 пользователь
//smirnov77 smirSasha65
//maxMit 1234maxM