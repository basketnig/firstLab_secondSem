#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <Windows.h>
#include <iomanip>
#include <clocale>
#include <sstream>


using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForAnyKey() {
    cout << "\nНажмите любую клавишу чтобы продолжить...";
    system("pause");
}

const int MAX_STUDENTS = 100;
const int MAX_EVENTS = 100;



struct Profile
{
    string fullName;
    string sex;
    int group;
    int id;
    int grades[8];
 //   char depart[9];
    string depart;
};

struct Event {
    string name;
    string date;
    string time;
    string location;
    string responsible;
    int participants;

private:
    void Admin() {
        cout << "Данные админа";
    }
};

int countEvents() {
    ifstream database("events.txt");
    if (database.is_open()) {
        int temp = 0;
        string data;
        while (!database.eof()) {
            getline(database, data);
            temp++;
        }
        database.close();
        int n = temp / 6;
        return n;
    }
    else return 0;
}

int countStudents()
{
    ifstream database("students.txt");
    if (database.is_open())
    {
        int temp = 0;
        string data;
        while (!database.eof())
        {
            getline(database, data);
            temp++;
        }
        database.close();
        int n;
        n = temp / 6;
        return n;
    }
    else return 0;
}

int readAllStudents(Profile* student, int maxSize)
{
    ifstream database("students.txt");
    if (!database.is_open())
    {
        cout << "Ошибка открытия файла!" << "\n";
        return 0;
    }

    int size = countStudents();
    if (size == 0)
    {
        cout << "Файл пустой." << "\n";
        database.close();
        return 0;
    }

    if (size > maxSize)
    {
        cout << "Ошибка: файл содержит больше " << maxSize << " студентов." << "\n";
        cout << "Только первые " << maxSize << " будут обработаны." << "\n";
        size = maxSize;
    }

    for (int i = 0; i < size; i++)
    {
        getline(database, student[i].fullName);

        database >> student[i].group;

        database >> student[i].id;

        database >> student[i].sex;
        database >> student[i].depart;
        for (int j = 0; j < 8; j++)
            database >> student[i].grades[j];
        string skip;
        getline(database, skip);
    }

    database.close();
    return size;
}


/*int countStudents()
{
    ifstream database("students.txt");
    if (database.is_open())
    {
        int temp = 0;
        string data;
        while (!database.eof())
        {
            getline(database, data);
            temp++;
        }
        database.close();
        int n;
        n = temp / 6;
        return n;
    }
    else return 0;
}*/

void creatingRecord() {
    Profile student;
    Profile students[MAX_STUDENTS];

    int size = readAllStudents(students, MAX_STUDENTS);

    if (size == 0)
    {

        return;
    }

    cout << "Введите ФИО студента: ";
    cin.ignore();
    getline(cin, student.fullName);

    cout << "Введите номер группы студента: ";
    cin >> student.group;
    int lastID;

    for (int i = 0; i < size; i++)
    {
        if (students[i].group == student.group)
        {
            lastID = students[i].id;
        }
    }

//    cout << "Введите номер студента в списке: ";
//    cin >> student.id;
    student.id = ++lastID;

    cout << "Введите пол студента (М - мужской, Ж - женский): ";
    cin >> student.sex;

    cout << "Введите форму обучения студента: ";
    cin >> student.depart;

    cout << "Введите 8 оценок студента через пробел: ";
    for (int i = 0; i < 8; i++) {
        cin >> student.grades[i];
    }

    int temp = 0;
    for (int i = 0; i < 8; i++) {
        if (student.grades[i] != 3 && student.grades[i] != 4 && student.grades[i] != 5)
            temp++;
    }

    if (temp == 0) {
        ofstream database;
        database.open("students.txt", ios::app);

        if (!database.is_open()) {
            cout << '\n' << "Не удалось открыть файл!";
        }
        else {
            database << student.fullName << '\n';
            database << student.group << '\n' << student.id << '\n' << student.sex << '\n';
            database << student.depart << '\n';
            for (int i = 0; i < 8; i++) {
                database << student.grades[i] << " ";
            }
            database << '\n';
            database.close();
            cout << '\n' << "Информация о студенте сохранена.";
        }
    }
    else {
        cout << '\n' << "Студент должен был быть отчислен.";
    }
}


