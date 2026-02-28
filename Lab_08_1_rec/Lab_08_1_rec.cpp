#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

using namespace std;

// Допоміжна рекурсивна функція для пошуку ОДНОГО символу в рядку
bool HasChar(const char* s, const char c, int i)
{
    if (s[i] == '\0') // Базовий випадок: дійшли до кінця рядка
        return false;
    if (s[i] == c) // Символ знайдено
        return true;
    return HasChar(s, c, i + 1); // Рекурсивний перехід до наступного символу
}

// Функція для перевірки, чи містить рядок ВСІ букви з цільового набору
bool IncludeAll(const char* s, const char* target, int i)
{
    if (target[i] == '\0') // Усі букви з "while" перевірено
        return true;
    if (HasChar(s, target[i], 0)) // Якщо поточна буква є в рядку s
        return IncludeAll(s, target, i + 1); // Перевіряємо наступну букву
    return false; // Якщо хоча б однієї букви немає
}

// Рекурсивна функція для заміни "while" на "**"
char* Change(char* dest, const char* str, char* t, int i)
{
    if (str[i + 4] != '\0') // Перевіряємо, чи достатньо символів для "while"
    {
        if (str[i] == 'w' && str[i + 1] == 'h' && str[i + 2] == 'i' &&
            str[i + 3] == 'l' && str[i + 4] == 'e')
        {
            strcat(t, "**");
            return Change(dest, str, t + 2, i + 5); // Пропускаємо 5 символів
        }
        else
        {
            *t++ = str[i++];
            *t = '\0';
            return Change(dest, str, t, i);
        }
    }
    else // Копіюємо залишок рядка, якщо "while" вже не вміститься
    {
        while (str[i] != '\0')
        {
            *t++ = str[i++];
        }
        *t = '\0';
        return dest;
    }
}

int main()
{
    char str[101];
    cout << "Enter string:" << endl;
    cin.getline(str, 100);

    if (IncludeAll(str, "while", 0))
        cout << "The string contains all letters of the word 'while'." << endl;
    else
        cout << "The string does NOT contain all letters of the word 'while'." << endl;

    char* dest = new char[151]; // Виділяємо пам'ять із запасом
    dest[0] = '\0';

    char* result = Change(dest, str, dest, 0);

    cout << "Modified string: " << result << endl;

    delete[] dest;
    return 0;
}