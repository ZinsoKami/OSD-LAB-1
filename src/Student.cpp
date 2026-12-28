#include "Student.hpp"

#include <charconv>      // Разбор идентификатора студента
#include <istream>       // Чтение записи студента
#include <ostream>       // Вывод в поток
#include <sstream>       // Разбор полей записи
#include <stdexcept>     // Исключения при ошибках

Student::Student(unsigned int id, const std::string& lastName,
                 const std::string& firstName, const std::string& middleName,
                 const std::string& birthDate)
    : id(id), lastName(lastName), firstName(firstName),
      middleName(middleName), birthDate(birthDate) {
    if (lastName.empty() || firstName.empty()) {
        throw std::invalid_argument("Last name and first name are required");
    }
    // Разделители записи студента, дерева и множества.
    const char* reserved = ";,{} \t\r\n\v\f";
    if (lastName.find_first_of(reserved) != std::string::npos ||
        firstName.find_first_of(reserved) != std::string::npos ||
        middleName.find_first_of(reserved) != std::string::npos) {
        throw std::invalid_argument("Unexpected separator in student name");
    }
    if (!isValidDate(birthDate)) {
        throw std::invalid_argument("Invalid birth date, expected DD.MM.YYYY");
    }
}

bool Student::isValidDate(const std::string& date) {
    if (date.size() != 10 || date[2] != '.' || date[5] != '.') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }

    int day = std::stoi(date.substr(0, 2));
    int month = std::stoi(date.substr(3, 2));
    int year = std::stoi(date.substr(6, 4));
    if (year == 0 || month < 1 || month > 12) return false;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    if (leap) days[1] = 29;
    return day >= 1 && day <= days[month - 1];
}

unsigned int Student::getId() const noexcept {
    return id;
}

const std::string& Student::getLastName() const noexcept {
    return lastName;
}

const std::string& Student::getFirstName() const noexcept {
    return firstName;
}

const std::string& Student::getMiddleName() const noexcept {
    return middleName;
}

const std::string& Student::getBirthDate() const noexcept {
    return birthDate;
}

std::string Student::getFullName() const {
    std::string name = lastName + " " + firstName;
    if (!middleName.empty()) name += " " + middleName;
    return name;
}

bool Student::operator<(const Student& other) const {
    if (lastName != other.lastName) return lastName < other.lastName;
    if (firstName != other.firstName) return firstName < other.firstName;
    if (middleName != other.middleName) return middleName < other.middleName;
    return id < other.id;
}

// Дата рождения не входит в ключ студента.
bool Student::operator==(const Student& other) const {
    return lastName == other.lastName && firstName == other.firstName &&
           middleName == other.middleName && id == other.id;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    return out << std::to_string(student.id) << ';'
               << student.lastName << ';' << student.firstName << ';'
               << student.middleName << ';' << student.birthDate;
}

std::istream& operator>>(std::istream& in, Student& student) {
    std::string record;
    if (!(in >> record)) return in;

    std::istringstream fields(record);
    std::string idText, lastName, firstName, middleName, birthDate;
    if (!std::getline(fields, idText, ';') ||
        !std::getline(fields, lastName, ';') ||
        !std::getline(fields, firstName, ';') ||
        !std::getline(fields, middleName, ';') ||
        !std::getline(fields, birthDate)) {
        in.setstate(std::ios::failbit);
        return in;
    }

    unsigned int id;
    const char* end = idText.data() + idText.size();
    auto parsed = std::from_chars(idText.data(), end, id);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        in.setstate(std::ios::failbit);
        return in;
    }

    try {
        student = Student(id, lastName, firstName, middleName, birthDate);
    } catch (const std::invalid_argument&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}
