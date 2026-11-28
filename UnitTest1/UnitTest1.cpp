#include "pch.h"
#include "CppUnitTest.h"
#include <sstream>
#include <typeinfo>


#include "../OOP_lab_4.1/Child.cpp"
#include "../OOP_lab_4.1/Father.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab41
{
    TEST_CLASS(UnitTestLab41)
    {
    public:

        // Тест 1: Перевірка конструктора ініціалізації, сетерів та гетерів
        TEST_METHOD(TestChildInitializationAndGetters)
        {
            Child child("Taras", "Shevchenko", "Hryhorovych");

            Assert::AreEqual(string("Taras"), child.getFirstName());
            Assert::AreEqual(string("Shevchenko"), child.getLastName());
            Assert::AreEqual(string("Hryhorovych"), child.getPatronymic());
        }

        // Тест 2: Перевірка валідації у сетерах (передача порожніх рядків)
        TEST_METHOD(TestSettersValidation)
        {
            Child child("", "", "");

            Assert::AreEqual(string("No_FirstName"), child.getFirstName());
            Assert::AreEqual(string("No_LastName"), child.getLastName());
            Assert::AreEqual(string("No_Patronymic"), child.getPatronymic());
        }

        // Тест 3: Перевірка поліморфізму та віртуальної функції getRole()
        TEST_METHOD(TestPolymorphismAndVirtualRole)
        {
            // Створюємо поліморфний об'єкт через вказівник на абстрактний базовий клас
            Father* polyObj = new Child("Ivan", "Franko", "Yakovych");

            // Перевіряємо пізнє зв'язування для віртуального методу getRole()
            Assert::AreEqual(string("Child"), polyObj->getRole());

            delete polyObj;
        }

        // Тест 4: Перевірка RTTI (typeid та dynamic_cast)
        TEST_METHOD(TestRTTIIdentification)
        {
            Father* polyObj = new Child("Lesya", "Ukrainka", "Petrivna");

            // Перевірка, що справжній тип розіменованого об'єкта збігається з Child
            Assert::IsTrue(typeid(*polyObj) == typeid(Child));

            // Перевірка безпечного приведення типу вниз по ієрархії
            Child* castedChild = dynamic_cast<Child*>(polyObj);
            Assert::IsNotNull(castedChild);
            Assert::AreEqual(string("Petrivna"), castedChild->getPatronymic());

            delete polyObj;
        }

        // Тест 5: Перевірка дружніх операцій вводу >> та виводу <<
        TEST_METHOD(TestFriendStreamOperators)
        {
            Father* polyObj = new Child();

            // Імітуємо введення даних користувачем через строковий потік
            stringstream inputStream("Bohdan Khmelnytskyi Mykhailovych");
            inputStream >> *polyObj;

            // Перевіряємо, чи сетери коректно записали введені дані
            Assert::AreEqual(string("Bohdan"), polyObj->getFirstName());
            Assert::AreEqual(string("Khmelnytskyi"), polyObj->getLastName());

            // Перевіряємо форматування дружньої операції виводу <<
            stringstream outputStream;
            outputStream << *polyObj;

            string expectedOutput = "Role: Child | Last Name: Khmelnytskyi | First Name: Bohdan | Patronymic: Mykhailovych";
            Assert::AreEqual(expectedOutput, outputStream.str());

            delete polyObj;
        }
    };
}