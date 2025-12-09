#include "Models.h"

int main()
{
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	UserManager userManager("users.txt");
	auto roomTypeManager = make_shared<RoomTypeManager>("roomtypes.txt");
	RoomManager roomManager("rooms.txt", "bookings.txt", roomTypeManager);

	while (1)
	{
		switch (mainMenu())
		{
		case 1: regMenu(userManager); break;
		case 2: authMenu(userManager, roomManager, *roomTypeManager); break;
		case 3: return 0;
		}
	}
}

// Главное меню 
extern int mainMenu()
{
	clearScreen();
	cout << "\t======== ГЛАВНОЕ МЕНЮ ========\n";
	cout << "\t|                            |\n";
	cout << "\t| 1. Регистрация             |\n";
	cout << "\t| 2. Авторизация             |\n";
	cout << "\t| 3. Выход                   |\n";
	cout << "\t|                            |\n";
	cout << "\t==============================\n\n";
	cout << "\tВыберите пункт меню: ";
	return readMenuChoice(1, 3);
}

extern void regMenu(UserManager& userManager)
{
	register int regChoice;
	while (1)
	{
		clearScreen();
		cout << "\t============= МЕНЮ РЕГИСТРАЦИИ =============\n";
		cout << "\t|                                          |\n";
		cout << "\t| 1. Зарегистрироваться как пользователь   |\n";
		cout << "\t| 2. Зарегистрироваться как администратор  |\n";
		cout << "\t| 3. Выход                                 |\n";
		cout << "\t|                                          |\n";
		cout << "\t============================================\n\n";
		cout << "\tВыберите пункт меню: ";
		regChoice = readMenuChoice(1, 3);

		if (regChoice == 1 || regChoice == 2)
		{
			string login, password, lastName, firstName, middleName, phone;
			cout << "\nВведите логин: ";
			login = readString("", false);

			while (!userManager.isLoginUnique(login))
			{
				cout << "Ошибка: логин уже используется. Попробуйте другой вариант: ";
				login = readString("", false);
			}

			cout << "Введите пароль (не менее 8 символов, хотя бы одна цифра, одна заглавная и одна строчная буква): ";
			do
			{
				password = readString("", false);
			} while (!isValidPassword(password));

			cout << "Введите фамилию: ";
			lastName = readString("", false);
			cout << "Введите имя: ";
			firstName = readString("", false);
			cout << "Введите отчество: ";
			middleName = readString("", false);
			cout << "Введите телефон: ";
			phone = readString("", false);
			while (!isValidPhone(phone)) {
				phone = readString("", false);
			}

			bool isAdmin = (regChoice == 2);
			userManager.addRegistration(login, password, lastName, firstName, middleName, phone, isAdmin);

			cout << "Заявка отправлена на рассмотрение. Ожидайте подтверждение администратора.\n";
			cout << "\\" << setfill('=') << setw(90) << "/" << setfill(' ') << endl;
			Sleep(2000);
		}
		else
			break;
	}
}

// Меню авторизации 
extern void authMenu(UserManager& userManager, RoomManager& roomManager, RoomTypeManager& roomTypeManager)
{
	register int authChoice;
	while (1)
	{
		clearScreen();
		cout << "\t============= МЕНЮ АВТОРИЗАЦИИ =============\n";
		cout << "\t|                                          |\n";
		cout << "\t| 1. Авторизация пользователя              |\n";
		cout << "\t| 2. Авторизация администратора            |\n";
		cout << "\t| 3. Выход                                 |\n";
		cout << "\t|                                          |\n";
		cout << "\t============================================\n\n";
		cout << "\tВыберите пункт меню: ";
		authChoice = readMenuChoice(1, 3);

		if (authChoice == 1 || authChoice == 2)
		{
			string login, password;
			cout << "\nВведите логин: ";
			login = readString("", false);
			cout << "Введите пароль: ";
			password = getPasswordHidden();

			bool isAdmin = (authChoice == 2);
			shared_ptr<User> user = userManager.loginUser(login, password, isAdmin);
			Sleep(1000);

			if (user != nullptr)
			{
				cout << "Вход..." << endl;
				Sleep(2000);
				clearScreen();
				cout << "Добро пожаловать, " << login << "!\n\n";
				if (isAdmin)
					adminMenu(userManager, roomManager, roomTypeManager, login);
				else
				{
					Sleep(2000);
					userMenu(roomManager, roomTypeManager, login);
				}
			}
			else
			{
				cout << "Неверные учетные данные или доступ не подтвержден!\n";
				Sleep(2000);
			}
		}
		else
			break;
	}
}


