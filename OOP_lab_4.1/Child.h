#pragma once
#include "Father.h"

// Похідний клас "Дитина"
class Child : public Father {
private:
    string patronymic; // По батькові

public:
    // Конструктори (звертаються до сетерів)
    Child();
    Child(const string& firstName, const string& lastName, const string& patronymic);

    // Віртуальний деструктор
    virtual ~Child() override;

    // Сетер та гетер для поля patronymic
    void setPatronymic(const string& patronymic);
    string getPatronymic() const;

    // Перевизначення віртуальної функції виведення на екран
    virtual void Show() const override;

    // Реалізація чистої віртуальної функції базового класу
    virtual string getRole() const override;

    // Перевизначення методів вводу/виводу для коректної роботи дружніх функцій
    virtual ostream& Print(ostream& out) const override;
    virtual istream& Read(istream& in) override;
};