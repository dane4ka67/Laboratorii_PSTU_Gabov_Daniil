#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------- Структура элемента двусвязного списка ----------
struct Node
{
    int data;       // ключевое поле (тип int)
    Node *prev;     // указатель на предыдущий элемент
    Node *next;     // указатель на следующий элемент
};

// ---------- 1. Создание пустого списка ----------
Node* createList()
{
    return NULL;
}

// ---------- Добавление элемента в конец (вспомогательная) ----------
void appendToEnd(Node *&head, Node *&tail, int value)
{
    Node *p = new Node;
    p->data = value;
    p->next = NULL;
    p->prev = tail;

    if (tail != NULL)
        tail->next = p;
    else
        head = p;

    tail = p;
}

// ---------- 2. Печать списка ----------
void printList(Node *head)
{
    if (head == NULL)
    {
        cout << "Список пуст!" << endl;
        return;
    }
    Node *p = head;
    while (p != NULL)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// ---------- 3. Добавление K элементов в НАЧАЛО списка (вариант 8) ----------
void addToFront(Node *&head, Node *&tail, int K)
{
    for (int i = 0; i < K; i++)
    {
        Node *p = new Node;
        p->data = rand() % 100;
        p->prev = NULL;
        p->next = head;

        if (head != NULL)
            head->prev = p;
        else
            tail = p;

        head = p;
    }
}

// ---------- 4. Удаление элемента ПОСЛЕ элемента с номером m (вариант 8) ----------
void deleteAfter(Node *&head, Node *&tail, int m)
{
    if (head == NULL)
    {
        cout << "Список пуст, удалять нечего." << endl;
        return;
    }

    // Ищем элемент с номером m (нумерация с 1)
    Node *p = head;
    int pos = 1;
    while (p != NULL && pos < m)
    {
        p = p->next;
        pos++;
    }

    if (p == NULL)
    {
        cout << "Элемент с номером " << m << " не найден." << endl;
        return;
    }

    Node *del = p->next;     // элемент, который удаляем (после m-го)
    if (del == NULL)
    {
        cout << "После элемента " << m << " нет элемента для удаления." << endl;
        return;
    }

    p->next = del->next;
    if (del->next != NULL)
        del->next->prev = p;
    else
        tail = p;            // удаляли последний элемент

    delete del;
    cout << "Элемент после " << m << "-го удалён." << endl;
}

// ---------- 5. Запись списка в файл ----------
void saveToFile(Node *head, const char *filename)
{
    ofstream fout(filename);
    if (!fout.is_open())
    {
        cout << "Ошибка открытия файла для записи." << endl;
        return;
    }
    Node *p = head;
    while (p != NULL)
    {
        fout << p->data << " ";
        p = p->next;
    }
    fout.close();
    cout << "Список записан в файл " << filename << endl;
}

// ---------- 6. Уничтожение списка ----------
void destroyList(Node *&head, Node *&tail)
{
    Node *p = head;
    while (p != NULL)
    {
        Node *next = p->next;
        delete p;
        p = next;
    }
    head = NULL;
    tail = NULL;
}

// ---------- 7. Восстановление списка из файла ----------
void restoreFromFile(Node *&head, Node *&tail, const char *filename)
{
    ifstream fin(filename);
    if (!fin.is_open())
    {
        cout << "Ошибка открытия файла для чтения." << endl;
        return;
    }
    int value;
    while (fin >> value)
        appendToEnd(head, tail, value);
    fin.close();
    cout << "Список восстановлен из файла " << filename << endl;
}

// ---------- main ----------
int main()
{
    srand(time(0));
    setlocale(LC_ALL, "Russian");

    Node *head = createList();
    Node *tail = NULL;

    // 1. Создаём список из n элементов
    int n;
    cout << "Введите количество элементов списка: ";
    cin >> n;
    for (int i = 0; i < n; i++)
        appendToEnd(head, tail, rand() % 100);

    cout << "\nИсходный список:\n";
    printList(head);

    // 2. Удаляем элемент после элемента с заданным номером
    int m;
    cout << "\nВведите номер элемента, ПОСЛЕ которого удалить: ";
    cin >> m;
    deleteAfter(head, tail, m);
    cout << "Список после удаления:\n";
    printList(head);

    // 3. Добавляем K элементов в начало списка
    int K;
    cout << "\nВведите K (сколько элементов добавить в начало): ";
    cin >> K;
    addToFront(head, tail, K);
    cout << "Список после добавления в начало:\n";
    printList(head);

    // 4. Запись в файл
    saveToFile(head, "list.txt");

    // 5. Уничтожение и проверка, что список пуст
    destroyList(head, tail);
    cout << "\nПосле уничтожения:\n";
    printList(head);   // должно вывести "Список пуст!"

    // 6. Восстановление из файла
    restoreFromFile(head, tail, "list.txt");
    cout << "\nВосстановленный список:\n";
    printList(head);

    // 7. Финальное уничтожение
    destroyList(head, tail);

    return 0;
}