int readAllEvents(Event* event, int maxSize) {
    ifstream database("events.txt");
    if (!database.is_open()) {
        cout << "Ошибка открытия файла!" << endl;
        return 0;
    }

    int size = countEvents();
    if (size == 0) {
        cout << "База данных пуста." << endl;
        database.close();
        return 0;
    }

    if (size > maxSize) {
        cout << "Внимание: Файл содержит более " << maxSize << " мероприятий." << endl;
        cout << "Будет обработано только первые " << maxSize << "." << endl;
        size = maxSize;
    }

    for (int i = 0; i < size; i++) {
        getline(database, event[i].name);
        getline(database, event[i].date);
        getline(database, event[i].time);
        getline(database, event[i].location);
        getline(database, event[i].responsible);
        database >> event[i].participants;

        string skip;
        getline(database, skip);
    }

    database.close();
    return size;
}

/*int readAllStudents(Profile* student, int maxSize)
{
    ifstream database("students.txt");
    if (!database.is_open())
    {
        cout << "Ошибка открытия файла!" << "\n";
        return 0;
    }

    int size = countStudents();
    if (size == 0)
    {
        cout << "Файл пустой." << "\n";
        database.close();
        return 0;
    }

    if (size > maxSize)
    {
        cout << "Ошибка: файл содержит больше " << maxSize << " студентов." << "\n";
        cout << "Только первые " << maxSize << " будут обработаны." << "\n";
        size = maxSize;
    }

    for (int i = 0; i < size; i++)
    {
        getline(database, student[i].fullName);

        database >> student[i].group;

        database >> student[i].id;

        database >> student[i].sex;
        database >> student[i].depart;
        for (int j = 0; j < 8; j++)
            database >> student[i].grades[j];
        string skip;
        getline(database, skip);
    }

    database.close();
    return size;
}
*/

string getCurrentMonth() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);

    stringstream ss;
    ss << setw(2) << setfill('0') << (ltm.tm_mon + 1);
    return ss.str();
}

bool isCurrentMonth(const string& date) {
    string currentMonth = getCurrentMonth();

    if (date.length() >= 5) {
        string eventMonth = date.substr(3, 2);
        return (eventMonth == currentMonth);
    }
    return false;
}

bool isEarlierDate(const string& date1, const string& time1,
    const string& date2, const string& time2) {
    string day1 = date1.substr(0, 2);
    string month1 = date1.substr(3, 2);
    string year1 = date1.substr(6, 4);

    string day2 = date2.substr(0, 2);
    string month2 = date2.substr(3, 2);
    string year2 = date2.substr(6, 4);


    if (year1 != year2) return year1 < year2;
    if (month1 != month2) return month1 < month2;
    if (day1 != day2) return day1 < day2;
    return time1 < time2;
}

bool isEventPassed(const string& date, const string& time) {
    std::time_t now = std::time(0);
    tm ltm;
    localtime_s(&ltm, &now);

    string currentDay = to_string(ltm.tm_mday);
    string currentMonth = to_string(ltm.tm_mon + 1);
    string currentYear = to_string(ltm.tm_year + 1900);

    if (currentDay.length() == 1) currentDay = "0" + currentDay;
    if (currentMonth.length() == 1) currentMonth = "0" + currentMonth;

    string currentDate = currentDay + "." + currentMonth + "." + currentYear;

    string currentHour = to_string(ltm.tm_hour);
    string currentMin = to_string(ltm.tm_min);
    if (currentHour.length() == 1) currentHour = "0" + currentHour;
    if (currentMin.length() == 1) currentMin = "0" + currentMin;
    string currentTime = currentHour + ":" + currentMin;

    if (isEarlierDate(currentDate, currentTime, date, time)) {
        return false;
    }
    return true;
}