// Меню пользователя
extern void userMenu(RoomManager& roomManager, RoomTypeManager& roomTypeManager, const string& userLogin)
{
	register int userChoice;
	while (1)
	{
		clearScreen();
		cout << "\t============ МЕНЮ ПОЛЬЗОВАТЕЛЯ ===========\n";
		cout << "\t|                                        |\n";
		cout << "\t| 1. Просмотр доступных номеров          |\n";
		cout << "\t| 2. Просмотр типов номеров              |\n";
		cout << "\t| 3. Бронирование номера                 |\n";
		cout << "\t| 4. Мои бронирования                    |\n";
		cout << "\t| 5. Отмена бронирования                 |\n";
		cout << "\t| 6. Поиск и фильтрация номеров          |\n";
		cout << "\t| 7. Расчет стоимости проживания         |\n";
		cout << "\t| 8. Выход                               |\n";
		cout << "\t|                                        |\n";
		cout << "\t==========================================\n\n";
		cout << "\tВыберите пункт меню: ";
		userChoice = readMenuChoice(1, 8);

		switch (userChoice)
		{
		case 1: roomManager.displayRooms(0); break;
		case 2: roomTypeManager.displayRoomTypes(); break;
		case 3: roomManager.bookRoom(userLogin); break;
		case 4: roomManager.displayUserBookings(userLogin); break;
		case 5: {
			// Сначала показываем текущие бронирования пользователя
			roomManager.displayUserBookings(userLogin);

			// Запрос ID бронирования для отмены
			int bookingId = readInt("\nВведите ID бронирования для отмены (0 - выход): ", 0);

			if (bookingId > 0) {
				// Подтверждение
				cout << "Вы уверены, что хотите отменить бронирование ID " << bookingId << "? (1 - Да, 2 - Нет): ";
				int confirm = readMenuChoice(1, 2);

				if (confirm == 1) {
					roomManager.cancelBookingByUser(bookingId, userLogin);
				}
				else {
					cout << "Отмена операции.\n";
				}
				Sleep(2000);
			}
			break;
		}
		case 6: roomManager.searchFilterRooms(); break;
		case 7:
		{
			clearScreen();
			int roomId, days;
			cout << "Введите ID номера: ";
			roomId = readInt("", 1);
			cout << "Введите количество дней: ";
			days = readInt("", 1, 30);
			double price = roomManager.calculatePrice(roomId, days);
			cout << "Стоимость проживания: " << price << " руб.\n";
			Sleep(2000);
			break;
		}
		case 8: return;
		}
	}
}


// Меню администратора 
extern void adminMenu(UserManager& userManager, RoomManager& roomManager, RoomTypeManager& roomTypeManager, const string& adminLogin)
{
	register int adminChoice;
	while (1)
	{
		cout << "\t=========== МЕНЮ АДМИНИСТРАТОРА ===========\n";
		cout << "\t|                                         |\n";
		cout << "\t| 1. Управление пользователями            |\n";
		cout << "\t| 2. Управление номерами                  |\n";
		cout << "\t| 3. Управление типами номеров            |\n";
		cout << "\t| 4. Выход                                |\n";
		cout << "\t|                                         |\n";
		cout << "\t===========================================\n\n";
		cout << "\tВыберите пункт меню: ";
		adminChoice = readMenuChoice(1, 4);

		switch (adminChoice)
		{
		case 1: adminMenuUsers(userManager, roomManager, adminLogin); break;
		case 2: adminMenuRooms(roomManager, roomTypeManager); break;
		case 3: adminMenuRoomTypes(roomTypeManager); break;
		case 4: return;
		}
	}
}

// Меню админа - пользователи 
extern void adminMenuUsers(UserManager& userManager, RoomManager& roomManager, const string& adminLogin)
{
	register int adminChoiceUsers;
	while (1)
	{
		clearScreen();
		cout << "\t======== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ========\n";
		cout << "\t|                                         |\n";
		cout << "\t| 1. Рассмотрение заявок на регистрацию   |\n";
		cout << "\t| 2. Просмотр аккаунтов пользователей     |\n";
		cout << "\t| 3. Добавление пользователя              |\n";
		cout << "\t| 4. Удаление пользователя                |\n";
		cout << "\t| 5. Редактирование пользователя          |\n";
		cout << "\t| 6. Назад                                |\n";
		cout << "\t|                                         |\n";
		cout << "\t===========================================\n\n";
		cout << "\tВыберите пункт меню: ";
		adminChoiceUsers = readMenuChoice(1, 6);

		switch (adminChoiceUsers)
		{
		case 1: userManager.reviewRegistrations(); break;
		case 2: userManager.displayUsers(); break;
		case 3: userManager.addUser(userManager); break;
		case 4: userManager.removeUser(adminLogin, roomManager); break;
		case 5: userManager.editUser(); break;
		case 6: clearScreen(); return;
		}
	}
}

