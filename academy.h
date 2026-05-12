#pragma once

#include <iostream>
using namespace std;

enum Menu
{
    CREATE_LIST = 1,
    ADD_STUDENT,
    DELETE_STUDENT,
    SHOW_ALL_STUDENTS,
    SORT_BY_NAME,
    SORT_BY_AVERAGE,
    FIND_STUDENT,
    SHOW_BEST_STUDENT,
    SHOW_COUNT,
    DELETE_ALL,
    EXIT
};

int myStrLen(const char* str)
{
    int len = 0;

    while (str[len] != '\0')
    {
        len++;
    }

    return len;
}

void myStrCopy(char* dest, const char* src)
{
    int i = 0;

    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

int myStrCompare(const char* a, const char* b)
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] > b[i])
            return 1;

        if (a[i] < b[i])
            return -1;

        i++;
    }

    if (a[i] == '\0' && b[i] == '\0')
        return 0;

    if (a[i] == '\0')
        return -1;

    return 1;
}

void swapStudents(Student& a, Student& b)
{
    Student temp = a;
    a = b;
    b = temp;
}

void showMenu()
{
    cout << "\n=========== MENU ===========\n";
    cout << CREATE_LIST << " - Create students list\n";
    cout << ADD_STUDENT << " - Add student\n";
    cout << DELETE_STUDENT << " - Delete student\n";
    cout << SHOW_ALL_STUDENTS << " - Show all students\n";
    cout << SORT_BY_NAME << " - Sort by name\n";
    cout << SORT_BY_AVERAGE << " - Sort by average\n";
    cout << FIND_STUDENT << " - Find student by ID\n";
    cout << SHOW_BEST_STUDENT << " - Show best student\n";
    cout << SHOW_COUNT << " - Show students count\n";
    cout << DELETE_ALL << " - Delete all students\n";
    cout << EXIT << " - Exit\n";
    cout << "============================\n";
}

Student createStudent()
{
    cin.ignore();

    Student st{};

    static uint id = 100;

    st.id = id++;

    char n[20];

    cout << "Enter name: ";
    cin.getline(n, 20);

    st.name = new char[myStrLen(n) + 1];

    myStrCopy(st.name, n);

    cout << "Enter average: ";
    cin >> st.average;

    cout << "Enter birthday date (year month day): ";
    cin >> st.birthdayDate.year;
    cin >> st.birthdayDate.month;
    cin >> st.birthdayDate.day;

    return st;
}

void showStudent(const Student& st)
{
    cout << "\n====================\n";
    cout << "ID: " << st.id << endl;
    cout << "Name: " << st.name << endl;
    cout << "Average: " << st.average << endl;
    cout << "Birthday: "
        << st.birthdayDate.day << "."
        << st.birthdayDate.month << "."
        << st.birthdayDate.year << endl;
    cout << "====================\n";
}

void showAllStudents(Student* students, uint size)
{
    if (size == 0)
    {
        cout << "Students list is empty!\n";
        return;
    }

    for (uint i = 0; i < size; i++)
    {
        showStudent(students[i]);
    }
}

void clear(Student*& students, uint& size)
{
    for (uint i = 0; i < size; i++)
    {
        delete[] students[i].name;
    }

    delete[] students;

    students = nullptr;
    size = 0;
}

void createStudentsList(Student*& students, uint& size)
{
    if (students != nullptr)
    {
        clear(students, size);
    }

    cout << "Enter students count: ";
    cin >> size;

    if (size == 0)
    {
        students = nullptr;
        return;
    }

    students = new Student[size];

    for (uint i = 0; i < size; i++)
    {
        students[i] = createStudent();
    }
}

void addStudent(Student*& students, uint& size)
{
    Student* newStudents = new Student[size + 1];

    for (uint i = 0; i < size; i++)
    {
        newStudents[i] = students[i];
    }

    newStudents[size] = createStudent();

    delete[] students;

    students = newStudents;

    size++;
}

void deleteStudentById(Student*& students, uint& size, uint id)
{
    if (size == 0)
    {
        cout << "Students list is empty!\n";
        return;
    }

    bool found = false;

    for (uint i = 0; i < size; i++)
    {
        if (students[i].id == id)
        {
            delete[] students[i].name;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Student not found!\n";
        return;
    }

    Student* newStudents = new Student[size - 1];

    uint k = 0;

    for (uint i = 0; i < size; i++)
    {
        if (students[i].id != id)
        {
            newStudents[k] = students[i];
            k++;
        }
    }

    delete[] students;

    students = newStudents;

    size--;

    if (size == 0)
    {
        students = nullptr;
    }

    cout << "Student deleted!\n";
}

void sortByName(Student* students, uint size)
{
    if (size < 2)
        return;

    for (uint i = 0; i < size - 1; i++)
    {
        for (uint j = 0; j < size - 1 - i; j++)
        {
            if (myStrCompare(students[j].name, students[j + 1].name) > 0)
            {
                swapStudents(students[j], students[j + 1]);
            }
        }
    }
}

void sortByAverage(Student* students, uint size)
{
    if (size < 2)
        return;

    for (uint i = 0; i < size - 1; i++)
    {
        for (uint j = 0; j < size - 1 - i; j++)
        {
            if (students[j].average > students[j + 1].average)
            {
                swapStudents(students[j], students[j + 1]);
            }
        }
    }
}

void findStudentById(Student* students, uint size, uint id)
{
    if (size == 0)
    {
        cout << "Students list is empty!\n";
        return;
    }

    for (uint i = 0; i < size; i++)
    {
        if (students[i].id == id)
        {
            showStudent(students[i]);
            return;
        }
    }

    cout << "Student not found!\n";
}

void showBestStudent(Student* students, uint size)
{
    if (size == 0)
    {
        cout << "Students list is empty!\n";
        return;
    }

    uint best = 0;

    for (uint i = 1; i < size; i++)
    {
        if (students[i].average > students[best].average)
        {
            best = i;
        }
    }

    cout << "\nBest student:\n";
    showStudent(students[best]);
}

void showStudentsCount(uint size)
{
    cout << "Students count: " << size << endl;
}

void runAcademy()
{
    uint size = 0;
    Student* students = nullptr;
    uint choice;

    do
    {
        showMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case CREATE_LIST:
            createStudentsList(students, size);
            break;

        case ADD_STUDENT:
            addStudent(students, size);
            break;

        case DELETE_STUDENT:
        {
            uint id;

            cout << "Enter ID: ";
            cin >> id;

            deleteStudentById(students, size, id);
            break;
        }

        case SHOW_ALL_STUDENTS:
            showAllStudents(students, size);
            break;

        case SORT_BY_NAME:
            sortByName(students, size);
            cout << "Sorted by name!\n";
            break;

        case SORT_BY_AVERAGE:
            sortByAverage(students, size);
            cout << "Sorted by average!\n";
            break;

        case FIND_STUDENT:
        {
            uint id;

            cout << "Enter ID: ";
            cin >> id;

            findStudentById(students, size, id);
            break;
        }

        case SHOW_BEST_STUDENT:
            showBestStudent(students, size);
            break;

        case SHOW_COUNT:
            showStudentsCount(size);
            break;

        case DELETE_ALL:
            clear(students, size);
            cout << "All students deleted!\n";
            break;

        case EXIT:
            clear(students, size);
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Wrong choice!\n";
        }

    } while (choice != EXIT);
}