void showCurrentMonthEvents() {
    Event events[MAX_EVENTS];
    int size = readAllEvents(events, MAX_EVENTS);

    if (size == 0) return;

    cout << "\nМероприятия текущего месяца\n";
    cout << "\n";

    int count = 0;
    for (int i = 0; i < size; i++) {
        if (isCurrentMonth(events[i].date) && !isEventPassed(events[i].date, events[i].time)) {
            cout << "Название: " << events[i].name << "\n";
            cout << "Дата: " << events[i].date << " Время: " << events[i].time << "\n";
            cout << "Место: " << events[i].location << "\n";
            cout << "Ответственный: " << events[i].responsible << "\n";
            cout << "Участников: " << events[i].participants << "\n";
            cout << "\n";
            count++;
        }
    }

    if (count == 0) {
        cout << "Мероприятий в текущем месяце нет." << "\n";
    }
    else {
        cout << "Всего мероприятий в текущем месяце: " << count << "\n";
    }
}

void showEventsWithMoreThanN() {
    Event events[MAX_EVENTS];
    int size = readAllEvents(events, MAX_EVENTS);

    if (size == 0) return;

    int n;
    cout << "Введите минимальное количество участников N: ";
    cin >> n;

    cout << "\nМероприятия с количеством участников > " << n << "\n";
    cout << string(60, '-') << endl;

    int count = 0;
    for (int i = 0; i < size; i++) {
        if (events[i].participants > n) {
            cout << "Название: " << events[i].name << "\n";
            cout << "Дата: " << events[i].date << " Время: " << events[i].time << "\n";
            cout << "Место: " << events[i].location << "\n";
            cout << "Ответственный: " << events[i].responsible << "\n";
            cout << "Участников: " << events[i].participants << "\n";
            cout << "\n";
            count++;
        }
    }

    if (count == 0) {
        cout << "Мероприятий с количеством участников > " << n << " не найдено." << "\n";
    }
    else {
        cout << "Всего таких мероприятий: " << count << "\n";
    }
}

void showNearestEvent() {
    Event events[MAX_EVENTS];
    int size = readAllEvents(events, MAX_EVENTS);

    if (size == 0) return;

    int nearestIndex = -1;

    for (int i = 0; i < size; i++) {
        if (isEventPassed(events[i].date, events[i].time)) {
            continue;
        }

        if (nearestIndex == -1) {
            nearestIndex = i;
        }
        else {
            if (isEarlierDate(events[i].date, events[i].time,
                events[nearestIndex].date, events[nearestIndex].time)) {
                nearestIndex = i;
            }
        }
    }

    cout << "\nБлижайшее мероприятие\n";

    if (nearestIndex != -1) {
        cout << "Название: " << events[nearestIndex].name << "\n";
        cout << "Дата: " << events[nearestIndex].date << " Время: " << events[nearestIndex].time << "\n";
        cout << "Место: " << events[nearestIndex].location << "\n";
        cout << "Ответственный: " << events[nearestIndex].responsible << "\n";
        cout << "Участников: " << events[nearestIndex].participants << "\n";
    }
    else {
        cout << "Ближайших мероприятий не найдено (все мероприятия уже прошли)." << "\n";
    }
}


