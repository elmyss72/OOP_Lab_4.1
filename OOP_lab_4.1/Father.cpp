#include "Father.h"

// Конструктор за замовчуванням викликає сетери
Father::Father() {
    setFirstName("Unknown");
    setLastName("Unknown");
}

// Конструктор ініціалізації викликає сетери
Father::Father(const string& firstName, const string& lastName) {
    setFirstName(firstName);
    setLastName(lastName);
}

// Віртуальний деструктор
Father::~Father() {}

// Сетери
void Father::setFirstName(const string& firstName) {
    this->firstName = firstName.empty() ? "No_FirstName" : firstName;
}

void Father::setLastName(const string& lastName) {
    this->lastName = lastName.empty() ? "No_LastName" : lastName;
}

// Гетери
string Father::getFirstName() const {
    return firstName;
}

string Father::getLastName() const {
    return lastName;
}

// Віртуальна функція виведення імені та прізвища на екран
void Father::Show() const {
    cout << "First Name: " << getFirstName() << ", Last Name: " << getLastName() << endl;
}

// Віртуальний метод форматування для потоку виводу
ostream& Father::Print(ostream& out) const {
    out << "Role: " << getRole()
        << " | Last Name: " << getLastName()
        << " | First Name: " << getFirstName();
    return out;
}

// Віртуальний метод зчитування з потоку вводу (використовує сетери!)
istream& Father::Read(istream& in) {
    string fName, lName;
    cout << "Enter first name: ";
    in >> fName;
    cout << "Enter last name: ";
    in >> lName;

    setFirstName(fName);
    setLastName(lName);
    return in;
}

// Дружня операція виводу
ostream& operator<<(ostream& out, const Father& obj) {
    return obj.Print(out); // Виклик віртуального методу (пізнє зв'язування)
}

// Дружня операція вводу
istream& operator>>(istream& in, Father& obj) {
    return obj.Read(in);   // Виклик віртуального методу з сетерами
}