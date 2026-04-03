#include <iostream>
#include <iomanip>
#include <Windows.h>   
#include <string>
#include <fstream> 

using namespace std;

enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYSICS_INFORMATICS, LABOR_STUDY };

struct StudentA {
    char surname[51];
    int course;
    Speciality spec;
    int physics;
    int math;
    int informatics;
};
void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);

    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;

    StudentA s;
    for (int i = 0; i < n; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cout << "Прізвище: "; cin >> s.surname;
        cout << "Курс: "; cin >> s.course;

        int sp;
        cout << "Спеціальність (0-Комп. науки, 1-Інформатика, 2-Математика та економіка, 3-Фізика та інформатика, 4-Трудове навчання): ";
        do {

            cin >> sp;

        } while (sp < 0 || sp > 4);
        s.spec = static_cast<Speciality>(sp);

        cout << "Оцінка з фізики: "; cin >> s.physics;
        cout << "Оцінка з математики: "; cin >> s.math;
        cout << "Оцінка з інформатики: "; cin >> s.informatics;
        fout.write((char*)&s, sizeof(StudentA));
    }

    fout.close();
}
void PrintBIN(char* fname)    
{
    ifstream fin(fname, ios::binary);

    string specStr[] = { "Комп. науки", "Інформатика", "Мат. та ек.", "Фіз. та інф.", "Труд. навч." };

    cout << "===============================================================================================\n";
    cout << "| №   |    Прізвище     | Курс |       Спеціальність      | Фізика | Математика | Інформатика |\n";
    cout << "-----------------------------------------------------------------------------------------------\n";

    StudentA s;
    int i = 1;

    while (fin.read((char*)&s, sizeof(StudentA)))  
    {
       
        cout << "| " << setw(3) << right << i++
            << " | " << setw(15) << left << s.surname
            << " | " << setw(4) << left << s.course
            << " | " << setw(24) << left << specStr[s.spec]
            << " | " << setw(6) << left << s.physics
            << " | " << setw(10) << left << s.math
            << " | " << setw(11) << left << s.informatics
            << " |" << endl;
    }

    cout << "===============================================================================================\n\n";
    fin.close();
}

double percentExcellent(char* fname)
{
    ifstream fin(fname, ios::binary);
    StudentA s;

    int count = 0;
    int total = 0;

    while (fin.read((char*)&s, sizeof(StudentA)))
    {
        total++;

        if (s.physics == 5 && s.math == 5 && s.informatics == 5)
            count++;
    }
    if (total == 0) return 0;
    return (double)count / total * 100;
}

void printPhysics5(char* fname) 
{
    ifstream fin(fname, ios::binary);
    StudentA s;
    bool found = false;
    cout << "\nСтуденти, які отримали 5 з фізики:\n";

    while (fin.read((char*)&s, sizeof(StudentA)))
    {
        if (s.physics == 5)
        {
            cout << "  " << s.surname << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "Таких студентів немає." << endl;
    }

    fin.close();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100]; 
    cout << "Введіть ім'я файлу: "; 
    cin >> fname;

    CreateBIN(fname);
    PrintBIN(fname);

    double perc = percentExcellent(fname);
    cout << "\nВідсоток студентів на 'відмінно': " << percentExcellent(fname) << "%\n";

    printPhysics5(fname);

    return 0;
}