#pragma once
#include <iostream>
#include <string>

using namespace std;

// Абстрактний базовий клас "Батько"
class Father {
private:
    string firstName; // Ім'я
    string lastName;  // Прізвище

public:
    // Конструктори (звертаються до сетерів)
    Father();
    Father(const string& firstName, const string& lastName);

    // Віртуальний деструктор для коректного видалення поліморфних об'єктів
    virtual ~Father();

    // Сетери
    void setFirstName(const string& firstName);
    void setLastName(const string& lastName);

    // Гетери
    string getFirstName() const;
    string getLastName() const;

    // Віртуальна функція виведення імені та прізвища на екран (за умовою варіанту)
    virtual void Show() const;

    // Чиста віртуальна функція (робить клас Father абстрактним)
    virtual string getRole() const = 0;

    // Віртуальні допоміжні методи для роботи дружніх операцій вводу/виводу
    virtual ostream& Print(ostream& out) const;
    virtual istream& Read(istream& in);

    // Дружні функції вводу та виводу в базовому класі
    friend ostream& operator<<(ostream& out, const Father& obj);
    friend istream& operator>>(istream& in, Father& obj);
};