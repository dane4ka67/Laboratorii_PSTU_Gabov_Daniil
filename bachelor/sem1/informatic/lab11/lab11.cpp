// lab11.cpp — упрощённая версия
// Лаба 11: одно- и двунаправленный списки + вариант 8

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== СТРУКТУРЫ =====
struct Node1 { int d; Node1* next; };           // однонаправленный
struct Node2 { int d; Node2* prev; Node2* next; }; // двунаправленный

// ===== ОДНОНАПРАВЛЕННЫЙ =====
Node1* n1(int v, Node1* p) { Node1* x = new Node1; x->d = v; x->next = p; return x; }

void pushFront1(Node1*& h, int v) { h = n1(v, h); }

void pushBack1(Node1*& h, int v) {
    if (!h) { h = n1(v, 0); return; }
    Node1* t = h; while (t->next) t = t->next;
    t->next = n1(v, 0);
}

void insertAt1(Node1*& h, int idx, int v) {
    if (idx <= 0) { pushFront1(h, v); return; }
    Node1* t = h; for (int i = 0; i < idx - 1 && t; i++) t = t->next;
    if (t) t->next = n1(v, t->next); else pushBack1(h, v);
}

void insertBefore1(Node1*& h, int key, int v) {
    if (!h) return;
    if (h->d == key) { pushFront1(h, v); return; }
    Node1* t = h;
    while (t->next && t->next->d != key) t = t->next;
    if (t->next) t->next = n1(v, t->next);
}

void insertAfter1(Node1* h, int key, int v) {
    while (h && h->d != key) h = h->next;
    if (h) h->next = n1(v, h->next);
}

void eraseK1(Node1*& h, int idx, int k) {
    for (int i = 0; i < k; i++) {
        if (!h) return;
        if (idx == 0) { Node1* t = h; h = h->next; delete t; continue; }
        Node1* t = h; for (int j = 0; j < idx - 1 && t->next; j++) t = t->next;
        if (t->next) { Node1* p = t->next; t->next = p->next; delete p; }
    }
}

void insertK1(Node1*& h, int idx, int k) {
    for (int i = 0; i < k; i++) insertAt1(h, idx + i, rand() % 100);
}

// Вариант 8: удалить после номера m
void delAfter1(Node1*& h, int m) {
    if (!h || m <= 0) return;
    Node1* t = h; int pos = 1;
    while (t && pos < m) { t = t->next; pos++; }
    if (t && t->next) { Node1* d = t->next; t->next = d->next; delete d; }
}

// Вариант 8: K в начало
void addKFront1(Node1*& h, int k) {
    for (int i = 0; i < k; i++) pushFront1(h, rand() % 100);
}

void sort1(Node1*& h, bool asc) {
    Node1* s = 0;
    while (h) {
        Node1* t = h; h = h->next;
        if (!s || (asc ? t->d < s->d : t->d > s->d)) { t->next = s; s = t; }
        else {
            Node1* p = s;
            while (p->next && (asc ? p->next->d <= t->d : p->next->d >= t->d)) p = p->next;
            t->next = p->next; p->next = t;
        }
    }
    h = s;
}

void double1(Node1* h) {
    while (h) { Node1* c = n1(h->d, h->next); h->next = c; h = c->next; }
}

void print1(Node1* h) {
    if (!h) { cout << "Список пуст!" << endl; return; }
    while (h) { cout << h->d << " "; h = h->next; }
    cout << endl;
}

void clear1(Node1*& h) { while (h) { Node1* t = h; h = h->next; delete t; } }

// ===== ДВУНАПРАВЛЕННЫЙ =====
Node2* n2(int v, Node2* pv, Node2* nx) { Node2* x = new Node2; x->d = v; x->prev = pv; x->next = nx; return x; }

void pushFront2(Node2*& h, int v) {
    Node2* x = n2(v, 0, h); if (h) h->prev = x; h = x;
}

void pushBack2(Node2*& h, int v) {
    if (!h) { h = n2(v, 0, 0); return; }
    Node2* t = h; while (t->next) t = t->next;
    t->next = n2(v, t, 0);
}

void insertAt2(Node2*& h, int idx, int v) {
    if (idx <= 0) { pushFront2(h, v); return; }
    Node2* t = h; for (int i = 0; i < idx - 1 && t; i++) t = t->next;
    if (!t) { pushBack2(h, v); return; }
    Node2* x = n2(v, t, t->next);
    if (t->next) t->next->prev = x;
    t->next = x;
}

void insertBefore2(Node2*& h, int key, int v) {
    Node2* t = h; while (t && t->d != key) t = t->next;
    if (!t) return;
    if (t == h) { pushFront2(h, v); return; }
    Node2* x = n2(v, t->prev, t);
    t->prev->next = x; t->prev = x;
}

