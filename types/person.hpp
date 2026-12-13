#pragma once

#include <iostream>
#include <string>
#include <ctime>
#include "../../containers/exceptions/exceptions.hpp"

struct PersonID {
    size_t number_;
    PersonID(size_t number = 0) : number_(number) {}
    bool operator==(const PersonID& other) const {
        return number_ == other.number_;
    }
    bool operator<(const PersonID& other) const {
        return number_ < other.number_;

    }
};

inline std::ostream& operator<<(std::ostream& out, const PersonID& id) {
    return out << id.number_;
}

class Person {
    private:
        PersonID id_;
        std::string first_name_;
        std::string middle_name_;
        std::string last_name_;
        time_t birth_date_;
    public:
        Person() : id_(), first_name_(), middle_name_(), last_name_(), birth_date_(0) {}
        Person(const PersonID& id, const std::string& first_name,
            const std::string& middle_name, const std::string& last_name, time_t birth_date) 
            : id_(id), first_name_(first_name), middle_name_(middle_name), last_name_(last_name), birth_date_(birth_date) {
                if (first_name_.empty()) throw InvalidArgumentError("first name is empty");
                if (last_name_.empty()) throw InvalidArgumentError("last name is empty");
            }
            PersonID GetID() const {
                return id_;
            }
            const std::string& GetFirstName() const {
                return first_name_;
            }
            const std::string& GetMiddleName() const {
                return middle_name_;
            }
            const std::string& GetLastName() const {
                return last_name_;
            }
            time_t GetBirthDate() const {
                return birth_date_;
            }
            int GetAge() const {
                time_t now = std::time(nullptr);
                std::tm birth = *std::localtime(&birth_date_);
                std::tm current = *std::localtime(&now);
                int age = current.tm_year - birth.tm_year;
                if (current.tm_mon < birth.tm_mon ||
                    (current.tm_mon == birth.tm_mon &&
                    current.tm_mday < birth.tm_mday)) {
                    age--;
                }
                return age;
            }
            std::string GetFullName() const {
                if (middle_name_.empty()) return first_name_ + " " + last_name_;
                return first_name_ + " " + middle_name_ + " " + last_name_;
            }
            bool operator==(const Person& other) const {
                return id_ == other.id_;
            }
            bool operator<(const Person& other) const {
                return id_ < other.id_;
            }
};

inline void PrintDate(std::ostream& out, time_t date) {
    const std::tm* parts = std::localtime(&date);
    if (parts == nullptr) {
        out << '?';
        return;
    }
    if (parts->tm_mday < 10) out << '0';
    out << parts->tm_mday << '.';
    if (parts->tm_mon + 1 < 10) out << '0';
    out << parts->tm_mon + 1 << '.' << parts->tm_year + 1900;
}

inline std::ostream& operator<<(std::ostream& out, const Person& person) {
    out << person.GetFullName() << " (" << person.GetID() << ", ";
    PrintDate(out, person.GetBirthDate());
    out << ")";
    return out;
}