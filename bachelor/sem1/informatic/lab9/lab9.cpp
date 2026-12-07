#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "========================================" << endl;
    cout << " Лабораторная работа №9. Вариант 8 " << endl;
    cout << " Габов Даниил Алексеевич группа ИВТ-26-1б " << endl;
    cout << "========================================" << endl;

    cout << "\n--- Создание файла F1.txt ---" << endl;
    ofstream f1("F1.txt");
    f1 << "Это первая строка без цифр\n";
    f1 << "А вторая строка начинается на А\n";
    f1 << "Третья строка 123 содержит цифры\n";
    f1 << "А эта строка тоже на А\n";
    f1 << "Пятая строка чистая\n";
    f1 << "Шестая 999 строка\n";
    f1 << "А седьмая строка подходит\n";
    f1.close();
    cout << "Файл F1.txt создан (7 строк)." << endl;

    cout << "\n--- Копирование строк без цифр в F2.txt ---" << endl;
    ifstream in("F1.txt");
    ofstream out("F2.txt");
    
    string line;
    int count_A = 0;

       while (getline(in, line)) {

        bool has_digit = false;
        for (int i = 0; i < line.length(); i++) {
            if (line[i] >= '0' && line[i] <= '9') {
                has_digit = true;
                break;
            }
        }

        if (!has_digit) {
            out << line << endl;
            cout << "Скопировано: " << line << endl;
            if (line.find("А") == 0 || line.find("A") == 0) {
                count_A++;
            }
        }
    }
    in.close();
    out.close();

    cout << "\n--- Результат ---" << endl;
    cout << "Количество строк в F2.txt, начинающихся на 'А': " << count_A << endl;

    return 0;
}