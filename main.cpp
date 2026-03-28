#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <map>
#include <ctime>
#include <Windows.h>
#include <algorithm> // Добавлено для std::find
using namespace std;


void setTextColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}


// Функции шифрования/дешифрования теперь работают с копией строки
string encrypt(string s) {
    string result = s;
    for (char& c : result) {
        c = c + 1;
    }
    return result;
}

string decrypt(string s) {
    string result = s;
    for (char& c : result) {
        c = c - 1;
    }
    return result;
}

// Класс Вопроса
class Question {
public:
    string text;
    vector<string> options;
    vector<int> correctOptions;

    Question() {} // Добавлен конструктор по умолчанию

    Question(string t, vector<string> opts, vector<int> correct)
        : text(t), options(opts), correctOptions(correct) {
    }
};

// Класс Теста
class Test {
public:
    string name;
    int questionCount;
    vector<Question> questions;
    map<string, vector<int>> userAnswers;
    map<string, bool> testCompleted;
    map<string, int> lastQuestionIndex;

    Test() : questionCount(0) {} // Инициализация questionCount

    Test(string n, int count) : name(n), questionCount(count) {}

    void addQuestion(Question q) {
        if (questions.size() < questionCount) {
            questions.push_back(q);
        }
    }

    bool isFull() const { // Добавлен const
        return questions.size() >= questionCount;
    }
};

// Класс Категории
class Category {
public:
    string name;
    vector<Test> tests;

    Category() {}

    Category(string n) : name(n) {}

    void addTest(Test t) {
        tests.push_back(t);
    }
};

// Базовый класс Пользователя
class User {
public:
    string login;
    string password;
    string role;

    User() {}

    User(string l, string p, string r) : login(l), role(r) {
        password = encrypt(p); // Сохраняем зашифрованный пароль
    }

    bool checkPassword(string p) const { // Добавлен const
        string decrypted = decrypt(password);
        return decrypted == p;
    }
};

// Класс Гостя
class Guest : public User {
public:
    string fullName;
    string address;
    string phone;
    vector<string> testHistory;
    vector<int> testCorrect;
    vector<int> testTotal;
    vector<double> testPercent;
    vector<int> testGrade;

    Guest() {}

    Guest(string l, string p, string f, string a, string ph)
        : User(l, p, "guest"), fullName(f), address(a), phone(ph) {
    }

    void addResult(string testName, int correct, int total, double percent, int grade) {
        testHistory.push_back(testName);
        testCorrect.push_back(correct);
        testTotal.push_back(total);
        testPercent.push_back(percent);
        testGrade.push_back(grade);
    }
};

// Класс Админа
class Admin : public User {
public:
    string name;

    Admin() {}

    Admin(string l, string p, string n) : User(l, p, "admin"), name(n) {}

    void changePassword(string newPass) {
        password = encrypt(newPass);
    }
};

// Основной класс управления системой
class TestManager {
private:
    vector<Category> categories;
    vector<Guest> guests;
    Admin admin;
    int currentGuestIndex;
    bool adminCreated;

public:
    TestManager() : currentGuestIndex(-1), adminCreated(false) {}

    void createFirstAdmin() {
        string login, pass, name;
        setTextColor(3);
        cout << "\nСоздание первого админа\n";
        setTextColor(7);
        cout << "Ваше имя: ";
        cin.ignore();
        getline(cin, name);
        cout << "Логин: ";
        cin >> login;
        cout << "Пароль: ";
        cin >> pass;
        admin = Admin(login, pass, name);
        adminCreated = true;
        cout << "Админ успешно создан!\n";
        system("pause");
        system("cls");
    }

    bool checkAdminExists() const { // Добавлен const
        return adminCreated;
    }

    bool adminLogin(string login, string pass) const { // Добавлен const
        return (admin.login == login && admin.checkPassword(pass));
    }

    string getAdminName() const { // Добавлен const
        return admin.name;
    }

