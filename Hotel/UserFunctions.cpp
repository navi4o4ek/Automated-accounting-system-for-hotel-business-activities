#include "Models.h"

ostream& operator<<(ostream& os, const Record& record) {
    record.display();
    return os;
}

//Class Record
int Record::recordCount = 0;

Record::Record() : id(0) {
    recordCount++;
}

Record::Record(int id) : id(id) {
    recordCount++;
}

Record::~Record() {
    recordCount--;
}

// Методы Record
void Record::setId(int newId) { id = newId; }
int Record::getId() const { return id; }
int Record::getRecordCount() { return recordCount; }

bool Record::operator==(const Record& other) const {
    return id == other.id;
}

bool Record::operator!=(const Record& other) const {
    return id != other.id;
}


//Class User
User::User() : Record() {
    login = "";
    password = "";
    lastName = "";
    firstName = "";
    middleName = "";
    phone = "";
    isAdmin = false;
    access = false;
}

User::User(int id, const string& login, const string& password,
    const string& lastName, const string& firstName, const string& middleName, const string& phone,
    bool isAdmin, bool access) : Record(id) {
    this->login = login;
    this->password = password;
    this->lastName = lastName;
    this->firstName = firstName;
    this->middleName = middleName;
    this->phone = phone;
    this->isAdmin = isAdmin;
    this->access = access;
}

// Методы User
void User::saveToFile(ofstream& fout) const {
    fout << id << " " << login << " " << password << " "
        << lastName << " " << firstName << " " << middleName << " "
        << phone << " " << (isAdmin ? 1 : 0) << " " << (access ? 1 : 0) << "\n";
}

void User::loadFromFile(istream& fin) {
    if (!(fin >> id >> login >> password >> lastName >> firstName >> middleName >> phone >> isAdmin >> access)) {
        id = 0;
    }
}

void User::display() const {
    cout << "ID: " << id << " | Логин: " << login << " | ФИО: "
        << lastName << " " << firstName << " " << middleName
        << " | Телефон: " << phone << " | Роль: "
        << (isAdmin ? "Администратор" : "Пользователь")
        << " | Доступ: " << (access ? "Да" : "Нет") << endl;
}

void User::display(bool detailed) const {
    if (detailed) {
        cout << "=== Детальная информация о пользователе ===\n";
        cout << "ID: " << id << "\n";
        cout << "Логин: " << login << "\n";
        cout << "ФИО: " << lastName << " " << firstName << " " << middleName << "\n";
        cout << "Телефон: " << phone << "\n";
        cout << "Роль: " << (isAdmin ? "Администратор" : "Пользователь") << "\n";
        cout << "Доступ: " << (access ? "Активен" : "Неактивен") << "\n";
    }
    else {
        display();
    }
}


bool verifyPassword(const User& user, const string& inputPassword) {
    return user.password == encrypt(inputPassword);
}

ostream& operator<<(ostream& os, const User& user) {
    os << "User[ID:" << user.id << ",Login:" << user.login
        << ",Name:" << user.lastName << " " << user.firstName << "]";
    return os;
}

istream& operator>>(istream& is, User& user) {
    cout << "Введите логин: ";
    is >> user.login;
    cout << "Введите фамилию: ";
    is >> user.lastName;
    cout << "Введите имя: ";
    is >> user.firstName;
    cout << "Введите отчество: ";
    is >> user.middleName;
    cout << "Введите телефон: ";
    is >> user.phone;
    return is;
}


// Class UserManager
UserManager::UserManager(const string& usersFile) : usersFile(usersFile) {
    loadUsers();
}

// Методы UserManager
// Загрузка пользователей
void UserManager::loadUsers() {
    users.clear();
    ifstream fin(usersFile);
    if (!fin) {
        auto admin = make_shared<User>(1, "admin", encrypt("Admin123"), "Ткаченко", "Александр", "Васильевич", "+375291894043", true, true);
        users.push_back(admin);
        saveUsers();
        return;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        auto user = make_shared<User>();
        istringstream iss(line);

        user->loadFromFile(iss);
        if (user->getId() != 0) {
            users.push_back(user);
        }
    }
    fin.close();
}

// Сохранение пользователей
void UserManager::saveUsers() {
    ofstream fout(usersFile);
    for (auto& user : users) {
        user->saveToFile(fout);
    }
    fout.close();
}

// Авторизация пользователя
shared_ptr<User> UserManager::loginUser(const string& login, const string& password, bool adminRole) {
    for (auto& user : users) {
        if (user->login == login && verifyPassword(*user, password) && user->isAdmin == adminRole && user->access) {
            return user;
        }
    }
    return nullptr;
}

// Проверка уникальности логина
bool UserManager::isLoginUnique(const string& login) {
    for (const auto& user : users) {
        if (user->login == login) {
            return false;
        }
    }
    return true;
}

