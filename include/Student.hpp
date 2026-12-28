#pragma once

#include <iosfwd>        // Объявления потоков
#include <string>        // Хранение и обработка строк

class Student {
private:
    unsigned int id = 0;
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string birthDate;

    static bool isValidDate(const std::string& date);

public:
    // Пустая запись для последующего чтения из потока.
    Student() = default;
    Student(unsigned int id, const std::string& lastName,
            const std::string& firstName, const std::string& middleName,
            const std::string& birthDate);

    unsigned int getId() const noexcept;
    const std::string& getLastName() const noexcept;
    const std::string& getFirstName() const noexcept;
    const std::string& getMiddleName() const noexcept;
    const std::string& getBirthDate() const noexcept;
    std::string getFullName() const;

    bool operator<(const Student& other) const;
    bool operator==(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Student& student);
    friend std::istream& operator>>(std::istream& in, Student& student);
};
