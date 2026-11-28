#include <iostream>
#include <typeinfo> // Для використання RTTI (typeid та класу type_info)
#include "Father.h"
#include "Child.h"

using namespace std;

int main() {
    int count;
    cout << "Enter the number of objects to create: ";
    cin >> count;

    if (count <= 0) {
        cout << "The number must be greater than 0!" << endl;
        return 1;
    }

    // Визначаємо динамічний масив вказівників на абстрактний базовий клас Father
    Father** familyArray = new Father * [count];

    cout << "\n--- User Data Input ---" << endl;
    for (int i = 0; i < count; ++i) {
        cout << "\nObject #" << (i + 1) << " (class Child):" << endl;

        // Створюємо об'єкт похідного класу та присвоюємо адресу вказівнику базового класу
        familyArray[i] = new Child();

        // Використовуємо дружню операцію вводу >> (яка викликає віртуальний Read з сетерами)
        cin >> *familyArray[i];
    }

    cout << "\n=======================================================" << endl;
    cout << "POLYMORPHIC OBJECTS & RTTI RESULTS" << endl;
    cout << "=======================================================" << endl;

    for (int i = 0; i < count; ++i) {
        cout << "\n--- Array Element [" << i << "] ---" << endl;

        // 1. Визначення справжнього типу поліморфного об'єкта за допомогою RTTI (typeid)
        cout << "Declared pointer type: " << typeid(familyArray[i]).name() << endl;
        cout << "Actual object type (*ptr): " << typeid(*familyArray[i]).name() << endl;

        // 2. Перевірка через dynamic_cast (другий елемент RTTI)
        Child* childPtr = dynamic_cast<Child*>(familyArray[i]);
        if (childPtr != nullptr) {
            cout << "dynamic_cast check: Object successfully identified as Child." << endl;
        }

        // 3. Виклик віртуальної функції Show() за умовою завдання
        cout << "Virtual Show() method call: ";
        familyArray[i]->Show();

        // 4. Виклик дружньої операції виводу <<
        cout << "Friend operator<< output: " << *familyArray[i] << endl;
    }

    // Звільнення динамічно виділеної пам'яті (спрацює віртуальний деструктор)
    for (int i = 0; i < count; ++i) {
        delete familyArray[i];
    }
    delete[] familyArray;

    return 0;
}