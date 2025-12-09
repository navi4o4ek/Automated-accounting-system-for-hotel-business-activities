#include "Models.h"

// Class Room
Room::Room() : Record() {
    number = 0;
    typeId = 0;
    status = "free";
    additionalFeatures = "";
}

Room::Room(int id, int number, int typeId, const string& status, const string& additionalFeatures)
    : Record(id) {
    this->number = number;
    this->typeId = typeId;
    this->status = status;
    this->additionalFeatures = additionalFeatures;
}

// Методы Room
void Room::saveToFile(ofstream& fout) const {
    fout << id << "|"
        << number << "|"
        << typeId << "|"
        << status << "|"
        << additionalFeatures << endl;
}

void Room::loadFromFile(istream& fin) {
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

    if (parts.size() < 5) {
        id = 0;
        return;
    }

    try {
        id = stoi(parts[0]);
        number = stoi(parts[1]);
        typeId = stoi(parts[2]);
        status = parts[3];
        additionalFeatures = parts[4];
    }
    catch (...) {
        id = 0;
    }
}

void Room::display() const {
    cout << "№" << setw(4) << number
        << " | Статус: " << setw(15) << formatStatus(status)
        << " | Тип: " << setw(2) << typeId
        << " | Особенности: " << additionalFeatures << endl;
}

ostream& operator<<(ostream& os, const Room& room) {
    os << "Room[№:" << room.number
        << ",Status:" << room.status
        << ",Type:" << room.typeId << "]";
    return os;
}

bool Room::operator==(int roomNumber) const {
    return number == roomNumber;
}


// Class Booking
Booking::Booking() : Record() {
    userLogin = "";
    roomId = 0;
    date = "";
    days = 0;
    totalPrice = 0.0;
    access = false;
}

Booking::Booking(int id, const string& userLogin, int roomId, const string& date,
    int days, double totalPrice, bool access)
    : Record(id) {
    this->userLogin = userLogin;
    this->roomId = roomId;
    this->date = date;
    this->days = days;
    this->totalPrice = totalPrice;
    this->access = access;
}

void Booking::saveToFile(ofstream& fout) const {
    fout << id << "|"
        << userLogin << "|"
        << roomId << "|"
        << date << "|"
        << days << "|"
        << totalPrice << "|"
        << (access ? 1 : 0) << endl;
}

void Booking::loadFromFile(istream& fin) {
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

    if (parts.size() < 7) {
        id = 0;
        return;
    }

    try {
        id = stoi(parts[0]);
        userLogin = parts[1];
        roomId = stoi(parts[2]);
        date = parts[3];
        days = stoi(parts[4]);
        totalPrice = stod(parts[5]);
        access = (stoi(parts[6]) == 1);
    }
    catch (...) {
        id = 0;
    }
}

void Booking::display() const {
    cout << "ID: " << id
        << " | Гость: " << userLogin
        << " | Комната: " << roomId
        << " | Заезд: " << date
        << " | Дней: " << days
        << " | Стоимость: " << formatPrice(totalPrice)
        << " | Статус: " << (access ? "Подтверждено" : "Ожидание") << endl;
}

ostream& operator<<(ostream& os, const Booking& booking) {
    os << "Booking[ID:" << booking.id
        << ",User:" << booking.userLogin
        << ",Room:" << booking.roomId
        << ",Date:" << booking.date << "]";
    return os;
}


// Class RoomManager
RoomManager::RoomManager(const string& roomsFile, const string& bookingsFile,
    shared_ptr<RoomTypeManager> roomTypeManager)
    : roomsFile(roomsFile), bookingsFile(bookingsFile), roomTypeManager(roomTypeManager) {
    loadRooms();
    loadBookings();
}

// Загрузка номеров
void RoomManager::loadRooms() {
    rooms.clear();
    ifstream fin(roomsFile);

    if (!fin) {
        rooms.push_back(make_shared<Room>(1, 101, 1, "free", "Вид на город, кондиционер"));
        rooms.push_back(make_shared<Room>(2, 102, 1, "free", "Вид на двор"));
        rooms.push_back(make_shared<Room>(3, 201, 2, "free", "Балкон, мини-бар"));
        rooms.push_back(make_shared<Room>(4, 202, 2, "free", "Джакузи, балкон"));
        rooms.push_back(make_shared<Room>(5, 301, 3, "free", "Детская кроватка, микроволновка"));
        rooms.push_back(make_shared<Room>(6, 302, 4, "free", "Рабочий стол, принтер"));

        saveRooms();
        return;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        auto room = make_shared<Room>();
        istringstream iss(line);
        room->loadFromFile(iss);

        if (room->getId() != 0) {
            rooms.push_back(room);
        }
    }
    fin.close();
}

// Загрузка бронирований
void RoomManager::loadBookings() {
    bookings.clear();
    ifstream fin(bookingsFile);

    if (!fin) return;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        auto booking = make_shared<Booking>();
        istringstream iss(line);
        booking->loadFromFile(iss);

        if (booking->getId() != 0) {
            bookings.push_back(booking);
        }
    }
    fin.close();
}

// Сохранение номеров
void RoomManager::saveRooms() {
    ofstream fout(roomsFile);
    for (auto& room : rooms) {
        room->saveToFile(fout);
    }
    fout.close();
}

// Сохранение бронирований
void RoomManager::saveBookings() {
    ofstream fout(bookingsFile);
    for (auto& booking : bookings) {
        booking->saveToFile(fout);
    }
    fout.close();
}

// Шаблонный метод поиска по ID
template<typename T>
shared_ptr<T> RoomManager::findById(int id, const vector<shared_ptr<T>>& collection) const {
    for (const auto& item : collection) {
        if (item->getId() == id) {
            return item;
        }
    }
    return nullptr;
}

// Проверка уникальности ID
bool RoomManager::isIdUnique(int id) {
    for (const auto& room : rooms) {
        if (room->getId() == id) {
            return false;
        }
    }
    return true;
}

// Проверка доступности номера (главная логика!)
bool RoomManager::isRoomAvailable(int roomId) {
    // 1. Проверяем, существует ли номер
    auto room = findById(roomId, rooms);
    if (!room) return false;

    // 2. Проверяем текущий статус номера
    if (room->status != "free") {
        return false;
    }

    // 3. Проверяем наличие подтвержденных бронирований на этот номер
    for (const auto& booking : bookings) {
        if (booking->roomId == roomId && booking->access) {
            // Здесь можно добавить проверку по датам
            return false;
        }
    }

    return true;
}