// Меню админа - номера 
extern void adminMenuRooms(RoomManager& roomManager, RoomTypeManager& roomTypeManager)
{
	register int adminChoiceRooms;
	while (1)
	{
		clearScreen();
		cout << "\t========== УПРАВЛЕНИЕ НОМЕРАМИ ===============\n";
		cout << "\t|                                            |\n";
		cout << "\t| 1.  Просмотр календаря бронирований номера |\n";
		cout << "\t| 2.  Подтверждение бронирований             |\n";
		cout << "\t| 3.  Просмотр всех номеров                  |\n";
		cout << "\t| 4.  Просмотр всех бронирований             |\n";
		cout << "\t| 5.  Отмена бронирования                    |\n";
		cout << "\t| 6.  Добавление номера                      |\n";
		cout << "\t| 7.  Удаление номера                        |\n";
		cout << "\t| 8.  Редактирование номера                  |\n";
		cout << "\t| 9.  Поиск и фильтрация номеров             |\n";
		cout << "\t| 10. Сортировка номеров                     |\n";
		cout << "\t| 11. Расчет стоимости                       |\n";
		cout << "\t| 12. Назад                                  |\n";
		cout << "\t|                                            |\n";
		cout << "\t==============================================\n\n";
		cout << "\tВыберите пункт меню: ";
		adminChoiceRooms = readMenuChoice(1, 12);

		switch (adminChoiceRooms)
		{
		case 1: {
			int roomId = readInt("Введите ID номера: ", 1);
			clearScreen();
			roomManager.displayRoomCalendarAdmin(roomId);
			break;
		}
		case 2: roomManager.reviewRequests(); break;
		case 3: roomManager.displayRooms(1); break;
		case 4: roomManager.displayAllBookings(); break;
		case 5: {
			// Сначала показываем все бронирования
			roomManager.displayAllBookings();

			// Запрос ID бронирования для отмены
			int bookingId = readInt("\nВведите ID бронирования для отмены (0 - отмена): ", 0);

			if (bookingId > 0) {
				// Подтверждение
				cout << "Вы уверены, что хотите отменить бронирование ID " << bookingId << "? (1 - Да, 2 - Нет): ";
				int confirm = readMenuChoice(1, 2);

				if (confirm == 1) {
					roomManager.cancelBookingByAdmin(bookingId);
				}
				else {
					cout << "Отмена операции.\n";
				}
				Sleep(2000);
			}
			break;
		}
		case 6: roomManager.addRoom(roomManager); break;
		case 7: roomManager.removeRoom(); break;
		case 8: roomManager.editRoom(); break;
		case 9: roomManager.searchFilterRooms(); break;
		case 10: roomManager.sortRooms(); break;
		case 11:
		{
			clearScreen();
			int roomId, days;
			cout << "Введите ID номера: ";
			roomId = readInt("", 1);
			cout << "Введите количество дней: ";
			days = readInt("", 1, 30);
			double price = roomManager.calculatePrice(roomId, days);
			cout << "Стоимость проживания: " << price << " руб.\n";
			Sleep(2000);
			break;
		}
		case 12: clearScreen(); return;
		}
	}
}

// Меню администратора - типы номеров
extern void adminMenuRoomTypes(RoomTypeManager& roomTypeManager)
{
	register int adminChoiceTypes;
	while (1)
	{
		clearScreen();
		cout << "\t======= УПРАВЛЕНИЕ ТИПАМИ НОМЕРОВ =======\n";
		cout << "\t|                                       |\n";
		cout << "\t| 1. Просмотр типов номеров             |\n";
		cout << "\t| 2. Добавление типа номера             |\n";
		cout << "\t| 3. Удаление типа номера               |\n";
		cout << "\t| 4. Редактирование типа номера         |\n";
		cout << "\t| 5. Назад                              |\n";
		cout << "\t|                                       |\n";
		cout << "\t========================================\n\n";
		cout << "\tВыберите пункт меню: ";
		adminChoiceTypes = readMenuChoice(1, 5);

		switch (adminChoiceTypes)
		{
		case 1: roomTypeManager.displayRoomTypes(); break;
		case 2: roomTypeManager.addRoomType(roomTypeManager); break;
		case 3: roomTypeManager.removeRoomType(); break;
		case 4: roomTypeManager.editRoomType(); break;
		case 5: clearScreen(); return;
		}
	}
}