void changeInformation() {
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {
        return;
    }
    int listOfID[30];

    int studentGroup, studentID;
    cout << "Введите номер группы студента, данные которого хотите изменить:" << "\n";
    cin >> studentGroup;
    cout << "Введите номер студента, данные которого хотите изменить, в группе:" << "\n";
    cin >> studentID;

    for (int j = 0; j < size; j++) {
        if (student[j].group == studentGroup) {
            listOfID[j] = 1;
        }
    }

    int selectChanges;
    bool studentFound = false;

    for (int i = 0; i < size; i++) {
        if (student[i].group == studentGroup && student[i].id == studentID) {
            studentFound = true;
            cout << "Что вы хотите изменить:" << "\n";
            cout << "1. ФИО" << "\n";
            cout << "2. Номер группы" << "\n";
            cout << "3. ID" << "\n";
            cout << "4. Пол" << "\n";
            cout << "5. Форма обучения" << "\n";
            cout << "6. Оценки" << "\n";
            cin >> selectChanges;
            int t = 0;
            int y = 0;

            switch (selectChanges) {
            case 1: {
                cout << "Введите новое ФИО:" << "\n";
                cin.ignore();
                getline(cin, student[i].fullName);
                break;
            }
            case 2: {
                cout << "Введите новый номер группы:" << "\n";
                cin >> student[i].group;
                break;
            }
            case 3: {
                int newStudentID;
                cout << "Введите новый ID:" << "\n";
                cin >> newStudentID;
                if (listOfID[newStudentID] == 1) {
                    cout << "Этот ID уже занят\n";
                }
                else {
                    student[i].id = newStudentID;
                }
      //          cin >> student[i].id;
                break;
            }
            case 4: {
                cout << "Введите новый пол:" << "\n";
                cin >> student[i].sex;
                break;
            }
            case 5: {
                cout << "Введите новую форму обучения:" << "\n";
                cin >> student[i].depart;
                break;
            }
            case 6: {
                cout << "Введите новые оценки:" << "\n";
                for (int j = 0; j < 8; j++) {
                    cin >> student[i].grades[j];
                    if (student[i].grades[j] != 3 && student[i].grades[j] != 4 && student[i].grades[j] != 5 && student[i].grades[j] != 2) {
                        t++;
                    }
                    else {
                        if (student[i].grades[j] == 2) {
                            y++;
                        }
                    }
                }
                if (t != 0) {
                    cout << "Введена несуществующая оценка";
                }
                else {
                    if (y != 0) {
                        int nn;
                        cout << "У студента замечена оченка 2, отчисляем его?(0 - да, 1 - нет)";
                        cin >> nn;
                        if (nn == 0) {
                            student[i].group = 0;
                            student[i].id = 0;
                            student[i].fullName = "";
                            student[i].sex = "";
                            student[i].depart = "";


                        }
                    }
                }
                break;
            }
            default:
                cout << "Неверный выбор!" << "\n";
                return;
            }

            ofstream database("students.txt", ios::trunc);

            if (!database.is_open()) {
                cout << "Ошибка при открытии файла для записи!" << "\n";
                return;
            }

            for (int j = 0; j < size; j++) {
                database << student[j].fullName << '\n';
                database << student[j].group << '\n';
                database << student[j].id << '\n';
                database << student[j].sex << '\n';
                database << student[j].depart << '\n';

                for (int k = 0; k < 8; k++) {
                    database << student[j].grades[k];
                    if (k < 7) database << " ";
                }
                database << '\n';
            }

            database.close();
            cout << "Информация о студенте успешно изменена!" << "\n";
            break;
        }
    }

    if (!studentFound) {
        cout << "Студент с указанными параметрами не найден!" << "\n";
    }
}


void showGroup()
{
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {

        return;
    }

    int n;
    cout << "Введите номер группы:" << "\n";
    cin >> n;

    int temp = 0;
    for (int i = 0; i < size; i++)
    {
        if (student[i].group == n)
        {
            cout << "ФИО: " << student[i].fullName << '\n';
            cout << "ID: " << student[i].id << '\n';
            cout << "Пол: " << student[i].sex << '\n';
            cout << "Форма обучения: " << student[i].depart << '\n';
            cout << "Оценки: ";
            for (int j = 0; j < 8; j++)
                cout << student[i].grades[j] << " ";
            cout << "\n\n";
            temp++;
        }
    }

    if (temp == 0) {
        cout << "Студентов из этой группы нет" << "\n";
    }
    else {
        cout << "В этой группе " << temp << " студентов" << '\n';
    }
        

}