void RoomManager::displayRoomCalendarAdmin(int roomId) const {
    cout << "=============================================================\n";
    cout << "            ПОЛНЫЙ КАЛЕНДАРЬ БРОНИРОВАНИЙ НОМЕРА №" << roomId << "\n";
    cout << "=============================================================\n\n";

    // Группируем бронирования по месяцам
    map<string, vector<shared_ptr<Booking>>> bookingsByMonth;

    for (const auto& booking : bookings) {
        if (booking->roomId == roomId && booking->access) {
            string monthYear = booking->date.substr(3, 7);
            bookingsByMonth[monthYear].push_back(booking);
        }
    }

    if (bookingsByMonth.empty()) {
        cout << "   На данный номер нет подтвержденных бронирований.\n";
    }
    else {
        for (auto& monthEntry : bookingsByMonth) {
            string monthYear = monthEntry.first;
            auto& monthBookings = monthEntry.second;

            cout << "\n  Месяц: " << monthYear << "\n";
            cout << "  --------------------\n";

            // Сортируем по дате заезда
            sort(monthBookings.begin(), monthBookings.end(), [](const shared_ptr<Booking>& a, const shared_ptr<Booking>& b) {
                    return a->date < b->date;
                });

            for (const auto& booking : monthBookings) {
                // Расчет даты выезда
                tm checkinDate = {};
                string dateStr = booking->date;

                int day, month, year;
                char dot1, dot2;
                istringstream dateStream(dateStr);
                dateStream >> day >> dot1 >> month >> dot2 >> year;

                checkinDate.tm_mday = day;
                checkinDate.tm_mon = month - 1;
                checkinDate.tm_year = year - 1900;

                time_t checkinTime = mktime(&checkinDate);
                if (checkinTime == -1) continue;

                tm checkoutDate;
                localtime_s(&checkoutDate, &checkinTime);
                checkoutDate.tm_mday += booking->days;
                time_t checkoutTime = mktime(&checkoutDate);
                if (checkoutTime == -1) continue;

                localtime_s(&checkoutDate, &checkinTime);

                stringstream checkoutSS;
                checkoutSS << setw(2) << setfill('0') << checkoutDate.tm_mday << "."
                    << setw(2) << setfill('0') << (checkoutDate.tm_mon + 1) << "."
                    << (checkoutDate.tm_year + 1900);

                // Визуализация с деталями
                cout << "  ";
                int periodLength = min(booking->days, 10);
                for (int i = 0; i < periodLength; i++) {
                    if (i == 0) cout << "[>";
                    else if (i == periodLength - 1) cout << "<]";
                    else cout << "=";
                }
                if (booking->days > 10) cout << "...";

                // ПОЛНАЯ информация для администратора
                cout << "  Гость: " << setw(15) << left << formatString(booking->userLogin, 15)
                    << "  Заезд: " << booking->date
                    << "  Выезд: " << checkoutSS.str()
                    << "  (" << booking->days << " дн.)"
                    << "  Сумма: " << formatPrice(booking->totalPrice)
                    << "  ID брони: " << booking->getId() << right << "\n";
            }
        }
    }

    cout << "\n=============================================================\n";
    cout << "Нажмите Enter для продолжения...";
    cin.get();
}

//Календарь бронирования номера (гость)
void RoomManager::displayRoomCalendarGuest(int roomId) const {
    clearScreen();

    cout << "=============================================================\n";
    cout << "                  ЗАНЯТОСТЬ НОМЕРА №" << roomId << "\n";
    cout << "=============================================================\n\n";
    cout << "  Занятые периоды:\n";
    cout << "  --------------------\n";

    vector<shared_ptr<Booking>> roomBookings;

    // Собираем подтвержденные бронирования для этого номера
    for (const auto& booking : bookings) {
        if (booking->roomId == roomId && booking->access) {
            roomBookings.push_back(booking);
        }
    }

    if (roomBookings.empty()) {
        cout << "  Номер свободен на все даты!\n";
    }
    else {
        // Сортируем по дате заезда
        sort(roomBookings.begin(), roomBookings.end(), [](const shared_ptr<Booking>& a, const shared_ptr<Booking>& b) {
            return a->date < b->date;
            });

        // Просто показываем занятые интервалы без деталей
        for (const auto& booking : roomBookings) {
            // Расчет даты выезда
            tm checkinDate = {};
            string dateStr = booking->date;

            int day, month, year;
            char dot1, dot2;
            istringstream dateStream(dateStr);
            dateStream >> day >> dot1 >> month >> dot2 >> year;

            checkinDate.tm_mday = day;
            checkinDate.tm_mon = month - 1;
            checkinDate.tm_year = year - 1900;

            time_t checkinTime = mktime(&checkinDate);
            if (checkinTime == -1) continue;

            tm checkoutDate;
            localtime_s(&checkoutDate, &checkinTime);
            checkoutDate.tm_mday += booking->days;
            time_t checkoutTime = mktime(&checkoutDate);
            if (checkoutTime == -1) continue;

            localtime_s(&checkoutDate, &checkoutTime);

            stringstream checkoutSS;
            checkoutSS << setw(2) << setfill('0') << checkoutDate.tm_mday << "."
                << setw(2) << setfill('0') << (checkoutDate.tm_mon + 1) << "."
                << (checkoutDate.tm_year + 1900);

            // Визуализация с деталями
            cout << "  ";
            int periodLength = min(booking->days, 10);
            for (int i = 0; i < periodLength; i++) {
                if (i == 0) cout << "[>";
                else if (i == periodLength - 1) cout << "<]";
                else cout << "=";
            }
            if (booking->days > 10) cout << "...";

            // Просто показываем диапазон дат без деталей о госте
            cout << "  " << booking->date << " - " << checkoutSS.str() << " (" << booking->days << " дн.)\n";
        }
    }

    cout << "\n=============================================================\n";
    cout << "  Условные обозначения:\n";
    cout << "  [> - день заезда\n";
    cout << "  = - дни проживания\n";
    cout << "  <] - день выезда\n";
    cout << "  ... - продолжительный период (более 10 дней)\n";
    cout << "=============================================================\n\n";
    cout << "Нажмите Enter для продолжения...";
    cin.get();
}