    void addGuest() {
        string login, pass, fio, addr, phone;
        setTextColor(3);
        cout << "\nДобавление гостя\n";
        setTextColor(7);
        cout << "Логин: ";
        cin >> login;

        // Проверка существования логина
        auto it = find_if(guests.begin(), guests.end(), [&login](const Guest& g) {
            return g.login == login;
            });

        if (it != guests.end()) {
            cout << "Логин уже существует!\n";
            system("pause");
            return;
        }

        cout << "Пароль: ";
        cin >> pass;
        cout << "ФИО: ";
        cin.ignore();
        getline(cin, fio);
        cout << "Адрес: ";
        getline(cin, addr);
        cout << "Телефон: ";
        getline(cin, phone);

        guests.push_back(Guest(login, pass, fio, addr, phone));
        cout << "Гость добавлен!\n";
        system("pause");
    }

    void deleteGuest() {
        string login;
        cout << "\nВведите логин гостя для удаления: ";
        cin >> login;

        for (size_t i = 0; i < guests.size(); i++) {
            if (guests[i].login == login) {
                guests.erase(guests.begin() + i);
                cout << "Гость удален!\n";
                system("pause");
                return;
            }
        }
        cout << "Гость не найден!\n";
        system("pause");
    }

    void modifyGuest() {
        string login;
        cout << "\nВведите логин гостя для изменения: ";
        cin >> login;

        for (size_t i = 0; i < guests.size(); i++) { 
            if (guests[i].login == login) {
                string fio, addr, phone;
                cout << "Новое ФИО (Enter - пропустить): ";
                cin.ignore();
                getline(cin, fio);
                if (!fio.empty()) {
                    guests[i].fullName = fio;
                }

                cout << "Новый адрес (Enter - пропустить): ";
                getline(cin, addr);
                if (!addr.empty()) {
                    guests[i].address = addr;
                }

                cout << "Новый телефон (Enter - пропустить): ";
                getline(cin, phone);
                if (!phone.empty()) {
                    guests[i].phone = phone;
                }

                cout << "Данные обновлены!\n";
                system("pause");
                return;
            }
        }
        cout << "Гость не найден!\n";
        system("pause");
    }

    void listGuests() const { 
        cout << "\n=== СПИСОК ГОСТЕЙ ===\n";
        if (guests.empty()) {
            cout << "Гостей нет\n";
        }
        else {
            for (size_t i = 0; i < guests.size(); i++) {
                cout << "Логин: " << guests[i].login << ", ФИО: " << guests[i].fullName << "\n";
            }
        }
        system("pause");
    }

