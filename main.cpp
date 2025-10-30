#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <locale.h>
#include <cstdio>
#include <cstring>
#include "task1.h"
#include "task2.h"
#include "task3.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "RUS");

    // Буфер должен быть достаточно большим для:
    // исходной строки + 2 копии самого короткого слова
    const int MAX_SIZE = 1000;
    char str[MAX_SIZE];

    // Task 1: Строка как массив символов
    cout << "=== Task 1: Строка как массив символов ===" << endl;
    cout << "Введите строку (макс. ~300 символов для безопасности): ";
    cin.getline(str, MAX_SIZE);
    cout << "Исходная: \"" << str << "\"" << endl;
    processCharArray(str);
    cout << "Результат: \"" << str << "\"" << endl << endl;

    // Task 2: Строка в стиле языка Си
    cout << "=== Task 2: Строка в стиле языка Си ===" << endl;
    cout << "Введите строку (макс. ~300 символов для безопасности): ";
    cin.getline(str, MAX_SIZE);
    cout << "Исходная: \"" << str << "\"" << endl;
    processCString(str);
    cout << "Результат: \"" << str << "\"" << endl << endl;

    // Task 3: Работа с файлами
    cout << "=== Task 3: Работа с файлами ===" << endl;
    FILE* in = fopen("input.txt", "r");
    if (!in) {
        cout << "Ошибка: не найден файл input.txt\n";
        return 1;
    }

    char fileStr[MAX_SIZE];
    if (!fgets(fileStr, MAX_SIZE, in)) {
        cout << "Файл input.txt пуст или ошибка чтения.\n";
        fclose(in);
        return 1;
    }
    fclose(in);

    // Удаление символа новой строки
    size_t len = strlen(fileStr);
    if (len > 0 && fileStr[len - 1] == '\n') {
        fileStr[len - 1] = '\0';
    }

    cout << "Прочитано из input.txt: \"" << fileStr << "\"" << endl;
    processString(fileStr);

    FILE* out = fopen("output.txt", "w");
    if (!out) {
        cout << "Ошибка создания output.txt\n";
        return 1;
    }
    fputs(fileStr, out);
    fputc('\n', out); // добавляем \n для корректного отображения в текстовых редакторах
    fclose(out);
    cout << "Результат записан в output.txt: \"" << fileStr << "\"" << endl;

    return 0;
}