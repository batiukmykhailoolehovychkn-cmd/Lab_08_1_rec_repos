#include "pch.h"
#define _CRT_SECURE_NO_WARNINGS
#include "CppUnitTest.h"
#include "../Lab_08_1_rec/Lab_08_1_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab081rec
{
	TEST_CLASS(UnitTestLab081rec)
	{
	public:
        // 1. Тест для перевірки наявності всіх літер слова "while" 
        TEST_METHOD(TestIncludeAllRecursive)
        {
            // Усі літери 'w', 'h', 'i', 'l', 'e' присутні в різних місцях
            Assert::IsTrue(IncludeAll("we have a light", "while", 0));

            // Відсутня літера 'l'
            Assert::IsFalse(IncludeAll("white couch", "while", 0));

            // Порожній рядок
            Assert::IsFalse(IncludeAll("", "while", 0));
        }

        // 2. Тест для рекурсивної заміни "while" на "**"
        TEST_METHOD(TestChangeRecursive)
        {
            const char* source = "while test while";
            char* dest = new char[51]; // Виділяємо пам'ять
            dest[0] = '\0'; // Ініціалізуємо порожнім рядком

            // Виклик рекурсивної функції
            Change(dest, source, dest, 0);

            // Очікуваний результат: "** test **"
            Assert::AreEqual("** test **", dest);

            delete[] dest; // Звільнення пам'яті
        }

        // 3. Тест на випадок відсутності входжень для заміни
        TEST_METHOD(TestChangeRecursiveNoMatch)
        {
            const char* source = "no matches";
            char* dest = new char[51];
            dest[0] = '\0';

            Change(dest, source, dest, 0);

            Assert::AreEqual("no matches", dest);

            delete[] dest;
        }
    };
}