void showById()
{
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {
        return;
    }

    int k;
    cout << "Введите номер студента в списке:" << endl;
    cin >> k;

    int temp = 0;
    for (int i = 0; i < size; i++)
    {
        if (student[i].id == k)
        {
            cout << "ФИО: " << student[i].fullName << '\n';
            cout << "Группа: " << student[i].group << '\n';
            cout << "Пол: " << student[i].sex << '\n';
            cout << "Форма обучения: " << student[i].depart << '\n';
            cout << "Оценки: ";
            for (int j = 0; j < 8; j++)
                cout << student[i].grades[j] << " ";
            cout << "\n\n";
            temp++;
        }
    }

    if (temp == 0) {
        cout << "Студентов с таким номером нет" << '\n';
    }
    else {
        cout << "С таким номером " << temp << " студентов" << '\n';
    }
}

void showSex() {
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {
        return;
    }


    int menCount = 0;
    int womenCount = 0;
    for (int i = 0; i < size; i++)
    {
        if (student[i].sex == "М")
        {
            menCount++;
        }
        else {
            if (student[i].sex == "Ж") {
                womenCount++;
            }
        }
        }
    cout << "Студенотов мужского пола: " << menCount << "\n";
    cout << "Студентов женского пола: " << womenCount << "\n";
    }

   

void showData()
{
    ifstream database("students.txt");
    if (!database.is_open()) 
        cout << "Ошибка открытия файла";
    else
    {
        int temp;
        temp = countStudents();
        if (temp == 0)
            cout << "Этот файл пустой";
        else
        {
            string data;
            while (!database.eof())
            {
                getline(database, data);
                cout << data << '\n';
            }
        }
        database.close();
    }
}

void showGrade() {
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {
        return;
    }

    int studentsNoScholarship = 0;
    cout << "Студенты, которые не получают стипендию:\n\n";
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 8; j++)
            if (student[i].grades[j] == 3) {
                cout << "ФИО: " << student[i].fullName << '\n';
                cout << "ID: " << student[i].id << '\n';
                cout << "Группа: " << student[i].group << '\n';
                cout << "Пол: " << student[i].sex << '\n';
                cout << "Форма обучения: " << student[i].depart << '\n';
                cout << "Оценки: ";
                for (int j = 0; j < 8; j++)
                    cout << student[i].grades[j] << " ";
                cout << "\n\n";
                studentsNoScholarship++;
                break;
            }

    }
    cout << "Студентов не получающих стипендию: " << studentsNoScholarship << "\n\n";

    int studentsOkeyGood = 0;
    int countFive = 0;
    bool flagThree = 0;
    cout << "Студенты, которые учаться на 4 и 5:\n\n";
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 8; j++)
            if (student[i].grades[j] == 3) {
                flagThree = 1;
            }
            else {
                if (student[i].grades[j] == 5) {
                    countFive++;
                }
            }
        if (!flagThree && countFive != 8) {
            cout << "ФИО: " << student[i].fullName << '\n';
            cout << "ID: " << student[i].id << '\n';
            cout << "Группа: " << student[i].group << '\n';
            cout << "Пол: " << student[i].sex << '\n';
            cout << "Форма обучения: " << student[i].depart << '\n';
            cout << "Оценки: ";
            for (int j = 0; j < 8; j++)
                cout << student[i].grades[j] << " ";
            cout << "\n\n";
            studentsOkeyGood++;
        };
        flagThree = 0;
        countFive = 0;

    }
    cout << "Студентов, которые учаться на хорошо и отлично: " << studentsOkeyGood << "\n\n";

    int studentsGood = 0;
    bool flagThreeNew = 0;
    bool flagFour = 0;
    cout << "Студенты, которые учаться на 5:\n\n";
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 8; j++)
            if (student[i].grades[j] == 3) {
                flagThreeNew = 1;
            }
            else {
                if (student[i].grades[j] == 4) {
                    flagFour = 1;
                }
            }
        if (!flagThreeNew && !flagFour) {
            cout << "ФИО: " << student[i].fullName << '\n';
            cout << "ID: " << student[i].id << '\n';
            cout << "Группа: " << student[i].group << '\n';
            cout << "Пол: " << student[i].sex << '\n';
            cout << "Форма обучения: " << student[i].depart << '\n';
            cout << "Оценки: ";
            for (int j = 0; j < 8; j++)
                cout << student[i].grades[j] << " ";
            cout << "\n\n";
            studentsGood++;
        }
        flagFour = 0;
        flagThreeNew = 0;

    }
    cout << "Студентов, которые учаться на отлично: " << studentsGood << "\n\n";
}