bool RoomManager::isRoomAvailableForDates(int roomId, const string& checkinDate, int days) const {
    // Проверяем, существует ли номер
    auto room = findById(roomId, rooms);
    if (!room) return false;

    // Если номер на ремонте или уборке
    if (room->status == "maintenance" || room->status == "cleaning") {
        return false;
    }

    // Парсим дату заезда
    tm newCheckin = {};
    int day, month, year;
    char dot1, dot2;
    istringstream dateStream(checkinDate);
    dateStream >> day >> dot1 >> month >> dot2 >> year;

    newCheckin.tm_mday = day;
    newCheckin.tm_mon = month - 1;
    newCheckin.tm_year = year - 1900;

    time_t newCheckinTime = mktime(&newCheckin);
    if (newCheckinTime == -1) return false;

    // Рассчитываем дату выезда нового бронирования
    tm newCheckout;
    localtime_s(&newCheckout, &newCheckinTime);
    newCheckout.tm_mday += days;
    time_t newCheckoutTime = mktime(&newCheckout);
    if (newCheckoutTime == -1) return false;

    // Проверяем пересечения с существующими бронированиями
    for (const auto& booking : bookings) {
        if (booking->roomId == roomId && booking->access) {
            // Парсим дату заезда существующего бронирования
            tm existingCheckin = {};
            istringstream existingDateStream(booking->date);
            existingDateStream >> day >> dot1 >> month >> dot2 >> year;

            existingCheckin.tm_mday = day;
            existingCheckin.tm_mon = month - 1;
            existingCheckin.tm_year = year - 1900;

            time_t existingCheckinTime = mktime(&existingCheckin);
            if (existingCheckinTime == -1) continue;

            // Рассчитываем дату выезда существующего бронирования
            tm existingCheckout;
            localtime_s(&existingCheckout, &existingCheckinTime);
            existingCheckout.tm_mday += booking->days;
            time_t existingCheckoutTime = mktime(&existingCheckout);
            if (existingCheckoutTime == -1) continue;

            // Проверяем пересечение интервалов
            // Новое бронирование начинается ДО окончания существующего
            // И заканчивается ПОСЛЕ начала существующего
            if (newCheckinTime < existingCheckoutTime &&
                newCheckoutTime > existingCheckinTime) {
                return false; // Найдено пересечение
            }
        }
    }

    return true; // Номер доступен на запрашиваемые даты
}

//Бронирование номера
void RoomManager::bookRoom(string userLogin) {
    clearScreen();

    vector<shared_ptr<Room>> availableRooms;
    for (const auto& room : rooms) {
        // Показываем номера, которые не на ремонте/уборке
        if (room->status != "maintenance" && room->status != "cleaning") {
            availableRooms.push_back(room);
        }
    }

    if (availableRooms.empty()) {
        cout << "Нет номеров для бронирования.\n";
        Sleep(2000);
        return;
    }

    // Показываем список номеров
    cout << "|" << setfill('=') << setw(106) << "|" << setfill(' ') << endl;
    cout << "|" << setw(68) << "ДОСТУПНЫЕ ДЛЯ БРОНИРОВАНИЯ НОМЕРА" << setw(38) << "|" << endl;
    cout << "|" << setfill('=') << setw(106) << "|" << setfill(' ') << endl;

    cout << "| " << setw(4) << "№" << " | "
        << setw(6) << "Номер" << " | "
        << setw(16) << "Тип" << " | "
        << setw(16) << "Цена/ночь" << " | "
        << setw(16) << "Статус" << " | "
        << setw(30) << "Особенности" << " |" << endl;

    cout << "|" << setfill('-') << setw(106) << "|" << setfill(' ') << endl;

    int index = 1;
    for (const auto& room : availableRooms) {
        auto roomType = roomTypeManager->getRoomTypeById(room->typeId);
        if (roomType) {
            cout << "| " << setw(4) << index++ << " | "
                << setw(6) << room->number << " | "
                << setw(16) << formatString(roomType->typeName, 13) << " | "
                << setw(16) << formatPrice(roomType->basePrice) << " | "
                << setw(16) << formatStatus(room->status) << " | "
                << setw(30) << formatString(room->additionalFeatures, 28) << " |" << endl;
        }
    }

    cout << "|" << setfill('=') << setw(106) << "|" << setfill(' ') << endl;

    // Выбор номера
    int choice = readInt("\nВыберите номер для бронирования (0 - отмена): ", 0, availableRooms.size());

    if (choice == 0) {
        return; // Отмена
    }

    auto selectedRoom = availableRooms[choice - 1];
    int roomId = selectedRoom->getId();

    // Показываем календарь занятости (только для гостя)
    displayRoomCalendarGuest(roomId);

    // Ввод даты заезда
    cout << "\n=== ВВЕДИТЕ ДАННЫЕ ДЛЯ БРОНИРОВАНИЯ ===\n";
    cout << "Дата заезда (ДД.ММ.ГГГГ): ";
    string checkinDate = readString("", false);

    while (!isValidDate(checkinDate)) {
        cout << "Неверный формат даты. Пример: 07.12.2025\n";
        cout << "Повторите ввод: ";
        checkinDate = readString("", false);
    }

    // Проверка, что дата не в прошлом
    string currentDate = getCurrentDate();
    if (!isDateGreaterOrEqual(checkinDate, currentDate)) {
        cout << "Ошибка: нельзя бронировать на прошедшие даты!\n";
        Sleep(2000);
        return;
    }

    // Ввод количества дней
    int days = readInt("Количество дней проживания (1-30): ", 1, 30);

    // Проверка доступности на эти даты
    if (!isRoomAvailableForDates(roomId, checkinDate, days)) {
        cout << "\nНомер уже занят на выбранные даты!\n";
        cout << "Пожалуйста, выберите другие даты.\n";
        Sleep(3000);
        return;
    }

    // Расчет стоимости
    auto roomType = roomTypeManager->getRoomTypeById(selectedRoom->typeId);
    if (!roomType) {
        cout << "Ошибка: не найден тип номера.\n";
        Sleep(2000);
        return;
    }

    double totalPrice = calculatePrice(roomId, days);

    // Подтверждение бронирования
    clearScreen();
    cout << "=== ПОДТВЕРЖДЕНИЕ БРОНИРОВАНИЯ ===\n\n";
    cout << "Номер: №" << selectedRoom->number << "\n";
    cout << "Тип номера: " << roomType->typeName << "\n";
    cout << "Дата заезда: " << checkinDate << "\n";
    cout << "Количество дней: " << days << "\n";
    cout << "Общая стоимость: " << formatPrice(totalPrice) << "\n\n";

    cout << "Подтвердить бронирование? (1 - Да, 2 - Нет): ";
    int confirm = readMenuChoice(1, 2);

    if (confirm != 1) {
        cout << "Бронирование отменено.\n";
        Sleep(2000);
        return;
    }

    // Создание бронирования
    int maxId = 0;
    for (const auto& booking : bookings) {
        if (booking->getId() > maxId) {
            maxId = booking->getId();
        }
    }

    auto newBooking = make_shared<Booking>(maxId + 1, userLogin, roomId,
        checkinDate, days, totalPrice, false);

    bookings.push_back(newBooking);
    saveBookings();

    // Меняем статус номера только если он был свободен
    if (selectedRoom->status == "free") {
        selectedRoom->status = "booked";
        saveRooms();
    }

    cout << "\nЗаявка на бронирование отправлена!\n";
    cout << "Ваш номер заявки: " << newBooking->getId() << "\n";
    cout << "Ожидайте подтверждения администратора.\n";
    Sleep(3000);
}

