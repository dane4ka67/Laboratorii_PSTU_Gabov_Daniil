#include <iostream>
#include <cstdlib>   
#include <ctime>     
using namespace std;

int** createArray(int n, int m)
{
    int **a = new int*[n];
    for (int i = 0; i < n; i++)
        a[i] = new int[m];
    return a;
}

void fillArray(int **a, int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            a[i][j] = rand() % 100;  
}

void printArray(int **a, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

void deleteArray(int **a, int n)
{
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;
}

int** addRow(int **a, int n, int m, int k)
{
    int **b = new int*[n + 1];        
    for (int i = 0; i < n + 1; i++)
        b[i] = new int[m];

    int bi = 0;                       
    for (int i = 0; i < n; i++)
    {
        if (bi == k - 1)             
        {
            for (int j = 0; j < m; j++)
                b[bi][j] = rand() % 100; 
            bi++;
        }
        for (int j = 0; j < m; j++)
            b[bi][j] = a[i][j];         
        bi++;
    }

    if (bi == k - 1)
        for (int j = 0; j < m; j++)
            b[bi][j] = rand() % 100;

    return b;
}

int main()
{
    srand(time(0));                   

    int n, m;
    cout << "Введите количество строк: ";
    cin >> n;
    cout << "Введите количество столбцов: ";
    cin >> m;

    int **x = createArray(n, m);
    fillArray(x, n, m);

    cout << "\nИсходный массив (x):\n";
    printArray(x, n, m);

    int k;
    cout << "\nВведите номер строки для вставки (1.." << n + 1 << "): ";
    cin >> k;

    int **y = addRow(x, n, m, k);

    cout << "\nРезультат (y) — массив после вставки:\n";
    printArray(y, n + 1, m);

    deleteArray(x, n);       
    deleteArray(y, n + 1);    

    return 0;
}