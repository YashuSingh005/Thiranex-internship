/**
 * ============================================================================
 * File:        Student.cpp
 * Description: Implementation of the Student class declared in Student.h
 * ============================================================================
 */

#include "Student.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>

// ---------------------------------------------------------------------------
// Constructors
// ---------------------------------------------------------------------------

Student::Student()
    : studentId(0), fullName(""), age(0), gender(""), course(""),
      department(""), semester(0), phoneNumber(""), email(""), address("")
{
    // Default constructor leaves all fields empty/zeroed.
}

Student::Student(int studentId,
                  const std::string &fullName,
                  int age,
                  const std::string &gender,
                  const std::string &course,
                  const std::string &department,
                  int semester,
                  const std::string &phoneNumber,
                  const std::string &email,
                  const std::string &address)
    : studentId(studentId), fullName(fullName), age(age), gender(gender),
      course(course), department(department), semester(semester),
      phoneNumber(phoneNumber), email(email), address(address)
{
}

// ---------------------------------------------------------------------------
// Getters
// ---------------------------------------------------------------------------

int         Student::getStudentId()   const { return studentId; }
std::string Student::getFullName()    const { return fullName; }
int         Student::getAge()         const { return age; }
std::string Student::getGender()      const { return gender; }
std::string Student::getCourse()      const { return course; }
std::string Student::getDepartment()  const { return department; }
int         Student::getSemester()    const { return semester; }
std::string Student::getPhoneNumber() const { return phoneNumber; }
std::string Student::getEmail()       const { return email; }
std::string Student::getAddress()     const { return address; }

// ---------------------------------------------------------------------------
// Setters
// ---------------------------------------------------------------------------

void Student::setFullName(const std::string &fullName)       { this->fullName = fullName; }
void Student::setAge(int age)                                 { this->age = age; }
void Student::setGender(const std::string &gender)             { this->gender = gender; }
void Student::setCourse(const std::string &course)             { this->course = course; }
void Student::setDepartment(const std::string &department)     { this->department = department; }
void Student::setSemester(int semester)                        { this->semester = semester; }
void Student::setPhoneNumber(const std::string &phoneNumber)   { this->phoneNumber = phoneNumber; }
void Student::setEmail(const std::string &email)               { this->email = email; }
void Student::setAddress(const std::string &address)           { this->address = address; }

// ---------------------------------------------------------------------------
// Utility functions
// ---------------------------------------------------------------------------

// Serializes this student into one line of pipe-delimited text.
std::string Student::toFileString() const
{
    std::ostringstream oss;
    oss << studentId       << FIELD_DELIMITER
        << fullName        << FIELD_DELIMITER
        << age              << FIELD_DELIMITER
        << gender          << FIELD_DELIMITER
        << course          << FIELD_DELIMITER
        << department      << FIELD_DELIMITER
        << semester         << FIELD_DELIMITER
        << phoneNumber     << FIELD_DELIMITER
        << email           << FIELD_DELIMITER
        << address;
    return oss.str();
}

// Splits a delimited line into its component fields and rebuilds a Student.
bool Student::fromFileString(const std::string &line, Student &outStudent)
{
    if (line.empty())
    {
        return false;
    }

    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, FIELD_DELIMITER))
    {
        fields.push_back(token);
    }

    // We expect exactly 10 fields for a valid student record.
    if (fields.size() != 10)
    {
        return false;
    }

    try
    {
        int id            = std::stoi(fields[0]);
        std::string name  = fields[1];
        int age           = std::stoi(fields[2]);
        std::string gender = fields[3];
        std::string course = fields[4];
        std::string dept   = fields[5];
        int semester       = std::stoi(fields[6]);
        std::string phone  = fields[7];
        std::string email  = fields[8];
        std::string addr   = fields[9];

        outStudent = Student(id, name, age, gender, course, dept,
                              semester, phone, email, addr);
    }
    catch (const std::exception &)
    {
        // stoi throws if the numeric fields are corrupted.
        return false;
    }

    return true;
}

// Prints the header of the formatted student table.
void Student::printTableHeader()
{
    std::cout << std::string(110, '-') << std::endl;
    std::cout << std::left
               << std::setw(6)  << "ID"
               << std::setw(20) << "Name"
               << std::setw(5)  << "Age"
               << std::setw(8)  << "Gender"
               << std::setw(15) << "Course"
               << std::setw(15) << "Department"
               << std::setw(5)  << "Sem"
               << std::setw(14) << "Phone"
               << std::setw(22) << "Email"
               << std::endl;
    std::cout << std::string(110, '-') << std::endl;
}

// Prints the closing border of the formatted student table.
void Student::printTableFooter()
{
    std::cout << std::string(110, '-') << std::endl;
}

// Prints a single row of the formatted student table.
void Student::printRow() const
{
    std::cout << std::left
               << std::setw(6)  << studentId
               << std::setw(20) << fullName
               << std::setw(5)  << age
               << std::setw(8)  << gender
               << std::setw(15) << course
               << std::setw(15) << department
               << std::setw(5)  << semester
               << std::setw(14) << phoneNumber
               << std::setw(22) << email
               << std::endl;
}

// Prints every field of this student in a detailed, labeled format.
void Student::printDetails() const
{
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Student ID     : " << studentId   << std::endl;
    std::cout << "Full Name      : " << fullName    << std::endl;
    std::cout << "Age            : " << age         << std::endl;
    std::cout << "Gender         : " << gender      << std::endl;
    std::cout << "Course         : " << course      << std::endl;
    std::cout << "Department     : " << department  << std::endl;
    std::cout << "Semester       : " << semester    << std::endl;
    std::cout << "Phone Number   : " << phoneNumber << std::endl;
    std::cout << "Email          : " << email       << std::endl;
    std::cout << "Address        : " << address     << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}