// Подтверждение бронирований администратором
void RoomManager::reviewRequests() {
    vector<shared_ptr<Booking>> pendingBookings;

    for (auto& booking : bookings) {
        if (!booking->access) {
            pendingBookings.push_back(booking);
        }
    }

    if (pendingBookings.empty()) {
        clearScreen();
        cout << "Нет заявок на бронирование.\n";
        Sleep(2000);
        return;
    }

    bool exitReview = false;
    while (!exitReview && !pendingBookings.empty()) {
        clearScreen();

        cout << setfill('=') << setw(78) << "=" << setfill(' ') << endl;
        cout << "|" << setw(49) << "ЗАЯВКИ НА БРОНИРОВАНИЕ" << setw(28) << "|" << endl;
        cout << setfill('=') << setw(78) << "=" << setfill(' ') << endl;

        cout << "| " << setw(5) << "№"
            << " | " << setw(15) << "Гость"
            << " | " << setw(8) << "Комната"
            << " | " << setw(12) << "Заезд"
            << " | " << setw(4) << "Дней"
            << " | " << setw(15) << "Стоимость"
            << " |" << endl;

        cout << setfill('-') << setw(78) << "-" << setfill(' ') << endl;

        for (int i = 0; i < pendingBookings.size(); i++) {
            auto room = findById(pendingBookings[i]->roomId, rooms);
            int roomNumber = room ? room->number : 0;

            cout << "| " << setw(5) << (i + 1)
                << " | " << setw(15) << formatString(pendingBookings[i]->userLogin, 13)
                << " | " << setw(8) << roomNumber
                << " | " << setw(12) << pendingBookings[i]->date
                << " | " << setw(4) << pendingBookings[i]->days
                << " | " << setw(15) << formatString(formatPrice(pendingBookings[i]->totalPrice), 13)
                << " |" << endl;
        }

        cout << setfill('=') << setw(78) << "=" << setfill(' ') << endl;

        int choice = readInt("\nВыберите номер заявки для рассмотрения (0 - выход): ", 0, pendingBookings.size());

        if (choice == 0) {
            exitReview = true;
            continue;
        }

        auto selectedBooking = pendingBookings[choice - 1];
        auto room = findById(selectedBooking->roomId, rooms);

        clearScreen();

        // Показываем детали бронирования
        cout << "=== ДЕТАЛИ БРОНИРОВАНИЯ ===\n\n";
        cout << "Гость: " << selectedBooking->userLogin << "\n";
        cout << "Номер: " << (room ? to_string(room->number) : "не найден") << "\n";
        cout << "Дата заезда: " << selectedBooking->date << "\n";
        cout << "Количество дней: " << selectedBooking->days << "\n";
        cout << "Общая стоимость: " << formatPrice(selectedBooking->totalPrice) << "\n\n\n";

        // Показываем календарь номера
        if (room) {
            displayRoomCalendarAdmin(room->getId());
        }

        cout << "\nДействие с заявкой:\n";
        cout << "1 - Подтвердить бронирование\n";
        cout << "2 - Отклонить заявку\n";
        cout << "3 - Вернуться к списку\n";
        cout << "Выберите действие: ";

        int action = readMenuChoice(1, 3);

        switch (action) {
        case 1: {
            // Проверяем, не занят ли номер на эти даты другим бронированием
            if (isRoomAvailableForDates(selectedBooking->roomId, selectedBooking->date, selectedBooking->days)) {
                selectedBooking->access = true;
                cout << "\nБронирование подтверждено!\n";
                pendingBookings.erase(pendingBookings.begin() + (choice - 1));
            }
            else {
                cout << "\nНомер уже занят на эти даты другим бронированием!\n";
                cout << "Заявку нельзя подтвердить.\n";
                Sleep(2000);
            }
            break;
        }
        case 2: {
            // Освобождаем номер, если он был забронирован
            if (room && room->status == "booked") {
                // Проверяем, нет ли других подтвержденных бронирований на этот номер
                bool hasOtherBookings = false;
                for (const auto& booking : bookings) {
                    if (booking->roomId == room->getId() && booking->access &&
                        booking->getId() != selectedBooking->getId()) {
                        hasOtherBookings = true;
                        break;
                    }
                }

                if (!hasOtherBookings) {
                    room->status = "free";
                }
            }

            // Удаляем бронирование
            for (auto it = bookings.begin(); it != bookings.end(); ++it) {
                if ((*it)->getId() == selectedBooking->getId()) {
                    bookings.erase(it);
                    break;
                }
            }

            cout << "\nЗаявка отклонена!\n";
            pendingBookings.erase(pendingBookings.begin() + (choice - 1));
            break;
        }
        case 3:
            cout << "\nВозврат к списку заявок...\n";
            break;
        }

        saveRooms();
        saveBookings();
        Sleep(2000);
    }

    clearScreen();
    cout << "Рассмотрение заявок завершено.\n";
    Sleep(2000);
}