    void viewStatistics() {
        setTextColor(3);
        cout << "\n=== ПРОСМОТР СТАТИСТИКИ ===\n";
        setTextColor(7);
        cout << "1. По категориям\n";
        cout << "2. По конкретным тестам\n";
        cout << "3. По конкретным пользователям\n";
        cout << "4. Вывести в файл\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";

        int opt;
        cin >> opt;

        if (opt == 1) {
            system("cls");
            cout << "\n=== СТАТИСТИКА ПО КАТЕГОРИЯМ ===\n";

            if (categories.empty()) {
                cout << "Нет категорий!\n";
            }
            else {
                for (size_t c = 0; c < categories.size(); c++) { // size_t вместо int
                    cout << "\nКатегория: " << categories[c].name << "\n";
                    cout << "------------------------\n";

                    if (categories[c].tests.empty()) {
                        cout << "  В этой категории нет тестов\n";
                    }
                    else {
                        for (size_t t = 0; t < categories[c].tests.size(); t++) {
                            int count = 0;
                            int totalCorrect = 0;
                            int totalQuestions = 0;

                            for (size_t g = 0; g < guests.size(); g++) { 
                                for (size_t i = 0; i < guests[g].testHistory.size(); i++) { 
                                    if (guests[g].testHistory[i] == categories[c].tests[t].name) {
                                        count++;
                                        totalCorrect += guests[g].testCorrect[i];
                                        totalQuestions += guests[g].testTotal[i];
                                    }
                                }
                            }

                            cout << "  Тест: " << categories[c].tests[t].name << "\n";
                            cout << "    Сдавали: " << count << " раз\n";
                            if (count > 0) {
                                double avgPercent = (totalQuestions > 0) ? (totalCorrect * 100.0 / totalQuestions) : 0;
                                cout << "    Средний процент: " << avgPercent << "%\n";
                            }
                        }
                    }
                }
            }
            system("pause");
        }
        else if (opt == 2) {
            system("cls");
            cout << "\n=== СТАТИСТИКА ПО ТЕСТАМ ===\n";

            if (categories.empty()) {
                cout << "Нет доступных тестов!\n";
                system("pause");
                return;
            }

            cout << "\nДоступные тесты:\n";
            for (size_t c = 0; c < categories.size(); c++) { 
                for (size_t t = 0; t < categories[c].tests.size(); t++) { 
                    cout << "  - " << categories[c].tests[t].name << " (категория: " << categories[c].name << ")\n";
                }
            }

            string testName;
            cout << "\nВведите название теста: ";
            cin.ignore();
            getline(cin, testName);

            bool found = false;
            cout << "\nРезультаты:\n";

            for (size_t g = 0; g < guests.size(); g++) { 
                for (size_t i = 0; i < guests[g].testHistory.size(); i++) { 
                    if (guests[g].testHistory[i] == testName) {
                        found = true;
                        cout << guests[g].fullName << " (" << guests[g].login << "):\n";
                        cout << "  Правильных: " << guests[g].testCorrect[i] << "/" << guests[g].testTotal[i] << "\n";
                        cout << "  Процент: " << guests[g].testPercent[i] << "%\n";
                        cout << "  Оценка: " << guests[g].testGrade[i] << "/10\n";
                    }
                }
            }

            if (!found) {
                cout << "По этому тесту нет результатов или тест не найден!\n";
            }
            system("pause");
        }
        else if (opt == 3) {
            system("cls");
            cout << "\n=== СТАТИСТИКА ПО ПОЛЬЗОВАТЕЛЯМ ===\n";

            if (guests.empty()) {
                cout << "Нет зарегистрированных пользователей!\n";
                system("pause");
                return;
            }

            cout << "\nДоступные пользователи:\n";
            for (size_t g = 0; g < guests.size(); g++) { 
                cout << "  - " << guests[g].login << " (" << guests[g].fullName << ")\n";
            }

            string login;
            cout << "\nВведите логин пользователя: ";
            cin >> login;

            bool found = false;
            for (size_t g = 0; g < guests.size(); g++) { 
                if (guests[g].login == login) {
                    found = true;
                    cout << "\nПользователь: " << guests[g].fullName << "\n";
                    cout << "Адрес: " << guests[g].address << "\n";
                    cout << "Телефон: " << guests[g].phone << "\n";
                    cout << "\nРезультаты тестирования:\n";

                    if (guests[g].testHistory.empty()) {
                        cout << "  Пользователь еще не проходил тесты\n";
                    }
                    else {
                        for (size_t i = 0; i < guests[g].testHistory.size(); i++) {
                            cout << "  Тест: " << guests[g].testHistory[i] << "\n";
                            cout << "    Правильных: " << guests[g].testCorrect[i] << "/" << guests[g].testTotal[i] << "\n";
                            cout << "    Процент: " << guests[g].testPercent[i] << "%\n";
                            cout << "    Оценка: " << guests[g].testGrade[i] << "/10\n";
                        }
                    }
                    break;
                }
            }

            if (!found) {
                cout << "Пользователь не найден!\n";
            }
            system("pause");
        }
        else if (opt == 4) {
            string filename;
            cout << "Введите имя файла для сохранения: ";
            cin >> filename;

            ofstream file(filename);
            if (!file) {
                cout << "Ошибка создания файла!\n";
                system("pause");
                return;
            }

            file << "=== СТАТИСТИКА ТЕСТИРОВАНИЯ ===\n";
            file << "Дата: " << __DATE__ << "\n\n";

            for (size_t c = 0; c < categories.size(); c++) { 
                file << "Категория: " << categories[c].name << "\n";
                for (size_t t = 0; t < categories[c].tests.size(); t++) { 
                    file << "  Тест: " << categories[c].tests[t].name << "\n";

                    bool hasResults = false;
                    for (size_t g = 0; g < guests.size(); g++) { 
                        for (size_t i = 0; i < guests[g].testHistory.size(); i++) {
                            if (guests[g].testHistory[i] == categories[c].tests[t].name) {
                                hasResults = true;
                                file << "    " << guests[g].fullName << " (" << guests[g].login << "):\n";
                                file << "      Правильных: " << guests[g].testCorrect[i] << "/" << guests[g].testTotal[i] << "\n";
                                file << "      Процент: " << guests[g].testPercent[i] << "%\n";
                                file << "      Оценка: " << guests[g].testGrade[i] << "/10\n";
                            }
                        }
                    }

                    if (!hasResults) {
                        file << "    Нет результатов\n";
                    }
                }
                file << "\n";
            }

            file.close();
            cout << "Статистика сохранена в файл " << filename << "\n";
            system("pause");
        }
    }

