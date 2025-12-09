#include "Models.h"

// Class RoomType
RoomType::RoomType() : Record() {
    typeName = "";
    description = "";
    basePrice = 0.0;
    maxGuests = 1;
}

RoomType::RoomType(int id, const string& typeName, const string& description,
    double basePrice, int maxGuests, const vector<string>& features)
    : Record(id) {
    this->typeName = typeName;
    this->description = description;
    this->basePrice = basePrice;
    this->maxGuests = maxGuests;
    this->features = features;
}

// Методы RoomType
void RoomType::saveToFile(ofstream& fout) const {
    fout << id << "|"
        << typeName << "|"
        << description << "|"
        << basePrice << "|"
        << maxGuests << "|"
        << features.size();

    // Сохраняем удобства
    for (const auto& feature : features) {
        fout << "|" << feature;
    }
    fout << endl;
}

void RoomType::loadFromFile(istream& fin) {
    string line;
    if (!getline(fin, line)) {
        id = 0;
        return;
    }
    
    vector<string> parts;
    stringstream ss(line);
    string part;
    
    while (getline(ss, part, '|')) {
        parts.push_back(part);
    }
    
    if (parts.size() < 6) {
        id = 0;
        return;
    }
    
    try {
        id = stoi(parts[0]);
        typeName = parts[1];
        description = parts[2];
        basePrice = stod(parts[3]);
        maxGuests = stoi(parts[4]);
        int featureCount = stoi(parts[5]);
        
        features.clear();
        for (int i = 0; i < featureCount && (6 + i) < parts.size(); i++) {
            features.push_back(parts[6 + i]);
        }
    } catch (...) {
        id = 0;
    }
}

void RoomType::display() const {
    cout << "ID: " << id << " | Тип: " << typeName
        << " | Цена/ночь: " << formatPrice(basePrice) 
        << " | Макс. гостей: " << maxGuests << endl;
}