// Добавление номера администратором
void RoomManager::addRoom(RoomManager& roomManager) {
    clearScreen();

    int id, number, typeId;
    string additionalFeatures;

    // Ввод ID с проверкой уникальности
    id = readInt("Введите ID номера: ", 1);
    while (!roomManager.isIdUnique(id)) {
        cout << "Ошибка: ID уже существует. ";
        id = readInt("Введите другой ID: ", 1);
    }

    // Ввод номера комнаты
    number = readInt("Введите номер комнаты (1-999): ", 1, 999);

    // Проверка уникальности номера комнаты
    for (const auto& room : rooms) {
        if (room->number == number) {
            cout << "Ошибка: номер комнаты " << number << " уже существует!\n";
            Sleep(2000);
            return;
        }
    }

    clearScreen();
    cout << "=== ВЫБОР ТИПА НОМЕРА ===\n\n";

    if (roomTypeManager) {
        // Показываем доступные типы номеров
        cout << "Доступные типы номеров:\n";
        roomTypeManager->displayRoomTypesBrief();

        // Выбор типа
        cout << "\nВыберите ID типа номера из списка выше: ";
        typeId = readInt("", 1);

        // Проверка существования типа
        while (!roomTypeManager->roomTypeExists(typeId)) {
            cout << "Тип номера с ID " << typeId << " не найден!\n";
            cout << "Выберите ID из списка или 0 для выхода: ";
            typeId = readInt("", 0);

            if (typeId == 0) {
                cout << "Добавление номера отменено.\n";
                Sleep(2000);
                return;
            }
        }

        // Показываем информацию о выбранном типе
        auto roomType = roomTypeManager->getRoomTypeById(typeId);
        if (roomType) {
            cout << "\n Выбран тип: " << roomType->typeName << "\n";
            cout << "   Описание: " << roomType->description << "\n";
            cout << "   Цена за ночь: " << formatPrice(roomType->basePrice) << "\n";
            cout << "   Максимум гостей: " << roomType->maxGuests << "\n";

            if (!roomType->features.empty()) {
                cout << "   Удобства: ";
                for (size_t i = 0; i < roomType->features.size(); i++) {
                    cout << roomType->features[i];
                    if (i != roomType->features.size() - 1) cout << ", ";
                }
                cout << "\n";
            }
        }
    }
    else {
        // Если менеджер типов не доступен
        cout << "Менеджер типов номеров не доступен.\n";
        cout << "Введите ID типа номера вручную: ";
        typeId = readInt("", 1);
    }

    cout << "\nВведите дополнительные особенности (через запятую): ";
    getline(cin, additionalFeatures);

    auto newRoom = make_shared<Room>(id, number, typeId, "free", additionalFeatures);
    rooms.push_back(newRoom);
    saveRooms();

    cout << "\nНомер №" << number << " успешно добавлен!\n";
    Sleep(2000);
}

// Редактирование номера
void RoomManager::editRoom() {
    clearScreen();

    int id = readInt("Введите ID номера для редактирования: ", 1);
    auto room = findById(id, rooms);

    if (!room) {
        cout << "Номер с ID " << id << " не найден.\n";
        Sleep(2000);
        return;
    }

    int choice;
    while (true) {
        clearScreen();

        cout << "Редактирование номера №" << room->number << " (ID: " << id << ")\n";
        cout << "Текущий статус: " << formatStatus(room->status) << "\n\n";

        cout << "\t=========== РЕДАКТИРОВАНИЕ НОМЕРА ===========\n";
        cout << "\t|                                           |\n";
        cout << "\t| 1. Изменение номера комнаты               |\n";
        cout << "\t| 2. Изменение типа номера                  |\n";
        cout << "\t| 3. Изменение статуса                      |\n";
        cout << "\t| 4. Изменение дополнительных особенностей  |\n";
        cout << "\t| 5. Просмотр календаря бронирований        |\n";
        cout << "\t| 6. Выход из редактирования                |\n";
        cout << "\t|                                           |\n";
        cout << "\t=============================================\n\n";
        cout << "\tВыберите пункт меню: ";

        choice = readMenuChoice(1, 6);

        switch (choice) {
        case 1: {
            cout << "Текущий номер комнаты: " << room->number << "\n";
            int newNumber = readInt("Введите новый номер комнаты: ", 1, 999);
            room->number = newNumber;
            cout << "Номер комнаты изменен.\n";
            Sleep(1000);
            break;
        }

        case 2: {
            cout << "Текущий тип номера: " << room->typeId << "\n";

            if (roomTypeManager) {
                cout << "\nДоступные типы номеров:\n";
                roomTypeManager->displayRoomTypesBrief();
            }

            int newTypeId = readInt("\nВведите новый ID типа номера: ", 1);

            // Проверка существования типа
            while (roomTypeManager && !roomTypeManager->roomTypeExists(newTypeId)) {
                cout << "Тип номера с ID " << newTypeId << " не найден!\n";
                cout << "Выберите ID из списка или 0 для выхода: ";
                newTypeId = readInt("", 0);

                if (newTypeId == 0) {
                    cout << "Редактирование типа номера отменено.\n";
                    Sleep(2000);
                    return;
                }
            }

            room->typeId = newTypeId;
            cout << "Тип номера изменен.\n";
            Sleep(1000);
            break;
        }

        case 3: {
            cout << "Текущий статус: " << formatStatus(room->status) << "\n\n";
            cout << "Доступные статусы:\n";
            cout << "1 - Свободен (free)\n";
            cout << "2 - Занят (occupied)\n";
            cout << "3 - Забронирован (booked)\n";
            cout << "4 - На уборке (cleaning)\n";
            cout << "5 - На ремонте (maintenance)\n";
            cout << "Выберите статус: ";

            int statusChoice = readMenuChoice(1, 5);
            switch (statusChoice) {
            case 1: room->status = "free"; break;
            case 2: room->status = "occupied"; break;
            case 3: room->status = "booked"; break;
            case 4: room->status = "cleaning"; break;
            case 5: room->status = "maintenance"; break;
            }
            cout << "Статус изменен на: " << formatStatus(room->status) << "\n";
            Sleep(1000);
            break;
        }

        case 4: {
            cout << "Текущие особенности: " << room->additionalFeatures << "\n";
            cout << "Введите новые особенности: ";
            getline(cin, room->additionalFeatures);
            cout << "Особенности изменены.\n";
            Sleep(1000);
            break;
        }

        case 5: {
            displayRoomCalendarAdmin(id);
            break;
        }

        case 6: {
            saveRooms();
            cout << "Редактирование завершено.\n";
            Sleep(2000);
            return;
        }
        }
    }
}

// Удаление номера
void RoomManager::removeRoom() {
    clearScreen();

    int id = readInt("Введите ID номера для удаления: ", 1);

    for (auto it = rooms.begin(); it != rooms.end(); ++it) {
        if ((*it)->getId() == id) {
            int roomNumber = (*it)->number;

            cout << "Вы уверены, что хотите удалить номер №" << roomNumber
                << "? (1 - Да, 2 - Нет): ";

            int confirm = readMenuChoice(1, 2);

            if (confirm == 1) {
                // Удаляем связанные бронирования
                for (auto bit = bookings.begin(); bit != bookings.end();) {
                    if ((*bit)->roomId == id) {
                        bit = bookings.erase(bit);
                    }
                    else {
                        ++bit;
                    }
                }

                rooms.erase(it);
                saveRooms();
                saveBookings();

                cout << "Номер №" << roomNumber << " (ID: " << id << ") удален.\n";
            }
            else {
                cout << "Удаление отменено.\n";
            }

            Sleep(2000);
            return;
        }
    }

    cout << "Номер с ID " << id << " не найден.\n";
    Sleep(2000);
}