// Регистрация нового пользователя
void UserManager::addRegistration(const string& login, const string& password,
    const string& lastName, const string& firstName, const string& middleName,
    const string& phone, bool isAdmin) {

    int maxId = 0;
    for (const auto& user : users) {
        if (user->getId() > maxId) {
            maxId = user->getId();
        }
    }

    auto newUser = make_shared<User>(maxId + 1, login, encrypt(password), lastName, firstName, middleName,
        phone, isAdmin, false);
    users.push_back(newUser);
    saveUsers();
}

// Рассмотрение заявок на регистрацию 
void UserManager::reviewRegistrations() {
    vector<shared_ptr<User>> pendingUsers;

    for (auto& user : users) {
        if (!user->access) {
            pendingUsers.push_back(user);
        }
    }

    if (pendingUsers.empty()) {
        clearScreen();
        cout << "Нет заявок на регистрацию.";
        Sleep(2000);
        return;
    }

    bool exitReview = false;
    while (!exitReview && !pendingUsers.empty()) {
        clearScreen();

        cout << setfill('=') << setw(123) << "=" << setfill(' ') << endl;
        cout << "|" << setw(71) << "ЗАЯВКИ НА РЕГИСТРАЦИЮ" << setw(51) << " |" << endl;
        cout << setfill('=') << setw(123) << "=" << setfill(' ') << endl;

        cout << "| " << setw(5) << "№" << " | "
            << setw(16) << "Логин" << " | "
            << setw(16) << "Фамилия" << " | "
            << setw(16) << "Имя" << " | "
            << setw(16) << "Отчество" << " | "
            << setw(16) << "Телефон" << " | "
            << setw(16) << "Роль" << " |" << endl;
        cout << setfill('-') << setw(123) << "-" << setfill(' ') << endl;

        for (int i = 0; i < pendingUsers.size(); i++) {
            cout << "| " << setw(5) << (i + 1) << " | "
                << setw(16) << formatString(pendingUsers[i]->login, 14) << " | "
                << setw(16) << formatString(pendingUsers[i]->lastName, 14) << " | "
                << setw(16) << formatString(pendingUsers[i]->firstName, 14) << " | "
                << setw(16) << formatString(pendingUsers[i]->middleName, 14) << " | "
                << setw(16) << formatPhoneNumber(pendingUsers[i]->phone) << " | "
                << setw(16) << (pendingUsers[i]->isAdmin ? "Администратор" : "Пользователь") << " |" << endl;
        }

        cout << setfill('=') << setw(123) << "=" << setfill(' ') << endl;

        int choice = readInt("\nВыберите номер заявки для рассмотрения (0 - выход): ", 0, pendingUsers.size());

        if (choice == 0) {
            exitReview = true;
            continue;
        }

        // Получаем выбранного пользователя
        shared_ptr<User> selectedUser = pendingUsers[choice - 1];

        clearScreen();
        selectedUser->display(1);

        cout << "\nДействие с заявкой:\n";
        cout << "1 - Одобрить заявку\n";
        cout << "2 - Отклонить заявку\n";
        cout << "3 - Вернуться к списку\n";
        cout << "Выберите действие: ";

        int action = readMenuChoice(1, 3);

        switch (action) {
        case 1:
            selectedUser->access = true;
            cout << "\nЗаявка пользователя " << selectedUser->login << " ОДОБРЕНА!";
            pendingUsers.erase(pendingUsers.begin() + (choice - 1));
            break;
        case 2:
            for (auto it = users.begin(); it != users.end(); ++it) {
                if ((*it)->login == selectedUser->login) {
                    users.erase(it);
                    break;
                }
            }
            cout << "\nЗаявка пользователя " << selectedUser->login << " ОТКЛОНЕНА и УДАЛЕНА!";
            pendingUsers.erase(pendingUsers.begin() + (choice - 1));
            break;
        case 3:
            cout << "\nВозврат к списку заявок...";
            break;
        }

        Sleep(2000);
        saveUsers();
    }

    clearScreen();
    cout << "Рассмотрение заявок завершено.";
    Sleep(2000);
}

// Отображение всех пользователей
void UserManager::displayUsers() {
    clearScreen();
    if (users.empty()) {
        cout << "Список пользователей пуст.";
        Sleep(2000);
        return;
    }

    cout << "|" << setfill('=') << setw(133) << "|" << setfill(' ') << "\n";
    cout << "| " << setw(5) << "№" << " | "
        << setw(16) << "Логин" << " | "
        << setw(16) << "Фамилия" << " | "
        << setw(16) << "Имя" << " | "
        << setw(16) << "Отчество" << " | "
        << setw(16) << "Телефон" << " | "
        << setw(16) << "Роль" << " | "
        << setw(8) << "Доступ" << " |\n";
    cout << "|" << setfill('=') << setw(133) << "|" << setfill(' ') << "\n";

    int i = 1;
    for (const auto& user : users) {
        cout << "| " << setw(5) << i << " | "
            << setw(16) << formatString(user->login, 14) << " | "
            << setw(16) << formatString(user->lastName, 14) << " | "
            << setw(16) << formatString(user->firstName, 14) << " | "
            << setw(16) << formatString(user->middleName, 14) << " | "
            << setw(16) << formatPhoneNumber(user->phone) << " | "
            << setw(16) << (user->isAdmin ? "Администратор" : "Пользователь") << " | "
            << setw(8) << (user->access ? "Да" : "Нет") << " |\n";
        i++;
    }
    cout << "|" << setfill('=') << setw(133) << "|" << setfill(' ') << "\n";
    cout << "Нажмите Enter чтобы выйти ...";
    cin.get();
}