void RoomType::display(bool showDetails) const {
    if (showDetails) {
        cout << "=== Детальная информация о типе номера ===\n";
        cout << "  ID: " << id << endl;
        cout << "  Название типа: " << typeName << endl;
        cout << "  Описание: " << description << endl;
        cout << "  Базовая цена за ночь: " << formatPrice(basePrice) << endl;
        cout << "  Максимальное количество гостей: " << maxGuests << endl;
        cout << "  Особенности: ";
        if (features.empty()) {
            cout << "нет";
        }
        else {
            for (size_t i = 0; i < features.size(); i++) {
                cout << features[i];
                if (i != features.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
    else {
        display();
    }
}

ostream& operator<<(ostream& os, const RoomType& roomType) {
    os << "RoomType[ID:" << roomType.id << ",Name:" << roomType.typeName
        << ",Price:" << roomType.basePrice << "]";
    return os;
}

bool RoomType::operator==(const string& type) const {
    return toLowerCase(typeName) == toLowerCase(type);
}


// Class RoomTypeManager
RoomTypeManager::RoomTypeManager(const string& roomTypesFile) : roomTypesFile(roomTypesFile) {
    loadRoomTypes();
}

// Методы RoomTypeManager
// Загрузка типов номеров из файла
void RoomTypeManager::loadRoomTypes() {
    roomTypes.clear();
    ifstream fin(roomTypesFile);
    if (!fin) {
        // Создаем несколько типов номеров по умолчанию
        auto standard = make_shared<RoomType>(1, "Стандарт",
            "Стандартный номер с одной двуспальной кроватью, телевизором и ванной комнатой. Идеален для коротких деловых поездок или отдыха на выходных.",
            125.0, 2, vector<string>{ "Wi-Fi", "Кондиционер", "Телевизор", "Сейф", "Фен" });

        auto luxe = make_shared<RoomType>(2, "Люкс",
            "Просторный номер с гостиной зоной, мини-баром и панорамным видом на город. В номере: большая двуспальная кровать, диван, рабочий стол и просторная ванная комната с джакузи.",
            250.0, 3, vector<string>{ "Wi-Fi", "Кондиционер", "Телевизор", "Мини-бар", "Джакузи", "Балкон", "Сейф", "Халаты" });

        auto family = make_shared<RoomType>(3, "Семейный",
            "Номер для семьи с двумя отдельными комнатами, детской кроваткой и игровой зоной. В основной комнате двуспальная кровать, в детской - две односпальные кровати. Идеально подходит для отдыха с детьми.",
            200.0, 4, vector<string>{ "Wi-Fi", "Кондиционер", "2 телевизора", "Детская кроватка", "Микроволновка", "Игровая зона", "Холодильник" });

        auto business = make_shared<RoomType>(4, "Бизнес",
            "Номер для деловых поездок с эргономичным рабочим столом, офисным креслом и высокоскоростным интернетом. В номере есть кофемашина, принтер и отдельная зона для переговоров.",
            225.0, 2, vector<string>{ "Wi-Fi", "Кондиционер", "Телевизор", "Рабочий стол", "Принтер", "Кофемашина", "Сейф", "Гладильная доска" });

        roomTypes.push_back(standard);
        roomTypes.push_back(luxe);
        roomTypes.push_back(family);
        roomTypes.push_back(business);
        saveRoomTypes();
        return;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        auto roomType = make_shared<RoomType>();
        istringstream iss(line);

        roomType->loadFromFile(iss);
        if (roomType->getId() != 0) {
            roomTypes.push_back(roomType);
        }
    }
    fin.close();
}

// Сохранение типов номеров в файл
void RoomTypeManager::saveRoomTypes() {
    ofstream fout(roomTypesFile);
    for (auto& roomType : roomTypes) {
        roomType->saveToFile(fout);
    }
    fout.close();
}

// Проверка уникальности ID
bool RoomTypeManager::isIdUnique(int id) {
    for (const auto& roomType : roomTypes) {
        if (roomType->getId() == id) {
            return false;
        }
    }
    return true;
}

// Получение типа номера по ID
shared_ptr<RoomType> RoomTypeManager::getRoomTypeById(int id) const {
    for (const auto& roomType : roomTypes) {
        if (roomType->getId() == id) {
            return roomType;
        }
    }
    return nullptr;
}

// Добавление нового типа номера
void RoomTypeManager::addRoomType(RoomTypeManager& roomTypeManager) {
    clearScreen();

    int id;
    string typeName, description;
    double basePrice;
    int maxGuests;

    // Ввод ID с проверкой уникальности
    id = readInt("Введите ID типа номера: ", 1);
    while (!roomTypeManager.isIdUnique(id)) {
        cout << "Ошибка: ID уже существует. ";
        id = readInt("Введите другой ID: ", 1);
    }

    typeName = readString("Введите название типа номера: ", false);
    description = readString("Введите описание: ", true);
    basePrice = readDouble("Введите базовую цену за сутки: ", 0.01);
    maxGuests = readInt("Введите максимальное количество гостей: ", 1, 10);

    // Ввод дополнительных удобств
    vector<string> features;
    cout << "Введите дополнительные удобства (по одному, пустая строка для завершения):\n";
    while (true) {
        string feature = readString("Удобство: ", true);
        if (feature.empty()) {
            break;
        }
        features.push_back(feature);
    }

    auto newRoomType = make_shared<RoomType>(id, typeName, description, basePrice, maxGuests, features);
    roomTypes.push_back(newRoomType);

    saveRoomTypes();
    cout << "Тип номера \"" << typeName << "\" успешно добавлен.\n";
    Sleep(2000);
}

// Редактирование типа номера
void RoomTypeManager::editRoomType() {
    clearScreen();

    int id = readInt("Введите ID типа номера для редактирования: ", 1);

    for (auto& roomType : roomTypes) {
        if (roomType->getId() == id) {
            int choice;
            while (true) {
                Sleep(1000);
                clearScreen();
                cout << "Редактирование типа номера: " << roomType->typeName << " (ID: " << id << ")\n\n";
                cout << "\t=========== РЕДАКТИРОВАНИЕ ТИПА НОМЕРА ===========\n";
                cout << "\t|                                               |\n";
                cout << "\t| 1. Изменение названия типа                    |\n";
                cout << "\t| 2. Изменение описания                         |\n";
                cout << "\t| 3. Изменение базовой цены                     |\n";
                cout << "\t| 4. Изменение максимального количества гостей  |\n";
                cout << "\t| 5. Изменение удобств                          |\n";
                cout << "\t| 6. Выход из редактирования                    |\n";
                cout << "\t|                                               |\n";
                cout << "\t=================================================\n\n";
                cout << "\tВыберите пункт меню: ";
                choice = readMenuChoice(1, 6);

                switch (choice) {
                case 1: {
                    cout << "Введите новое название типа (текущее: \"" << roomType->typeName << "\"): ";
                    string newName = readString("", false);
                    roomType->typeName = newName;
                    cout << "Название изменено.";
                    break;
                }
                case 2: {
                    cout << "Текущее описание: " << roomType->description << "\n";
                    cout << "Введите новое описание: ";
                    string newDescription = readString("", true);
                    roomType->description = newDescription;
                    cout << "Описание изменено.";
                    break;
                }
                case 3: {
                    cout << "Текущая базовая цена: " << formatPrice(roomType->basePrice) << "\n";
                    double newPrice = readDouble("Введите новую базовую цену: ", 0.01);
                    roomType->basePrice = newPrice;
                    cout << "Цена изменена.";
                    break;
                }
                case 4: {
                    cout << "Текущее максимальное количество гостей: " << roomType->maxGuests << "\n";
                    int newMaxGuests = readInt("Введите новое максимальное количество гостей: ", 1, 10);
                    roomType->maxGuests = newMaxGuests;
                    cout << "Максимальное количество гостей изменено.\n";
                    break;
                }
                case 5: {
                    cout << "Текущие удобства: ";
                    if (roomType->features.empty()) {
                        cout << "нет";
                    }
                    else {
                        for (size_t i = 0; i < roomType->features.size(); i++) {
                            cout << roomType->features[i];
                            if (i != roomType->features.size() - 1) cout << ", ";
                        }
                    }
                    cout << "\n\n";
                    cout << "1 - Добавить новые удобства\n";
                    cout << "2 - Очистить все удобства\n";
                    cout << "3 - Вернуться назад\n";
                    cout << "Выберите действие: ";

                    int featureChoice = readMenuChoice(1, 3);

                    switch (featureChoice) {
                    case 1: {
                        cout << "\nВводите новые удобства (по одному, пустая строка для завершения):\n";
                        while (true) {
                            string feature = readString("Удобство: ", true);
                            if (feature.empty()) {
                                break;
                            }
                            roomType->features.push_back(feature);
                        }
                        cout << "Удобства добавлены.\n";
                        break;
                    }
                    case 2: {
                        roomType->features.clear();
                        cout << "Все удобства удалены.\n";
                        break;
                    }
                    case 3: {
                        break;
                    }
                    }
                    break;
                }
                case 6: {
                    saveRoomTypes();
                    cout << "Редактирование завершено.\n";
                    Sleep(2000);
                    return;
                }
                }
            }
        }
    }

    cout << "Тип номера с ID " << id << " не найден.\n";
    Sleep(2000);
}

// Удаление типа номера
void RoomTypeManager::removeRoomType() {
    clearScreen();

    int id = readInt("Введите ID типа номера для удаления: ", 1);

    for (auto it = roomTypes.begin(); it != roomTypes.end(); ++it) {
        if ((*it)->getId() == id) {
            string typeName = (*it)->typeName;

            cout << "Вы уверены, что хотите удалить тип номера \"" << typeName << "\"? (1 - Да, 2 - Нет): ";
            int confirm = readMenuChoice(1, 2);

            if (confirm == 1) {
                roomTypes.erase(it);
                saveRoomTypes();
                cout << "Тип номера \"" << typeName << "\" (ID: " << id << ") удален.\n";
            }
            else {
                cout << "Удаление отменено.\n";
            }
            Sleep(2000);
            return;
        }
    }

    cout << "Тип номера с ID " << id << " не найден.\n";
    Sleep(2000);
}

// Отображение всех типов номеров
void RoomTypeManager::displayRoomTypes() {
    clearScreen();
    if (roomTypes.empty()) {
        cout << "Список типов номеров пуст.\n";
        Sleep(2000);
        return;
    }


    bool exitView = false;
    while (!exitView) {
        clearScreen();

        cout << "|" << setfill('=') << setw(126) << "|" << setfill(' ') << "\n";
        cout << "| " << setw(5) << "№" << " | "
            << setw(5) << "ID" << " | "
            << setw(16) << "Тип номера" << " | "
            << setw(16) << "Цена/ночь" << " | "
            << setw(16) << "Макс. гостей" << " | "
            << setw(50) << "Описание" << " |" << endl;;
        cout << "|" << setfill('=') << setw(126) << "|" << setfill(' ') << endl;

        int i = 1;
        for (const auto& roomType : roomTypes) {
            cout << "| " << setw(5) << i << " | "
                << setw(5) << roomType->getId() << " | "
                << setw(16) << formatString(roomType->typeName, 14) << " | "
                << setw(16) << formatPrice(roomType->basePrice) << " | "
                << setw(16) << roomType->maxGuests << " | "
                << setw(50) << formatString(roomType->description, 48) << " |" << endl;
            i++;
        }
        cout << "|" << setfill('=') << setw(126) << "|" << setfill(' ') << endl;

        int choice = readInt("Выберите номер типа для детального просмотра (0 - выход): ", 0, roomTypes.size());

        if (choice == 0) {
            exitView = true;
            continue;
        }

        shared_ptr<RoomType> selectedRoomType = roomTypes[choice - 1];

        clearScreen();
        selectedRoomType->display(1);
        cout << "\nНажмите Enter чтобы вернуться к списку...";
        cin.get();
    }
}

void RoomTypeManager::displayRoomTypesBrief() const {
    if (roomTypes.empty()) {
        cout << "Список типов номеров пуст.\n";
        return;
    }

    cout << "|" << setfill('=') << setw(118) << "|" << setfill(' ') << "\n";
    cout << "| " << setw(5) << "ID" << " | "
        << setw(16) << "Тип номера" << " | "
        << setw(16) << "Цена/ночь" << " | "
        << setw(16) << "Макс. гостей" << " | "
        << setw(50) << "Описание" << " |" << endl;;
    cout << "|" << setfill('=') << setw(118) << "|" << setfill(' ') << endl;

    int i = 1;
    for (const auto& roomType : roomTypes) {
        cout << "| " << setw(5) << roomType->getId() << " | "
            << setw(16) << formatString(roomType->typeName, 14) << " | "
            << setw(16) << formatPrice(roomType->basePrice) << " | "
            << setw(16) << roomType->maxGuests << " | "
            << setw(50) << formatString(roomType->description, 48) << " |" << endl;
        i++;
    }
    cout << "|" << setfill('=') << setw(118) << "|" << setfill(' ') << endl;
}

// Проверка существования типа номера
bool RoomTypeManager::roomTypeExists(int typeId) const {
    return getRoomTypeById(typeId) != nullptr;
}