// Отображение бронирований пользователя
void RoomManager::displayUserBookings(const string& userLogin) {
    clearScreen();

    vector<shared_ptr<Booking>> userBookings;

    for (const auto& booking : bookings) {
        if (booking->userLogin == userLogin) {
            userBookings.push_back(booking);
        }
    }

    if (userBookings.empty()) {
        cout << "У вас нет бронирований.\n";
        Sleep(2000);
        return;
    }

    // Таблица бронирований пользователя
    cout << "|" << setfill('=') << setw(93) << "|" << setfill(' ') << endl;
    cout << "|" << setw(55) << "ВАШИ БРОНИРОВАНИЯ" << setw(38) << "|" << endl;
    cout << "|" << setfill('=') << setw(93) << "|" << setfill(' ') << endl;

    cout << "| " << setw(6) << "ID" << " | "
        << setw(6) << "Номер" << " | "
        << setw(12) << "Заезд" << " | "
        << setw(12) << "Выезд" << " | "
        << setw(6) << "Дней" << " | "
        << setw(15) << "Стоимость" << " | "
        << setw(15) << "Статус" << " |" << endl;

    cout << "|" << setfill('-') << setw(93) << "|" << setfill(' ') << endl;

    for (const auto& booking : userBookings) {
        auto room = findById(booking->roomId, rooms);
        int roomNumber = room ? room->number : 0;

        // Рассчитываем дату выезда
        string checkoutDateStr = "";
        if (booking->access) {
            tm checkinDate = {};
            string dateStr = booking->date;

            int day, month, year;
            char dot1, dot2;
            istringstream dateStream(dateStr);
            dateStream >> day >> dot1 >> month >> dot2 >> year;

            checkinDate.tm_mday = day;
            checkinDate.tm_mon = month - 1;
            checkinDate.tm_year = year - 1900;

            time_t checkinTime = mktime(&checkinDate);
            if (checkinTime != -1) {
                tm checkoutDate;
                localtime_s(&checkoutDate, &checkinTime);
                checkoutDate.tm_mday += booking->days;
                time_t checkoutTime = mktime(&checkoutDate);
                if (checkoutTime != -1) {
                    localtime_s(&checkoutDate, &checkoutTime);

                    stringstream checkoutSS;
                    checkoutSS << setw(2) << setfill('0') << checkoutDate.tm_mday << "."
                        << setw(2) << setfill('0') << (checkoutDate.tm_mon + 1) << "."
                        << (checkoutDate.tm_year + 1900);
                    checkoutDateStr = checkoutSS.str();
                }
            }
        }

        // Определяем статус
        string statusStr = booking->access ? "Подтверждено" : "Ожидание";

        cout << "| " << setw(6) << booking->getId() << " | "
            << setw(6) << roomNumber << " | "
            << setw(12) << booking->date << " | "
            << setw(12) << (checkoutDateStr.empty() ? "-" : checkoutDateStr) << " | "
            << setw(6) << booking->days << " | "
            << setw(15) << formatString(formatPrice(booking->totalPrice), 13) << " | "
            << setw(15) << statusStr << " |" << endl;
    }

    cout << "|" << setfill('=') << setw(93) << "|" << setfill(' ') << endl;
    cout << "|" << setw(81) << "ПРИМЕЧАНИЕ: можно отменить только бронирования со статусом 'Ожидание'" << setw(12) << "|" << endl;
    cout << "|" << setfill('=') << setw(93) << "|" << setfill(' ') << endl;

    cout << "\nНажмите Enter для продолжения...";
    cin.get();
}

// Отображение всех бронирований (для администратора)
void RoomManager::displayAllBookings() {
    clearScreen();

    if (bookings.empty()) {
        cout << "Нет бронирований.\n";
        Sleep(2000);
        return;
    }

    // Сортируем бронирования по дате
    sort(bookings.begin(), bookings.end(),
        [](const shared_ptr<Booking>& a, const shared_ptr<Booking>& b) {
            if (a->date != b->date) return a->date < b->date;
            return a->getId() < b->getId();
        });

    // Таблица всех бронирований
    cout << "|" << setfill('=') << setw(111) << "|" << setfill(' ') << endl;
    cout << "|" << setw(59) << "ВСЕ БРОНИРОВАНИЯ" << setw(52) << "|" << endl;
    cout << "|" << setfill('=') << setw(111) << "|" << setfill(' ') << endl;

    cout << "| " << setw(6) << "ID" << " | "
        << setw(15) << "Гость" << " | "
        << setw(6) << "Номер" << " | "
        << setw(12) << "Заезд" << " | "
        << setw(12) << "Выезд" << " | "
        << setw(6) << "Дней" << " | "
        << setw(15) << "Стоимость" << " | "
        << setw(15) << "Статус" << " |" << endl;

    cout << "|" << setfill('-') << setw(111) << "|" << setfill(' ') << endl;

    for (const auto& booking : bookings) {
        auto room = findById(booking->roomId, rooms);
        int roomNumber = room ? room->number : 0;

        // Рассчитываем дату выезда
        string checkoutDateStr = "";
        if (booking->access) {
            tm checkinDate = {};
            string dateStr = booking->date;

            int day, month, year;
            char dot1, dot2;
            istringstream dateStream(dateStr);
            dateStream >> day >> dot1 >> month >> dot2 >> year;

            checkinDate.tm_mday = day;
            checkinDate.tm_mon = month - 1;
            checkinDate.tm_year = year - 1900;

            time_t checkinTime = mktime(&checkinDate);
            if (checkinTime != -1) {
                tm checkoutDate;
                localtime_s(&checkoutDate, &checkinTime);
                checkoutDate.tm_mday += booking->days;
                time_t checkoutTime = mktime(&checkoutDate);
                if (checkoutTime != -1) {
                    localtime_s(&checkoutDate, &checkoutTime);

                    stringstream checkoutSS;
                    checkoutSS << setw(2) << setfill('0') << checkoutDate.tm_mday << "."
                        << setw(2) << setfill('0') << (checkoutDate.tm_mon + 1) << "."
                        << (checkoutDate.tm_year + 1900);
                    checkoutDateStr = checkoutSS.str();
                }
            }
        }

        // Определяем статус
        string statusStr = booking->access ? "Подтверждено" : "Ожидание";

        cout << "| " << setw(6) << booking->getId() << " | "
            << setw(15) << formatString(booking->userLogin, 13) << " | "
            << setw(6) << roomNumber << " | "
            << setw(12) << booking->date << " | "
            << setw(12) << (checkoutDateStr.empty() ? "-" : checkoutDateStr) << " | "
            << setw(6) << booking->days << " | "
            << setw(15) << formatString(formatPrice(booking->totalPrice), 13) << " | "
            << setw(15) << statusStr << " |" << endl;
    }

    cout << "|" << setfill('=') << setw(111) << "|" << setfill(' ') << endl;


    cout << "\nНажмите Enter для продолжения...";
    cin.get();
}