//Добавление пользователя администратором
void UserManager::addUser(UserManager& userManager) {
    clearScreen();
    string login, password, lastName, firstName, middleName, phone;
    int adminCh;

    cout << "Введите логин нового пользователя: ";
    cin >> login;
    while (!userManager.isLoginUnique(login)) {
        cout << "Ошибка: логин уже используется. Попробуйте другой вариант: ";
        cin >> login;
    }

    cout << "Введите пароль: ";
    cin >> password;
    cout << "Введите фамилию: ";
    cin >> lastName;
    cout << "Введите имя: ";
    cin >> firstName;
    cout << "Введите отчество: ";
    cin >> middleName;
    cout << "Введите телефон: ";
    cin >> phone;
    cout << "Введите роль пользователя (1 - Администратор, 2 - Пользователь): ";
    adminCh = readMenuChoice(1, 2);

    bool isAdmin = (adminCh == 1);

    int maxId = 0;
    for (const auto& user : users) {
        if (user->getId() > maxId) {
            maxId = user->getId();
        }
    }

    auto newUser = make_shared<User>(maxId + 1, login, encrypt(password), lastName, firstName, middleName, phone, isAdmin, true);
    users.push_back(newUser);
    saveUsers();

    cout << "Пользователь " << login << " добавлен.";
    Sleep(2000);
}

// Удаление пользователя
void UserManager::removeUser(const string& currentAdminLogin, RoomManager& roomManager) {
    clearScreen();
    string login;
    cout << "Введите логин учетной записи для удаления: ";
    login = readString("", false);

    if (login == currentAdminLogin) {
        cout << "Ошибка: невозможно удалить самого себя!\n";
        Sleep(2000);
        return;
    }

    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->login == login) {
            users.erase(it);
            cout << "Учетная запись " << login << " удалена.";

            //Удаляем бронирования пользователя
            roomManager.removeUserBookings(login);
            saveUsers();
            Sleep(2000);
            return;
        }
    }
    cout << "Учетная запись " << login << " не найдена.";
    Sleep(2000);
}

// Редактирование пользователя
void UserManager::editUser() {
    clearScreen();
    string login;
    cout << "Введите логин учетной записи для редактирования: ";
    login = readString("", false);;
    Sleep(1000);

    for (auto& user : users) {
        if (user->login == login) {
            int choice;
            while (true) {
                clearScreen();
                cout << "Пользователь " << login << "\n";
                cout << "\t=========== РЕДАКТИРОВАНИЕ ===========\n";
                cout << "\t|                                    |\n";
                cout << "\t| 1. Изменение фамилии               |\n";
                cout << "\t| 2. Изменение имени                 |\n";
                cout << "\t| 3. Изменение отчества              |\n";
                cout << "\t| 4. Изменение телефона              |\n";
                cout << "\t| 5. Изменение роли                  |\n";
                cout << "\t| 6. Изменение доступа               |\n";
                cout << "\t| 7. Выход из редактирования         |\n";
                cout << "\t|                                    |\n";
                cout << "\t======================================\n\n";
                cout << "\tВыберите пункт меню: ";
                choice = readMenuChoice(1, 7);

                switch (choice) {
                case 1:
                    cout << "Введите новую фамилию (текущая: " << user->lastName << "): ";
                    cin >> user->lastName;
                    break;
                case 2:
                    cout << "Введите новое имя (текущее: " << user->firstName << "): ";
                    cin >> user->firstName;
                    break;
                case 3:
                    cout << "Введите новое отчество (текущее: " << user->middleName << "): ";
                    cin >> user->middleName;
                    break;
                case 4:
                    cout << "Введите новый телефон (текущий: " << user->phone << "): ";
                    cin >> user->phone;
                    break;
                case 5:
                    cout << "Введите новую роль (1 - Администратор, 2 - Пользователь): ";
                    int adminCh;
                    adminCh = readMenuChoice(1, 2);
                    user->isAdmin = (adminCh == 1);
                    break;
                case 6:
                    cout << "Введите возможность доступа (1 - Да, 2 - Нет): ";
                    int accessCh;
                    accessCh = readMenuChoice(1, 2);
                    user->access = (accessCh == 1);
                    break;
                case 7:
                    cout << "Редактирование завершено.";
                    saveUsers();
                    Sleep(2000);
                    return;
                }
            }
        }
    }
    cout << "Учетная запись " << login << " не найдена.";
    Sleep(2000);
}