    void addCategory() {
        string name;
        cout << "\nНазвание категории: ";
        cin.ignore();
        getline(cin, name);
        categories.push_back(Category(name));
        cout << "Категория добавлена!\n";
        system("pause");
    }

    void addTest() {
        if (categories.empty()) {
            cout << "Сначала создайте категорию!\n";
            system("pause");
            return;
        }

        string catName, testName;
        int questionCount;

        cout << "Название категории: ";
        cin.ignore();
        getline(cin, catName);

        for (size_t c = 0; c < categories.size(); c++) {
            if (categories[c].name == catName) {
                cout << "Название теста: ";
                getline(cin, testName);
                cout << "Количество вопросов в тесте: ";
                cin >> questionCount;

                categories[c].addTest(Test(testName, questionCount));
                cout << "Тест добавлен! В тесте будет " << questionCount << " вопросов.\n";
                system("pause");
                return;
            }
        }
        cout << "Категория не найдена!\n";
        system("pause");
    }

    void addQuestion() {
        while (true) {
            system("cls");
            setTextColor(3);
            cout << "=== ДОБАВЛЕНИЕ ВОПРОСА ===\n\n";
            setTextColor(7);

            if (categories.empty()) {
                cout << "Нет категорий!\n";
                system("pause");
                return;
            }

            cout << "Доступные категории и тесты:\n";
            for (size_t c = 0; c < categories.size(); c++) { 
                cout << "Категория: " << categories[c].name << "\n";
                for (size_t t = 0; t < categories[c].tests.size(); t++) { 
                    cout << "  Тест: " << categories[c].tests[t].name
                        << " (вопросов: " << categories[c].tests[t].questions.size()
                        << "/" << categories[c].tests[t].questionCount << ")\n";
                }
            }
            cout << "\n";

            string catName, testName;
            cout << "Введите категорию (0 - для выхода): ";
            getline(cin, catName);

            if (catName == "0") {
                return;
            }

            cout << "Введите тест: ";
            getline(cin, testName);

            bool found = false;
            for (size_t c = 0; c < categories.size(); c++) { 
                if (categories[c].name == catName) {
                    for (size_t t = 0; t < categories[c].tests.size(); t++) { 
                        if (categories[c].tests[t].name == testName) {
                            found = true;

                            if (categories[c].tests[t].isFull()) {
                                cout << "\nВ этом тесте уже достигнуто максимальное количество вопросов!\n";
                                system("pause");
                                return;
                            }

                            while (!categories[c].tests[t].isFull()) {
                                system("cls");
                                cout << "=== ДОБАВЛЕНИЕ ВОПРОСА В ТЕСТ \"" << testName << "\" ===\n";
                                cout << "Осталось добавить вопросов: "
                                    << (categories[c].tests[t].questionCount - categories[c].tests[t].questions.size()) << "\n\n";

                                string qText;
                                int numOptions;
                                int numCorrect;
                                vector<string> options;
                                vector<int> correctOptions;

                                cout << "Текст вопроса (0 - для выхода): ";
                                getline(cin, qText);

                                if (qText == "0") {
                                    return;
                                }

                                cout << "Сколько будет вариантов ответов (2-7): ";
                                cin >> numOptions;
                                cin.ignore();

                                if (numOptions < 2) {
                                    numOptions = 2;
                                }
                                if (numOptions > 7) {
                                    numOptions = 7;
                                }

                                options.resize(numOptions);
                                for (int i = 0; i < numOptions; i++) {
                                    cout << "Вариант " << i + 1 << ": ";
                                    getline(cin, options[i]);
                                }

                                cout << "Сколько правильных ответов (1-" << numOptions << "): ";
                                cin >> numCorrect;
                                cin.ignore();

                                if (numCorrect < 1) {
                                    numCorrect = 1;
                                }
                                if (numCorrect > numOptions) {
                                    numCorrect = numOptions;
                                }

                                for (int i = 0; i < numCorrect; i++) {
                                    int correct;
                                    cout << "Номер правильного ответа " << i + 1 << " (1-" << numOptions << "): ";
                                    cin >> correct;
                                    cin.ignore();

                                    if (correct < 1) {
                                        correct = 1;
                                    }
                                    if (correct > numOptions) {
                                        correct = numOptions;
                                    }

                                    correctOptions.push_back(correct - 1);
                                }

                                categories[c].tests[t].addQuestion(Question(qText, options, correctOptions));
                                cout << "\nВопрос добавлен!\n";

                                if (categories[c].tests[t].isFull()) {
                                    cout << "\nТест полностью заполнен! Все " << categories[c].tests[t].questionCount << " вопросов добавлены.\n";
                                    system("pause");
                                    return;
                                }

                                cout << "\nХотите добавить еще вопрос в этот же тест? (1-да, 0-нет): ";
                                int cont;
                                cin >> cont;
                                cin.ignore();

                                if (cont != 1) {
                                    return;
                                }
                            }
                        }
                    }
                }
            }

            if (!found) {
                cout << "Тест не найден! Нажмите Enter для продолжения...\n";
                cin.get();
            }
        }
    }