// Отображение номеров
void RoomManager::displayRooms(int key) {
    clearScreen();

    if (rooms.empty()) {
        cout << "Список номеров пуст.\n";
        Sleep(2000);
        return;
    }

    // Таблица номеров
    cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;

    if (key == 0) {
        cout << "|" << setw(65) << "ДОСТУПНЫЕ НОМЕРА" << setw(56) << "|" << endl;
    }
    else {
        cout << "|" << setw(65) << "ВСЕ НОМЕРА" << setw(56) << "|" << endl;
    }

    cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;

    cout << "| " << setw(4) << "ID" << " | "
        << setw(6) << "Номер" << " | "
        << setw(15) << "Тип" << " | "
        << setw(15) << "Статус" << " | "
        << setw(12) << "Цена/ночь" << " | "
        << setw(8) << "Гостей" << " | "
        << setw(40) << "Особенности" << " |" << endl;

    cout << "|" << setfill('-') << setw(121) << "|" << setfill(' ') << endl;

    for (const auto& room : rooms) {
        // Для обычных пользователей не показываем номера на ремонте
        if (key == 0 && room->status == "maintenance") {
            continue;
        }

        auto roomType = roomTypeManager->getRoomTypeById(room->typeId);
        string typeName = roomType ? roomType->typeName : "Неизвестно";
        string price = roomType ? formatPrice(roomType->basePrice) : "0.00 руб.";
        int maxGuests = roomType ? roomType->maxGuests : 0;

        cout << "| " << setw(4) << room->getId() << " | "
            << setw(6) << room->number << " | "
            << setw(15) << formatString(typeName, 13) << " | "
            << setw(15) << formatStatus(room->status) << " | "
            << setw(12) << price << " | "
            << setw(8) << maxGuests << " | "
            << setw(40) << formatString(room->additionalFeatures, 38) << " |" << endl;
    }

    cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;

    cout << "Нажмите Enter чтобы выйти...";
    cin.get();
}

// Расчет стоимости проживания
double RoomManager::calculatePrice(int roomId, int days) {
    auto room = findById(roomId, rooms);
    if (!room) return 0.0;

    auto roomType = roomTypeManager->getRoomTypeById(room->typeId);
    if (!roomType) return 0.0;

    double basePrice = roomType->basePrice;

    double total = basePrice * days;

    // Скидка 10% за проживание более 7 дней
    if (days > 7) {
        total *= 0.9;
    }

    // Скидка 20% за проживание более 14 дней
    else if (days > 14) {
        total *= 0.8;
    }

    return total;
}

// Удаление бронирований пользователя
void RoomManager::removeUserBookings(const string& userLogin) {
    for (auto it = bookings.begin(); it != bookings.end();) {
        if ((*it)->userLogin == userLogin) {
            // Освобождаем номер
            auto room = findById((*it)->roomId, rooms);
            if (room && room->status == "occupied") {
                room->status = "free";
            }

            it = bookings.erase(it);
        }
        else {
            ++it;
        }
    }

    saveRooms();
    saveBookings();
}

// Поиск и фильтрация номеров
void RoomManager::searchFilterRooms() {
    clearScreen();

    int choice;
    cout << "=========== ПОИСК И ФИЛЬТРАЦИЯ НОМЕРОВ ===========\n";
    cout << "|                                                |\n";
    cout << "| 1. Поиск по номеру комнаты                     |\n";
    cout << "| 2. Поиск по типу номера                        |\n";
    cout << "| 3. Поиск по статусу                            |\n";
    cout << "| 4. Фильтр по цене (диапазон)                   |\n";
    cout << "| 5. Фильтр по наличию удобств                   |\n";
    cout << "| 6. Выход                                       |\n";
    cout << "|                                                |\n";
    cout << "=================================================\n\n";
    cout << "Выберите пункт меню: ";

    choice = readMenuChoice(1, 6);

    vector<shared_ptr<Room>> results;

    switch (choice) {
    case 1: {
        int roomNumber = readInt("Введите номер комнаты: ", 1, 999);
        for (const auto& room : rooms) {
            if (room->number == roomNumber) {
                results.push_back(room);
            }
        }
        break;
    }

    case 2: {
        int typeId = readInt("Введите ID типа номера: ", 1);
        for (const auto& room : rooms) {
            if (room->typeId == typeId) {
                results.push_back(room);
            }
        }
        break;
    }

    case 3: {
        cout << "\n1 - Свободен\n";
        cout << "2 - Занят\n";
        cout << "3 - Забронирован\n";
        cout << "4 - На уборке\n";
        cout << "5 - На ремонте\n";
        cout << "Выберите статус: ";


        int statusChoice = readMenuChoice(1, 5);
        string status;

        switch (statusChoice) {
        case 1: status = "free"; break;
        case 2: status = "occupied"; break;
        case 3: status = "booked"; break;
        case 4: status = "cleaning"; break;
        case 5: status = "maintenance"; break;
        }

        for (const auto& room : rooms) {
            if (room->status == status) {
                results.push_back(room);
            }
        }
        break;
    }

    case 4: {
        double minPrice = readDouble("Введите минимальную цену: ", 0);
        double maxPrice = readDouble("Введите максимальную цену: ", minPrice);

        for (const auto& room : rooms) {
            auto roomType = roomTypeManager->getRoomTypeById(room->typeId);
            if (roomType && roomType->basePrice >= minPrice && roomType->basePrice <= maxPrice) {
                results.push_back(room);
            }
        }
        break;
    }

    case 5: {
        cout << "Введите удобство для поиска: ";
        string feature;
        getline(cin, feature);

        for (const auto& room : rooms) {
            if (containsIgnoreCase(room->additionalFeatures, feature)) {
                results.push_back(room);
            }
        }
        break;
    }

    case 6:
        return;
    }

    clearScreen();

    if (results.empty()) {
        cout << "По вашему запросу ничего не найдено.\n";
    }
    else {
        // Таблица найденных номеров
        cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;
        cout << "|" << setw(58) << "РЕЗУЛЬТАТЫ ПОИСКА/ФИЛЬТРАЦИИ (" + to_string(results.size()) + " НОМЕРОВ)" << setw(63) << "|" << endl;
        cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;

        cout << "| " << setw(4) << "ID" << " | "
            << setw(6) << "Номер" << " | "
            << setw(15) << "Тип" << " | "
            << setw(15) << "Статус" << " | "
            << setw(12) << "Цена/ночь" << " | "
            << setw(8) << "Гостей" << " | "
            << setw(40) << "Особенности" << " |" << endl;

        cout << "|" << setfill('-') << setw(121) << "|" << setfill(' ') << endl;

        for (const auto& room : results) {
            auto roomType = roomTypeManager->getRoomTypeById(room->typeId);
            string typeName = roomType ? roomType->typeName : "Неизвестно";
            string price = roomType ? formatPrice(roomType->basePrice) : "0.00 руб.";
            int maxGuests = roomType ? roomType->maxGuests : 0;

            cout << "| " << setw(4) << room->getId() << " | "
                << setw(6) << room->number << " | "
                << setw(15) << formatString(typeName, 13) << " | "
                << setw(15) << formatStatus(room->status) << " | "
                << setw(12) << price << " | "
                << setw(8) << maxGuests << " | "
                << setw(40) << formatString(room->additionalFeatures, 38) << " |" << endl;
        }

        cout << "|" << setfill('=') << setw(121) << "|" << setfill(' ') << endl;
    }

    cout << "\nНажмите Enter для продолжения...";
    cin.get();
}

