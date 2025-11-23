#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

map<string, vector<int>> students;

double calc_average(const vector<int>& grades)
{
    if (grades.empty())
    {
        return 0.0;
    }
    int sum = 0;
    for (int i = 0; i < grades.size(); i++)
    {
        sum = sum + grades[i];
    }
    return (double)sum / grades.size();
}

void print_all_sorted()
{
    if (students.empty())
    {
        cout << "немає студентiв" << endl;
        return;
    }

    vector<pair<double, string>> rating;
    for (const auto& student : students)
    {
        double average = calc_average(student.second);
        rating.push_back(make_pair(-average, student.first));
    }

    for (int i = 0; i < rating.size(); i++)
    {
        for (int j = i + 1; j < rating.size(); j++)
        {
            if (rating[i].first > rating[j].first)
            {
                pair<double, string> temp = rating[i];
                rating[i] = rating[j];
                rating[j] = temp;
            }
        }
    }

    cout << "рейтинг студентiв (по спаданню):" << endl;
    cout << "--------------------------------" << endl;

    for (int i = 0; i < rating.size(); i++)
    {
        string name = rating[i].second;
        double average = -rating[i].first;
        const vector<int>& grades = students[name];

        cout << name << " - ";

        int whole_part = (int)average;
        int decimal_part = (int)((average - whole_part) * 100 + 0.5);

        cout << whole_part << ".";
        if (decimal_part < 10)
        {
            cout << "0";
        }
        cout << decimal_part << " (";

        for (int j = 0; j < grades.size(); j++)
        {
            cout << grades[j];
            if (j < grades.size() - 1)
            {
                cout << " ";
            }
        }
        cout << ")" << endl;
    }
}

void add_student()
{
    string name;
    cout << "iм'я студента: ";
    cin.ignore();
    getline(cin, name);

    if (students.count(name) > 0)
    {
        cout << "такий студент вже є" << endl;
        return;
    }
    students[name] = vector<int>();
    cout << "студента додано" << endl;
}

void add_grade()
{
    string name;
    cout << "iм'я студента: ";
    cin.ignore();
    getline(cin, name);

    if (students.count(name) == 0)
    {
        cout << "студента не знайдено" << endl;
        return;
    }

    int grade;
    cout << "оцiнка (1-12): ";
    cin >> grade;

    if (grade < 1 || grade > 12)
    {
        cout << "неправильна оцiнка" << endl;
        return;
    }

    students[name].push_back(grade);
    cout << "оцiнку додано" << endl;
}

void show_student()
{
    string name;
    cout << "iм'я студента: ";
    cin.ignore();
    getline(cin, name);

    if (students.count(name) == 0)
    {
        cout << "студента не знайдено" << endl;
        return;
    }

    const vector<int>& grades = students[name];
    double average = calc_average(grades);

    cout << name << ": ";
    for (int i = 0; i < grades.size(); i++)
    {
        cout << grades[i];
        if (i < grades.size() - 1)
        {
            cout << " ";
        }
    }

    int whole_part = (int)average;
    int decimal_part = (int)((average - whole_part) * 100 + 0.5);

    cout << " середнє: " << whole_part << ".";
    if (decimal_part < 10)
    {
        cout << "0";
    }
    cout << decimal_part << endl;
}

void remove_student()
{
    string name;
    cout << "iм'я для видалення: ";
    cin.ignore();
    getline(cin, name);

    if (students.erase(name) > 0)
    {
        cout << "студента видалено" << endl;
    }
    else
    {
        cout << "студента не знайдено" << endl;
    }
}

void edit_student_name()
{
    string old_name;
    cout << "поточне iм'я студента: ";
    cin.ignore();
    getline(cin, old_name);

    if (students.count(old_name) == 0)
    {
        cout << "студента не знайдено" << endl;
        return;
    }

    string new_name;
    cout << "нове iм'я: ";
    getline(cin, new_name);

    if (students.count(new_name) > 0)
    {
        cout << "студент з таким iм'ям вже iснує" << endl;
        return;
    }

    students[new_name] = students[old_name];
    students.erase(old_name);
    cout << "iм'я студента змiнено" << endl;
}

void show_menu()
{
    cout << "1. додати студента" << endl;
    cout << "2. додати оцiнку" << endl;
    cout << "3. показати студента" << endl;
    cout << "4. рейтинг усiх" << endl;
    cout << "5. видалити студента" << endl;
    cout << "6. редагувати iм'я студента" << endl;
    cout << "7. вихiд" << endl;
    cout << "вибiр: ";
}

int main()
{
    setlocale(LC_ALL, "ukr");

    int choice;
    do
    {
        show_menu();
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            add_student();
            break;
        }
        case 2:
        {
            add_grade();
            break;
        }
        case 3:
        {
            show_student();
            break;
        }
        case 4:
        {
            print_all_sorted();
            break;
        }
        case 5:
        {
            remove_student();
            break;
        }
        case 6:
        {
            edit_student_name();
            break;
        }
        case 7:
        {
            cout << "програма успiшно крашнулась" << endl;
            break;
        }
        default:
        {
            cout << "такого пункту немає" << endl;
            break;
        }
        }
    } while (choice != 7);

    return 0;
}
