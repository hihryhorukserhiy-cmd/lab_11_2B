#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { ME, MF, FI, IM, KN };
const char* specStr[] = { "МЕ", "МФ", "ФІ", "ІМ", "КН" };

struct Student {
    char prizv[51];
    unsigned kurs;
    Spec spec;
    unsigned phys;
    unsigned math;
    union {
        unsigned program;
        unsigned nummethtod;
        unsigned pedagogy;
    };
};

void Create(const string filename);
void Print(const string filename);
void InputThirdSubject(Student &s);
void MathGrades(const string filename);
void PrintPrizv(const string filename);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


   
    string filename;
    cout << "Введіть ім'я файлу: ";
	cin >> filename;



    Create(filename);
    Print(filename);
    MathGrades(filename);
    PrintPrizv(filename);

    return 0;
}

void InputThirdSubject(Student &s) {
    switch (s.spec) {
    case KN:
        cout << "Оцінка з програмування: "; cin >> s.program; break;
    case IM:
        cout << "Оцінка з чисельних методів: "; cin >> s.nummethtod; break;
    default:
        cout << "Оцінка з педагогіки: "; cin >> s.pedagogy; break;
    }
}

void Create(const string filename) {
	ofstream f(filename, ios::binary);
    if(!f) return;

    int n;
	cout << "Введіть кількість студентів: ";
	cin >> n;

    for (int i = 0; i < n; i++) {
        Student s;
        int spec;
        cout << "Студент #" << i + 1 << ":" << endl;
		cin.ignore(10000, '\n');

  
        cout << "Прізвище: "; cin.getline(s.prizv, 50);
        cout << "Курс: "; cin >> s.kurs;
        cout << "Спеціальність (0 - ME, 1 - MF, 2 - FI, 3 - IM, 4 - KN): ";
        cin >> spec;
        s.spec = (Spec)spec;
        cout << "Оцінка з фізики: "; cin >> s.phys;
        cout << "Оцінка з математики: "; cin >> s.math;

        InputThirdSubject(s);
		f.write((char*)&s, sizeof(Student));
    }
    f.close();
}

void Print(const string filename) {
	ifstream f(filename, ios::binary);  
	if (!f) return;
    cout << "\n" << string(69, '=') << endl;
    cout << "| # |   Прізвище   | Курс | Спец | Фіз | Мат | Прогр | Числ | Педаг |" << endl;
    cout << string(69, '-') << endl;

    Student s;
    int i = 1;


    while (f.read((char*)&s, sizeof(Student)))
    {
        cout << "|" << setw(2) << i++ << " | "
            << setw(12) << s.prizv << " | "
            << setw(4) << s.kurs << " | "
            << setw(4) << specStr[s.spec] << " | "
            << setw(3) << s.phys << " | "
            << setw(3) << s.math << " | ";

        if
            (s.spec == KN)
            cout << setw(5) << s.program << " | " << setw(4) << " " << " | " << setw(5) << " " << " |";
        else if
            (s.spec == IM)
            cout << setw(5) << " " << " | " << setw(4) << s.nummethtod << " | " << setw(5) << " " << " |";
        else
            cout << setw(5) << " " << " | " << setw(4) << " " << " | " << setw(5) << s.pedagogy << " |";

        cout << endl;
    }
    cout << string(69, '=') << endl;
}

void MathGrades(const string filename) {
	ifstream f(filename, ios::binary);
	if (!f) return;

	int c5 = 0, c4 = 0, c3 = 0;
    Student s;
    while(f.read((char*)&s, sizeof(Student)))
    {
        if (s.math == 5) c5++;
        if (s.math == 4) c4++;
        if (s.math == 3) c3++;
	}
    f.close();

    cout << "\nРезультати з математики" << endl
        << "Кількість 5-ок: " << c5 << endl
        << "Кількість 4-ок: " << c4 << endl
        << "Кількість 3-ок: " << c3 << endl;
}

void PrintPrizv(const string filename) {
    ifstream f(filename, ios::binary);
    if (!f) return;

    cout << "\nСтуденти у яких оцінка 5 з предметів математика та фізика:" << endl;
    Student s;
    bool found = false;
    while (f.read((char*)&s, sizeof(Student)))
    {
        if (s.math == 5 && s.phys == 5) {
            cout << s.prizv << endl;
            found = true;
        }
    }
    if (!found) cout << "Немає таких студентів." << endl;
    f.close();
}
    
