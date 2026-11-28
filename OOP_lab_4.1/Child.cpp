#include "Child.h"

// Конструктор за замовчуванням викликає конструктор базового класу та сетер
Child::Child() : Father() {
    setPatronymic("Unknown");
}

// Конструктор ініціалізації викликає конструктор базового класу та сетер
Child::Child(const string& firstName, const string& lastName, const string& patronymic)
    : Father(firstName, lastName) {
    setPatronymic(patronymic);
}

// Віртуальний деструктор
Child::~Child() {}

// Сетер
void Child::setPatronymic(const string& patronymic) {
    this->patronymic = patronymic.empty() ? "No_Patronymic" : patronymic;
}

// Гетер
string Child::getPatronymic() const {
    return patronymic;
}

// Перевизначена віртуальна функція виведення на екран
void Child::Show() const {
    cout << "Child full name: " << getLastName() << " "
        << getFirstName() << " " << getPatronymic() << endl;
}

// Реалізація чистої віртуальної функції
string Child::getRole() const {
    return "Child";
}

// Перевизначений метод виводу в потік
ostream& Child::Print(ostream& out) const {
    // Викликаємо базовий метод Print та додаємо по батькові
    Father::Print(out) << " | Patronymic: " << getPatronymic();
    return out;
}

// Перевизначений метод вводу з потоку (використовує сетери!)
istream& Child::Read(istream& in) {
    // Спочатку зчитуємо ім'я та прізвище через базовий клас
    Father::Read(in);

    string patr;
    cout << "Enter patronymic: ";
    in >> patr;
    setPatronymic(patr); // Запис через сетер

    return in;
}