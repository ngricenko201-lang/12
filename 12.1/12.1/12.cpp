// Lab 12.1
// Binary files
// Варіант 4
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

// Прототипи функцій
bool CreateBIN(const char* fname);                      // створення бінарного файлу
int ProcessBIN(const char* fname1, const char* fname2); // обробка файлу (копіювання латинських букв)
void PrintBIN(const char* fname);                       // виведення вмісту бінарного файлу

int main()
{
    string fname1, fname2;

    // Зчитуємо імена вхідного та вихідного файлів
    cout << "Enter source file name: ";
    cin >> fname1;
    cout << "Enter result file name: ";
    cin >> fname2;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Створюємо вхідний бінарний файл із символів, введених користувачем
    if (!CreateBIN(fname1.c_str()))
    {
        cout << "Error: file was not created." << endl;
        return 1; 
    }

    // Переписуємо у другий файл лише латинські літери;
    // k - кількість переписаних компонентів
    int k = ProcessBIN(fname1.c_str(), fname2.c_str());
    if (k < 0)
    {
        cout << "Error: file processing failed." << endl;
        return 1;
    }
    cout << "Copied components: " << k << endl;

    // Виводимо вміст результуючого файлу на екран
    cout << "Result file content:" << endl;
    PrintBIN(fname2.c_str());

    return 0;
}

// Формує бінарний файл, компонентами якого є символи
bool CreateBIN(const char* fname)
{
    // Відкриваємо файл для запису в бінарному режимі
    ofstream f(fname, ios::binary);
    if (!f)
        return false; 

    string s;
  
    while (true)
    {
        cout << "Enter characters (one line): ";
        if (getline(cin, s))
        {
            if (!s.empty())
                break;
            cout << "Error: empty input. Try again." << endl;
        }
        else
        {
            
            if (cin.eof())
                return false;
          
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: invalid input. Try again." << endl;
        }
    }

    // Записуємо рядок у файл посимвольно: кожен символ - одна компонента файлу
    for (size_t i = 0; i < s.length(); i++)
        f.write(&s[i], sizeof(char));

    return true;
}

// Переписує з першого файлу в другий компоненти, що є латинськими буквами;
// повертає кількість переписаних компонентів або -1 у разі помилки
int ProcessBIN(const char* fname1, const char* fname2)
{
    // Відкриваємо вхідний файл для читання, вихідний - для запису (бінарний режим)
    ifstream f(fname1, ios::binary);
    if (!f)
        return -1;
    ofstream g(fname2, ios::binary);
    if (!g)
        return -1;

    int k = 0; 
    char c;
    // Читаємо файл по одному символу до його кінця
    while (f.read(&c, sizeof(char)))
    {
        // Перевіряємо, чи символ є латинською літерою (велика або мала)
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        {
            g.write(&c, sizeof(char)); // записуємо символ у результуючий файл
            k++;
        }
    }
    return k;
}

// Виводить на екран вміст бінарного файлу
void PrintBIN(const char* fname)
{
    // Відкриваємо файл для читання в бінарному режимі
    ifstream f(fname, ios::binary);
    if (!f)
    {
        cout << "Error: cannot open file." << endl;
        return;
    }

    char c;
    // Читаємо та виводимо символи по одному до кінця файлу
    while (f.read(&c, sizeof(char)))
        cout << c;
    cout << endl;
}