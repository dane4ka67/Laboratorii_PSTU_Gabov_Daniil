#include <iostream>
#include <fstream>
#include <windows.h>
#include <cstdio>
using namespace std;
struct Buyer {
    char fio[100];
    char address[100];
    char phone[20];
    char card[20]; 
};

void create_file(const char* filename, int count) {
    ofstream out(filename, ios::binary);
    if (!out) { cout << "Ошибка создания файла!" << endl; return; }
    
    Buyer b;
    for (int i = 0; i < count; i++) {
        cout << "\nЗапись №" << i + 1 << endl;
        
        cout << "ФИО: "; 
        cin.ignore(); 
        cin.getline(b.fio, 100);
        
        cout << "Адрес: "; 
        cin.getline(b.address, 100);
        
        cout << "Телефон: "; 
        cin.getline(b.phone, 20);
        
        cout << "Карта: "; 
        cin.getline(b.card, 20);
        
        out.write((char*)&b, sizeof(Buyer));
    }
    out.close();
}

void print_file(const char* filename) {
    ifstream in(filename, ios::binary);
    if (!in) { cout << "Файл пуст или не найден!" << endl; return; }
    
    Buyer b;
    int count = 0;
    cout << "\n--- Содержимое файла ---" << endl;
    while (in.read((char*)&b, sizeof(Buyer))) {
        cout << "\nЗапись №" << ++count << endl;
        cout << "ФИО: " << b.fio << endl;
        cout << "Адрес: " << b.address << endl;
        cout << "Телефон: " << b.phone << endl;
        cout << "Карта: " << b.card << endl;
    }
    in.close();
}

void delete_first(const char* filename, int k) {
    ifstream in(filename, ios::binary);
    ofstream temp("temp.dat", ios::binary);
    if (!in || !temp) { cout << "Ошибка файлов!" << endl; return; }

    Buyer b;
    for (int i = 0; i < k; i++) {
        if (!in.read((char*)&b, sizeof(Buyer))) break;
    }
    // Остальные пишем в temp
    while (in.read((char*)&b, sizeof(Buyer))) {
        temp.write((char*)&b, sizeof(Buyer));
    }
    in.close();
    temp.close();

    remove(filename);
    rename("temp.dat", filename);
}

void add_to_end(const char* filename, int k) {
    ofstream out(filename, ios::binary | ios::app);
    if (!out) { cout << "Ошибка открытия!" << endl; return; }
    
    Buyer b;
    for (int i = 0; i < k; i++) {
        cout << "\nНовая запись №" << i + 1 << endl;
        
        cout << "ФИО: "; 
        cin.ignore(); // Очищаем буфер
        cin.getline(b.fio, 100);
        
        cout << "Адрес: "; 
        cin.getline(b.address, 100);
        
        cout << "Телефон: "; 
        cin.getline(b.phone, 20);
        
        cout << "Карта: "; 
        cin.getline(b.card, 20);
        
        out.write((char*)&b, sizeof(Buyer));
    }
    out.close();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "========================================" << endl;
    cout << " Лабораторная работа №8. Вариант 8 " << endl;
    cout << " Габов Даниил Алексеевич группа ИВТ-26-1б " << endl;
    cout << "========================================" << endl;

    const char* filename = "buyers.dat";

    cout << "\n--- Создание файла ---" << endl;
    create_file(filename, 5);

    print_file(filename);

    cout << "\n--- Удаление 3 элементов из начала ---" << endl;
    delete_first(filename, 3);

    cout << "\n--- Добавление 3 элементов в конец ---" << endl;
    add_to_end(filename, 3);
    print_file(filename);
    return 0;
}