    void importData() {
        string filename;
        cout << "Имя файла для импорта: ";
        cin >> filename;

        ifstream file(filename);
        if (!file) {
            cout << "Файл не найден!\n";
            system("pause");
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.find("CATEGORY:") == 0) {
                string catName = line.substr(9);
                categories.push_back(Category(catName));
            }
            else if (line.find("TEST:") == 0) {
                if (!categories.empty()) {
                    string testName = line.substr(5);
                    categories.back().addTest(Test(testName, 10));
                }
            }
        }
        file.close();
        cout << "Импорт завершен!\n";
        system("pause");
    }

    void exportData() const { 
        string filename;
        cout << "Имя файла для экспорта: ";
        cin >> filename;

        ofstream file(filename);
        if (!file) {
            cout << "Ошибка создания файла!\n";
            system("pause");
            return;
        }

        for (size_t c = 0; c < categories.size(); c++) { 
            file << "CATEGORY:" << categories[c].name << "\n";
            for (size_t t = 0; t < categories[c].tests.size(); t++) { 
                file << "TEST:" << categories[c].tests[t].name << "\n";
                file << "QUESTIONCOUNT:" << categories[c].tests[t].questionCount << "\n";
                for (size_t q = 0; q < categories[c].tests[t].questions.size(); q++) { 
                    file << "Q:" << categories[c].tests[t].questions[q].text << "\n";
                    file << "OPTIONCOUNT:" << categories[c].tests[t].questions[q].options.size() << "\n";
                    for (size_t o = 0; o < categories[c].tests[t].questions[q].options.size(); o++) { // size_t вместо int
                        file << "OPT:" << categories[c].tests[t].questions[q].options[o] << "\n";
                    }
                    file << "CORRECTCOUNT:" << categories[c].tests[t].questions[q].correctOptions.size() << "\n";
                    for (size_t co = 0; co < categories[c].tests[t].questions[q].correctOptions.size(); co++) { // size_t вместо int
                        file << "CORRECT:" << categories[c].tests[t].questions[q].correctOptions[co] << "\n";
                    }
                }
            }
        }
        file.close();
        cout << "Экспорт завершен!\n";
        system("pause");
    }

    bool adminChangePassword() {
        string oldPass, newPass, confirmPass;
        int attempts = 3;

        while (attempts > 0) {
            cout << "Введите старый пароль (осталось попыток: " << attempts << "): ";
            cin >> oldPass;

            if (admin.checkPassword(oldPass)) {
                cout << "Новый пароль: ";
                cin >> newPass;
                cout << "Подтвердите новый пароль: ";
                cin >> confirmPass;

                if (newPass == confirmPass) {
                    admin.changePassword(newPass);
                    cout << "Пароль успешно изменен!\n";
                    system("pause");
                    return true;
                }
                else {
                    cout << "Пароли не совпадают! Попробуйте снова.\n";
                    // Не уменьшаем attempts при несовпадении паролей
                }
            }
            else {
                attempts--;
                if (attempts > 0) {
                    cout << "Неверный пароль! Осталось попыток: " << attempts << "\n";
                }
            }
        }

        cout << "Превышено количество попыток! Выход из системы...\n";
        system("pause");
        return false;
    }

    void registerGuest() {
        string login, pass, fio, addr, phone;
        cout << "\n=== РЕГИСТРАЦИЯ ===\n";
        cout << "Логин: ";
        cin >> login;

        // Проверка существования логина
        auto it = find_if(guests.begin(), guests.end(), [&login](const Guest& g) {
            return g.login == login;
            });

        if (it != guests.end()) {
            cout << "Логин уже существует!\n";
            system("pause");
            return;
        }

        cout << "Пароль: ";
        cin >> pass;
        cout << "ФИО: ";
        cin.ignore();
        getline(cin, fio);
        cout << "Адрес: ";
        getline(cin, addr);
        cout << "Телефон: ";
        getline(cin, phone);

        guests.push_back(Guest(login, pass, fio, addr, phone));
        cout << "Регистрация успешна!\n";
        system("pause");
    }

    bool guestLogin(string login, string pass) {
        for (size_t i = 0; i < guests.size(); i++) { 
            if (guests[i].login == login && guests[i].checkPassword(pass)) {
                currentGuestIndex = i;
                return true;
            }
        }
        return false;
    }

    void viewMyResults() const { 
        if (currentGuestIndex == -1) {
            return;
        }

        cout << "\n=== МОИ РЕЗУЛЬТАТЫ ===\n";
        if (guests[currentGuestIndex].testHistory.empty()) {
            cout << "У вас пока нет пройденных тестов.\n";
        }
        else {
            for (size_t i = 0; i < guests[currentGuestIndex].testHistory.size(); i++) { // size_t вместо int
                cout << "\nТест: " << guests[currentGuestIndex].testHistory[i] << "\n";
                cout << "Правильных: " << guests[currentGuestIndex].testCorrect[i] << "/" << guests[currentGuestIndex].testTotal[i] << "\n";
                cout << "Процент: " << guests[currentGuestIndex].testPercent[i] << "%\n";
                cout << "Оценка: " << guests[currentGuestIndex].testGrade[i] << "/10\n";
            }
        }
        system("pause");
    }

    void takeTest() {
        if (currentGuestIndex == -1) {
            return;
        }

        if (categories.empty()) {
            cout << "Нет доступных тестов.\n";
            system("pause");
            return;
        }

        cout << "\n=== ДОСТУПНЫЕ КАТЕГОРИИ ===\n";
        for (size_t i = 0; i < categories.size(); i++) { // size_t вместо int
            cout << i + 1 << ". " << categories[i].name << "\n";
        }
        cout << "Выберите категорию: ";

        size_t catIdx; // size_t вместо int
        cin >> catIdx;
        catIdx--;

        if (catIdx < 0 || catIdx >= categories.size()) {
            cout << "Неверный выбор!\n";
            system("pause");
            return;
        }

        Category& cat = categories[catIdx];

        if (cat.tests.empty()) {
            cout << "В этой категории нет тестов.\n";
            system("pause");
            return;
        }

        cout << "\nТЕСТЫ В КАТЕГОРИИ " << cat.name << ":\n";
        for (size_t i = 0; i < cat.tests.size(); i++) { // size_t вместо int
            cout << i + 1 << ". " << cat.tests[i].name << "\n";
        }
        cout << "Выберите тест: ";

        size_t testIdx; // size_t вместо int
        cin >> testIdx;
        testIdx--;

        if (testIdx < 0 || testIdx >= cat.tests.size()) {
            cout << "Неверный выбор!\n";
            system("pause");
            return;
        }

        Test& test = cat.tests[testIdx];
        string login = guests[currentGuestIndex].login;

        if (test.questions.empty()) {
            cout << "В этом тесте нет вопросов!\n";
            system("pause");
            return;
        }

        if (test.testCompleted[login]) {
            cout << "Вы уже завершили этот тест. Начать заново? (1-да, 0-нет): ";
            int restart;
            cin >> restart;
            if (restart != 1) {
                return;
            }
            test.testCompleted[login] = false;
            test.lastQuestionIndex[login] = 0;
            test.userAnswers[login].clear();
        }

        int startIdx = test.lastQuestionIndex[login];
        size_t totalQuestions = test.questions.size(); // size_t

        if (startIdx >= static_cast<int>(totalQuestions)) { // Приведение типов
            cout << "Тест уже пройден.\n";
            system("pause");
            return;
        }

        cout << "\nТЕСТ: " << test.name << "\n";
        cout << "Всего вопросов: " << totalQuestions << "\n";
        cout << "Для выхода введите -1\n";

        for (size_t i = startIdx; i < totalQuestions; i++) { // size_t вместо int
            Question& q = test.questions[i];

            cout << "\nВопрос " << i + 1 << ": " << q.text << "\n";
            for (size_t j = 0; j < q.options.size(); j++) { // size_t вместо int
                cout << j + 1 << ". " << q.options[j] << "\n";
            }

            vector<int> userAnswersForQuestion;

            for (size_t ansNum = 0; ansNum < q.correctOptions.size(); ansNum++) { // size_t вместо int
                cout << "Ваш ответ " << ansNum + 1 << " (1-" << q.options.size() << ", -1 для выхода): ";

                int ans;
                cin >> ans;

                if (ans == -1) {
                    test.lastQuestionIndex[login] = i;
                    cout << "Тест прерван. Вы можете продолжить позже.\n";
                    system("pause");
                    return;
                }

                if (ans < 1) {
                    ans = 1;
                }
                if (ans > static_cast<int>(q.options.size())) { // Приведение типов
                    ans = q.options.size();
                }

                ans--;
                userAnswersForQuestion.push_back(ans);
            }

            test.userAnswers[login].insert(test.userAnswers[login].end(),
                userAnswersForQuestion.begin(),
                userAnswersForQuestion.end());
            test.lastQuestionIndex[login] = i + 1;
        }

        test.testCompleted[login] = true;
        test.lastQuestionIndex[login] = 0;

        int correct = 0;
        size_t answerIndex = 0; // size_t вместо int

        for (size_t i = 0; i < test.questions.size(); i++) { // size_t вместо int
            Question& q = test.questions[i];
            bool questionCorrect = true;

            for (size_t j = 0; j < q.correctOptions.size(); j++) { // size_t вместо int
                if (answerIndex < test.userAnswers[login].size()) {
                    if (test.userAnswers[login][answerIndex] != q.correctOptions[j]) {
                        questionCorrect = false;
                    }
                }
                else {
                    questionCorrect = false;
                }
                answerIndex++;
            }

            if (questionCorrect) {
                correct++;
            }
        }

        int total = test.questions.size();
        double percent = (total > 0) ? (correct * 100.0 / total) : 0;
        int grade = (total > 0) ? (correct * 10 / total) : 0;

        guests[currentGuestIndex].addResult(test.name, correct, total, percent, grade);

        cout << "\n=== РЕЗУЛЬТАТ ===\n";
        cout << "Правильных ответов: " << correct << "/" << total << "\n";
        cout << "Процент: " << percent << "%\n";
        cout << "Оценка: " << grade << "/10\n";
        system("pause");
    }

    void guestLogout() {
        currentGuestIndex = -1;
    }
};