// Сортировка номеров
void RoomManager::sortRooms() {
    clearScreen();

    int choice;
    cout << "=========== СОРТИРОВКА НОМЕРОВ ===========\n";
    cout << "|                                        |\n";
    cout << "| 1. По номеру комнаты (возрастание)     |\n";
    cout << "| 2. По номеру комнаты (убывание)        |\n";
    cout << "| 3. По цене (возрастание)               |\n";
    cout << "| 4. По цене (убывание)                  |\n";
    cout << "| 5. По статусу                          |\n";
    cout << "| 6. Отмена                              |\n";
    cout << "|                                        |\n";
    cout << "=========================================\n\n";
    cout << "Выберите пункт меню: ";

    choice = readMenuChoice(1, 6);

    switch (choice) {
    case 1:
        sort(rooms.begin(), rooms.end(), [](const shared_ptr<Room>& a, const shared_ptr<Room>& b) {
            return a->number < b->number;
            });
        break;

    case 2:
        sort(rooms.begin(), rooms.end(), [](const shared_ptr<Room>& a, const shared_ptr<Room>& b) {
            return a->number > b->number;
            });
        break;

    case 3:
        sort(rooms.begin(), rooms.end(), [this](const shared_ptr<Room>& a, const shared_ptr<Room>& b) {
            auto typeA = roomTypeManager->getRoomTypeById(a->typeId);
            auto typeB = roomTypeManager->getRoomTypeById(b->typeId);
            double priceA = typeA ? typeA->basePrice : 0;
            double priceB = typeB ? typeB->basePrice : 0;
            return priceA < priceB;
            });
        break;

    case 4:
        sort(rooms.begin(), rooms.end(), [this](const shared_ptr<Room>& a, const shared_ptr<Room>& b) {
            auto typeA = roomTypeManager->getRoomTypeById(a->typeId);
            auto typeB = roomTypeManager->getRoomTypeById(b->typeId);
            double priceA = typeA ? typeA->basePrice : 0;
            double priceB = typeB ? typeB->basePrice : 0;
            return priceA > priceB;
            });
        break;

    case 5:
        sort(rooms.begin(), rooms.end(), [](const shared_ptr<Room>& a, const shared_ptr<Room>& b) {
            return a->status < b->status;
            });
        break;

    case 6:
        return;
    }

    saveRooms();
    cout << "\nСортировка выполнена.\n";
    Sleep(2000);
}

bool RoomManager::cancelBookingByUser(int bookingId, const string& userLogin) {
    // Находим бронирование
    for (auto it = bookings.begin(); it != bookings.end(); ++it) {
        if ((*it)->getId() == bookingId) {
            // Проверяем, что это бронирование принадлежит пользователю
            if ((*it)->userLogin != userLogin) {
                cout << "Ошибка: такое бронирование не существует.\n";
                return false;
            }

            // Проверяем, что бронирование еще не подтверждено
            if ((*it)->access) {
                cout << "Ошибка: подтвержденное бронирование можно отменить только через администратора.\n";
                return false;
            }

            // Находим соответствующий номер
            auto room = findById((*it)->roomId, rooms);
            if (room) {
                // Проверяем, есть ли другие бронирования у этого номера
                bool hasOtherBookings = false;
                for (const auto& otherBooking : bookings) {
                    if (otherBooking->roomId == room->getId() &&
                        otherBooking->getId() != bookingId &&
                        otherBooking->access) {
                        hasOtherBookings = true;
                        break;
                    }
                }

                // Если нет других подтвержденных бронирований, меняем статус номера
                if (!hasOtherBookings && room->status == "booked") {
                    room->status = "free";
                }
            }

            // Удаляем бронирование
            int deletedId = (*it)->getId();
            bookings.erase(it);
            saveBookings();
            saveRooms();

            cout << "Бронирование ID " << deletedId << " успешно отменено.\n";
            return true;
        }
    }

    cout << "Ошибка: бронирование с ID " << bookingId << " не найдено.\n";
    return false;
}

// Отмена бронирования администратором
bool RoomManager::cancelBookingByAdmin(int bookingId) {
    // Находим бронирование
    for (auto it = bookings.begin(); it != bookings.end(); ++it) {
        if ((*it)->getId() == bookingId) {
            // Сохраняем информацию для отчета
            string userLogin = (*it)->userLogin;
            int roomId = (*it)->roomId;

            // Находим соответствующий номер
            auto room = findById(roomId, rooms);
            if (room) {
                // Проверяем, есть ли другие бронирования у этого номера
                bool hasOtherBookings = false;
                for (const auto& otherBooking : bookings) {
                    if (otherBooking->roomId == roomId &&
                        otherBooking->getId() != bookingId &&
                        otherBooking->access) {
                        hasOtherBookings = true;
                        break;
                    }
                }

                // Если нет других подтвержденных бронирований, меняем статус номера
                if (!hasOtherBookings) {
                    if ((*it)->access && room->status == "occupied") {
                        room->status = "free";
                    }
                    else if (!(*it)->access && room->status == "booked") {
                        room->status = "free";
                    }
                }
            }

            // Удаляем бронирование
            int deletedId = (*it)->getId();
            bookings.erase(it);
            saveBookings();
            saveRooms();

            cout << "Бронирование ID " << deletedId << " пользователя " << userLogin << " успешно отменено.\n";
            return true;
        }
    }

    cout << "Ошибка: бронирование с ID " << bookingId << " не найдено.\n";
    return false;
}