void insertAfter2(Node2*& h, int key, int v) {
    Node2* t = h; while (t && t->d != key) t = t->next;
    if (!t) return;
    Node2* x = n2(v, t, t->next);
    if (t->next) t->next->prev = x;
    t->next = x;
}

void eraseK2(Node2*& h, int idx, int k) {
    Node2* t = h; for (int i = 0; i < idx && t; i++) t = t->next;
    for (int i = 0; i < k && t; i++) {
        Node2* nx = t->next;
        if (t->prev) t->prev->next = nx; else h = nx;
        if (nx) nx->prev = t->prev;
        delete t; t = nx;
    }
}

void insertK2(Node2*& h, int idx, int k) {
    for (int i = 0; i < k; i++) insertAt2(h, idx + i, rand() % 100);
}

// Вариант 8
void delAfter2(Node2*& h, int m) {
    Node2* t = h; int pos = 1;
    while (t && pos < m) { t = t->next; pos++; }
    if (t && t->next) {
        Node2* d = t->next;
        t->next = d->next;
        if (d->next) d->next->prev = t;
        delete d;
    }
}

void addKFront2(Node2*& h, int k) {
    for (int i = 0; i < k; i++) pushFront2(h, rand() % 100);
}

void sort2(Node2*& h, bool asc) {
    Node2* s = 0;
    while (h) {
        Node2* t = h; h = h->next;
        t->prev = t->next = 0;
        if (!s || (asc ? t->d < s->d : t->d > s->d)) {
            t->next = s; if (s) s->prev = t; s = t;
        } else {
            Node2* p = s;
            while (p->next && (asc ? p->next->d <= t->d : p->next->d >= t->d)) p = p->next;
            t->next = p->next; t->prev = p;
            if (p->next) p->next->prev = t;
            p->next = t;
        }
    }
    h = s;
}

void double2(Node2* h) {
    while (h) {
        Node2* c = n2(h->d, h, h->next);
        if (h->next) h->next->prev = c;
        h->next = c; h = c->next;
    }
}

void print2(Node2* h) {
    if (!h) { cout << "Список пуст!" << endl; return; }
    while (h) { cout << h->d << " "; h = h->next; }
    cout << endl;
}

void clear2(Node2*& h) { while (h) { Node2* t = h; h = h->next; delete t; } }

// ===== MAIN =====
int main() {
    srand(time(0));

    Node1* h1 = 0;
    Node2* h2 = 0;

    int n;
    cout << "Сколько элементов: "; cin >> n;
    for (int i = 0; i < n; i++) {
        int v = rand() % 100;
        pushBack1(h1, v);
        pushBack2(h2, v);
    }

    cout << "\nИсходные:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // начало/конец/индекс
    int v;
    cout << "\nВ начало: "; cin >> v;
    pushFront1(h1, v); pushFront2(h2, v);

    cout << "В конец: "; cin >> v;
    pushBack1(h1, v); pushBack2(h2, v);

    int idx;
    cout << "Индекс и значение: "; cin >> idx >> v;
    insertAt1(h1, idx, v); insertAt2(h2, idx, v);

    cout << "После добавлений:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // перед/после
    int key;
    cout << "\nКлюч и значение (перед): "; cin >> key >> v;
    insertBefore1(h1, key, v); insertBefore2(h2, key, v);

    cout << "Ключ и значение (после): "; cin >> key >> v;
    insertAfter1(h1, key, v); insertAfter2(h2, key, v);

    cout << "После перед/после:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // удалить/добавить K с индекса
    int k;
    cout << "\nИндекс и сколько удалить: "; cin >> idx >> k;
    eraseK1(h1, idx, k); eraseK2(h2, idx, k);

    cout << "Индекс и сколько добавить: "; cin >> idx >> k;
    insertK1(h1, idx, k); insertK2(h2, idx, k);

    cout << "После удаления/добавления:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // вариант 8
    int m;
    cout << "\nУдалить после номера: "; cin >> m;
    delAfter1(h1, m); delAfter2(h2, m);

    cout << "Сколько в начало (K): "; cin >> k;
    addKFront1(h1, k); addKFront2(h2, k);

    cout << "После варианта 8:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // сортировка
    sort1(h1, true); sort2(h2, true);
    cout << "\nПо возрастанию:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    sort1(h1, false); sort2(h2, false);
    cout << "По убыванию:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    // удвоение
    double1(h1); double2(h2);
    cout << "\nУдвоение:\n1) "; print1(h1);
    cout << "2) "; print2(h2);

    clear1(h1); clear2(h2);
    return 0;
}