// Главная функция
int main() {
    // Установка локали
    setlocale(LC_ALL, "ru");


    TestManager manager;

    while (true) {
        system("cls");
        if (!manager.checkAdminExists()) {
            manager.createFirstAdmin();
        }

        setTextColor(3);
        cout << "=== СИСТЕМА ТЕСТИРОВАНИЯ ===\n";
        setTextColor(7);
        cout << "1. Войти как Админ\n";
        cout << "2. Войти как Гость\n";
        cout << "3. Зарегистрироваться как Гость\n";
        cout << "0. Выход\n";
        cout << "Выберите режим: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            string login, pass;
            cout << "Логин: ";
            cin >> login;
            cout << "Пароль: ";
            cin >> pass;

            if (manager.adminLogin(login, pass)) {
                cout << "\nЗдравствуйте, " << manager.getAdminName() << "!\n";
                system("pause");

                bool adminLoggedIn = true;
                while (adminLoggedIn) {
                    system("cls");
                    cout << "\n--- МЕНЮ АДМИНА ---\n";
                    cout << "1. Управление пользователями\n";
                    cout << "2. Просмотр статистики\n";
                    cout << "3. Управление тестированием\n";
                    cout << "4. Сменить пароль\n";
                    cout << "0. Выйти\n";
                    cout << "Выбор: ";

                    int admChoice;
                    cin >> admChoice;

                    if (admChoice == 1) {
                        while (true) {
                            system("cls");
                            cout << "\n--- УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ---\n";
                            cout << "1. Добавить гостя\n";
                            cout << "2. Удалить гостя\n";
                            cout << "3. Изменить гостя\n";
                            cout << "4. Список гостей\n";
                            cout << "0. Назад\n";
                            cout << "Выбор: ";

                            int sub;
                            cin >> sub;

                            if (sub == 1) {
                                manager.addGuest();
                            }
                            else if (sub == 2) {
                                manager.deleteGuest();
                            }
                            else if (sub == 3) {
                                manager.modifyGuest();
                            }
                            else if (sub == 4) {
                                manager.listGuests();
                            }
                            else if (sub == 0) {
                                break;
                            }
                        }
                    }
                    else if (admChoice == 2) {
                        manager.viewStatistics();
                    }
                    else if (admChoice == 3) {
                        while (true) {
                            system("cls");
                            cout << "\n--- УПРАВЛЕНИЕ ТЕСТИРОВАНИЕМ ---\n";
                            cout << "1. Добавить категорию\n";
                            cout << "2. Добавить тест\n";
                            cout << "3. Добавить вопрос\n";
                            cout << "4. Импорт из файла\n";
                            cout << "5. Экспорт в файл\n";
                            cout << "0. Назад\n";
                            cout << "Выбор: ";

                            int sub;
                            cin >> sub;

                            if (sub == 1) {
                                manager.addCategory();
                            }
                            else if (sub == 2) {
                                manager.addTest();
                            }
                            else if (sub == 3) {
                                manager.addQuestion();
                            }
                            else if (sub == 4) {
                                manager.importData();
                            }
                            else if (sub == 5) {
                                manager.exportData();
                            }
                            else if (sub == 0) {
                                break;
                            }
                        }
                    }
                    else if (admChoice == 4) {
                        if (!manager.adminChangePassword()) {
                            cout << "Принудительный выход из системы из-за превышения попыток...\n";
                            system("pause");
                            adminLoggedIn = false;
                        }
                    }
                    else if (admChoice == 0) {
                        adminLoggedIn = false;
                    }
                }
            }
            else {
                cout << "Неверный логин или пароль!\n";
                system("pause");
            }
        }
        else if (choice == 2) {
            string login, pass;
            cout << "Логин: ";
            cin >> login;
            cout << "Пароль: ";
            cin >> pass;

            if (manager.guestLogin(login, pass)) {
                cout << "\nДобро пожаловать, " << login << "!\n";
                system("pause");

                while (true) {
                    system("cls");
                    cout << "\n--- МЕНЮ ГОСТЯ ---\n";
                    cout << "1. Мои результаты\n";
                    cout << "2. Сдать тест\n";
                    cout << "0. Выйти\n";
                    cout << "Выбор: ";

                    int guestChoice;
                    cin >> guestChoice;

                    if (guestChoice == 1) {
                        manager.viewMyResults();
                    }
                    else if (guestChoice == 2) {
                        manager.takeTest();
                    }
                    else if (guestChoice == 0) {
                        manager.guestLogout();
                        break;
                    }
                }
            }
            else {
                cout << "Неверный логин или пароль!\n";
                system("pause");
            }
        }
        else if (choice == 3) {
            manager.registerGuest();
        }
        else if (choice == 0) {
            cout << "Программа завершена.\n";
            break;
        }
    }

    return 0;
}