void showTopStudents()
{
    Profile student[MAX_STUDENTS];

    int size = readAllStudents(student, MAX_STUDENTS);

    if (size == 0)
    {
        return;
    }


    int countStudents = 0;
    int maxAverageScore = 0;
    int sumScores = 0;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 8; j++) {
            sumScores += student[i].grades[j];
            }
        if (maxAverageScore < (sumScores / 8)) {
            maxAverageScore = sumScores / 8;
        }
        sumScores = 0;
    }

    for (int g = 0; g < size; g++) {
        for (int k = 0; k < 8; k++) {
            sumScores += student[g].grades[k];
        }
        if ((sumScores / 8) == maxAverageScore) {
            cout << "ФИО: " << student[g].fullName << '\n';
            cout << "ID: " << student[g].id << '\n';
            cout << "Группа: " << student[g].group << '\n';
            cout << "Пол: " << student[g].sex << '\n';
            cout << "Форма обучения: " << student[g].depart << '\n';
            cout << "Средний балл: " << maxAverageScore << "\n";
            cout << "Оценки: ";
            for (int d = 0; d < 8; d++)
                cout << student[g].grades[d] << " ";
            cout << "\n\n";
            countStudents++;
        }
        sumScores = 0;
    }

        cout << "С наивысшим средним баллом " << countStudents << " студентов" << '\n';
}


int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    while (true) {
        clearScreen();

        cout << "\n=== МЕНЮ РАБОТЫ С СТРОКОЙ ===" << endl;
        cout << "1. Создание новой записи о студенте." << endl;
        cout << "2. Внесение изменений в уже имеющуюся запись." << endl;
        cout << "3. Вывод всех данных о студентах." << endl;
        cout << "4. Вывод информации обо всех студентах группы N." << endl;
        cout << "5. Вывод топа самых успешных студентов с наивысшим по рейтингу средним баллом за прошедшую сессию." << endl;
        cout << "6. Вывод количества студентов мужского и женского пола." << endl;
        cout << "7. Вывод данных о студентах, которые не получают стипендию; учатся только на «хорошо» и «отлично»; учатся только на «отлично»;" << endl;
        cout << "8. Вывод данных о студентах, имеющих номер в списке – k." << endl;
        cout << "9. ИДЗ." << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите: ";
        cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            creatingRecord();
            waitForAnyKey();
            break;
        }
        case 2: {
            changeInformation();
            waitForAnyKey();
            break;
        }
        case 3: {
            showData();
            waitForAnyKey();
            break;
        }
        case 4: {
            showGroup();
            waitForAnyKey();
            break;
        }
        case 5: {
            showTopStudents();
            waitForAnyKey();
            break;
        }
        case 6: {
            showSex();
            waitForAnyKey();
            break;
        }
        case 7: {
            showGrade();
            waitForAnyKey();
            break;
        }
        case 8: {
            showById();
            waitForAnyKey();
            break;
        }
        case 9: {
            int choiceIvent;
            cout << "1. Показать ближайшее событие." << endl;
            cout << "2. Показать события текущего месяца." << endl;
            cout << "3. Показать события с количеством участников больше чем n." << endl;
            cout << "Выберите: ";
            cin >> choiceIvent;
            switch (choiceIvent) {
            case 1: {
                showNearestEvent();
                waitForAnyKey();
                break;
            }
            case 2: {
                showCurrentMonthEvents();
                waitForAnyKey();
                break;
            }
            case 3: {
                showEventsWithMoreThanN();
                waitForAnyKey();
                break;
            }
            default:
                cout << "Неверный выбор!" << endl;
                waitForAnyKey();
            }
            break;
        }

        default:
            cout << "Неверный выбор!" << endl;
            waitForAnyKey();
        }
    }

    return 0;
}