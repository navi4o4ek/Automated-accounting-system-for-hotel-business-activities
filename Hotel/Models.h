#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include <conio.h>
#include <cstdlib>
#include <functional>
#include <ctime>
#include <memory>
#include <map>
#include <windows.h>
#define PASSWORD_KEY 3
using namespace std;

// Абстрактный базовый класс Record
class Record {
protected:
    int id;
    static int recordCount; 
public:
    Record();
    Record(int id);
    virtual ~Record();

    virtual void saveToFile(ofstream& fout) const = 0;
    virtual void loadFromFile(istream& fin) = 0;
    virtual void display() const = 0;

    int getId() const;
    void setId(int newId);

    static int getRecordCount();

    bool operator==(const Record& other) const;
    bool operator!=(const Record& other) const;
    friend ostream& operator<<(ostream& os, const Record& record);
};

// Класс типа номера
class RoomType : public Record {
public:
    string typeName;
    string description;
    double basePrice;
    int maxGuests;
    vector<string> features;

    RoomType();
    RoomType(int id, const string& typeName, const string& description,
        double basePrice, int maxGuests, const vector<string>& features = {});

    void saveToFile(ofstream& fout) const override;
    void loadFromFile(istream& fin) override;
    void display() const override;

    // Перегрузка методов
    void display(bool showDetails) const;

    // Перегрузка операторов
    friend ostream& operator<<(ostream& os, const RoomType& roomType);
    bool operator==(const string& type) const;
};


// Класс пользователя системы
class User : public Record {
private:
    string password; 
public:
    string login;
    string lastName, firstName, middleName, phone;
    bool isAdmin, access;

    User();
    User(int id, const string& login, const string& password,
        const string& lastName, const string& firstName, const string& middleName, const string& phone,
        bool isAdmin, bool access);

    void saveToFile(ofstream& fout) const override;
    void loadFromFile(istream& fin) override;
    void display() const override;
    void display(bool detailed) const; 

    friend bool verifyPassword(const User& user, const string& inputPassword);

    friend ostream& operator<<(ostream& os, const User& user);
    friend istream& operator>>(istream& is, User& user);
    bool operator<(const User& other) const;
};

bool verifyPassword(const User& user, const string& inputPassword);
ostream& operator<<(ostream& os, const User& user);
istream& operator>>(istream& is, User& user);


// Класс номера
class Room : public Record {
public:
    int number;
    int typeId; 
    string status; 
    string additionalFeatures;

    Room();
    Room(int id, int number, int typeId, const string& status, const string& additionalFeatures);

    void saveToFile(ofstream& fout) const override;
    void loadFromFile(istream& fin) override;
    void display() const override;

    // Перегрузка операторов
    friend ostream& operator<<(ostream& os, const Room& room);
    bool operator==(int roomNumber) const;
};


// Класс бронирования
class Booking : public Record {
public:
    string userLogin, date;
    int roomId;
    int days;
    double totalPrice;
    bool access; 

    Booking();
    Booking(int id, const string& userLogin, int roomId, const string& date, int days, double totalPrice, bool access);

    void saveToFile(ofstream& fout) const override;
    void loadFromFile(istream& fin) override;
    void display() const override;

    friend ostream& operator<<(ostream& os, const Booking& booking);
};


// Класс управления типами номеров
class RoomTypeManager {
    vector<shared_ptr<RoomType>> roomTypes;
    string roomTypesFile;

public:
    RoomTypeManager(const string& roomTypesFile);

    void loadRoomTypes();
    void saveRoomTypes();
    bool isIdUnique(int id);
    shared_ptr<RoomType> getRoomTypeById(int id) const;
    void addRoomType(RoomTypeManager& roomTypeManager);
    void editRoomType();
    void removeRoomType();
    void displayRoomTypes();
    void displayRoomTypesBrief() const;
    bool roomTypeExists(int typeId) const;
};


// Класс управления номерами
class RoomManager {
    vector<shared_ptr<Room>> rooms;
    vector<shared_ptr<Booking>> bookings;
    string roomsFile;
    string bookingsFile;
    shared_ptr<RoomTypeManager> roomTypeManager; 

public:
    RoomManager(const string& roomsFile, const string& bookingsFile, shared_ptr<RoomTypeManager> roomTypeManager);        

    void bookRoom(string userLogin);
    void reviewRequests();
    void loadRooms();
    void loadBookings();
    void saveRooms();
    void saveBookings();
    void displayRoomCalendarAdmin(int roomId) const;
    void displayRoomCalendarGuest(int roomId) const;
    bool isRoomAvailableForDates(int roomId, const string& checkinDate, int days) const;
    void addRoom(RoomManager& roomManager);
    void editRoom();
    void removeRoom();
    void removeUserBookings(const string& userLogin);
    void displayUserBookings(const string& userLogin);
    void displayAllBookings();
    void displayRooms(int key);
    void searchFilterRooms();
    void sortRooms();
    double calculatePrice(int roomId, int days);
    bool isIdUnique(int id);
    bool isRoomAvailable(int roomId);
    bool cancelBookingByUser(int bookingId, const string& userLogin);
    bool cancelBookingByAdmin(int bookingId);

    // Шаблонный метод
    template<typename T>
    shared_ptr<T> findById(int id, const vector<shared_ptr<T>>& collection) const;
};


// Класс управления пользователями
class UserManager {
    vector<shared_ptr<User>> users;
    string usersFile;

public:
    UserManager(const string& usersFile);

    shared_ptr<User> loginUser(const string& login, const string& password, bool adminRole);
    void addRegistration(const string& login, const string& password,
        const string& lastName, const string& firstName, const string& middleName,
        const string& phone, bool isAdmin);
    void reviewRegistrations();
    void loadUsers();
    void saveUsers();
    void addUser(UserManager& userManager);
    void editUser();
    void removeUser(const string& currentAdminLogin, RoomManager& roomManager);
    void displayUsers();
    bool isLoginUnique(const string& login);
};


// Меню
extern int mainMenu();
extern void regMenu(UserManager&);
extern void authMenu(UserManager&, RoomManager&, RoomTypeManager&);
extern void adminMenu(UserManager&, RoomManager&, RoomTypeManager&, const string&);
extern void adminMenuUsers(UserManager&, RoomManager&, const string&);
extern void adminMenuRooms(RoomManager&, RoomTypeManager&);
extern void adminMenuRoomTypes(RoomTypeManager&);
extern void userMenu(RoomManager&, RoomTypeManager&, const string&);

// Вспомогательные функции
extern string encrypt(const string& input);
extern string getPasswordHidden();
extern void clearScreen();
extern bool isValidPassword(const string& password);
extern bool isValidPhone(const string& phone);
extern int readInt(const string& prompt, int min = 0, int max = INT_MAX);
extern int readMenuChoice(int min, int max);
extern double readDouble(const string& prompt, double min = 0.0, double max = DBL_MAX);
extern string readString(const string& prompt, bool allowEmpty = false);
extern string formatPrice(double price);
extern string formatStatus(const string& status);
extern bool isValidDate(const string& date);
extern string getCurrentDate();
extern string toLowerCase(const string& str);
extern string toUpperCase(const string& str);
extern bool containsIgnoreCase(const string& str, const string& substr);
extern bool isDateGreater(const string& date1, const string& date2);
extern bool isDateGreaterOrEqual(const string& date1, const string& date2);

// Вспомогательные функции для форматирования вывода
extern string formatString(const string& str, size_t maxWidth);
extern string formatPhoneNumber(const string& phone);