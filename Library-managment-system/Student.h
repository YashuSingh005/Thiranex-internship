/**
 * ============================================================================
 * File:        Student.h
 * Description: Declaration of the Student class. Represents a single student
 *              record along with getters, setters, and helper functions used
 *              for file serialization and console display.
 * ============================================================================
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <string>

// Delimiter used to separate fields when a Student record is written to
// or read from the data file. Using a rarely-typed character avoids
// collisions with normal student data (names, addresses, etc.).
const char FIELD_DELIMITER = '|';

class Student
{
private:
    int         studentId;
    std::string fullName;
    int         age;
    std::string gender;
    std::string course;
    std::string department;
    int         semester;
    std::string phoneNumber;
    std::string email;
    std::string address;

public:
    // ---------------------------------------------------------------
    // Constructors
    // ---------------------------------------------------------------
    Student(); // Default constructor

    Student(int studentId,
            const std::string &fullName,
            int age,
            const std::string &gender,
            const std::string &course,
            const std::string &department,
            int semester,
            const std::string &phoneNumber,
            const std::string &email,
            const std::string &address);

    // ---------------------------------------------------------------
    // Getters
    // ---------------------------------------------------------------
    int         getStudentId()   const;
    std::string getFullName()    const;
    int         getAge()         const;
    std::string getGender()      const;
    std::string getCourse()      const;
    std::string getDepartment()  const;
    int         getSemester()    const;
    std::string getPhoneNumber() const;
    std::string getEmail()       const;
    std::string getAddress()     const;

    // ---------------------------------------------------------------
    // Setters
    // (No setter for studentId -> IDs are immutable once created)
    // ---------------------------------------------------------------
    void setFullName(const std::string &fullName);
    void setAge(int age);
    void setGender(const std::string &gender);
    void setCourse(const std::string &course);
    void setDepartment(const std::string &department);
    void setSemester(int semester);
    void setPhoneNumber(const std::string &phoneNumber);
    void setEmail(const std::string &email);
    void setAddress(const std::string &address);

    // ---------------------------------------------------------------
    // Utility functions
    // ---------------------------------------------------------------

    // Converts the Student object into a single delimited line of text
    // suitable for writing to the data file.
    std::string toFileString() const;

    // Builds a Student object from a delimited line of text that was
    // read from the data file. Returns true on success.
    static bool fromFileString(const std::string &line, Student &outStudent);

    // Prints a single formatted table row representing this student.
    void printRow() const;

    // Prints the full detailed record (used by Search/Update/View).
    void printDetails() const;

    // Prints the header row for the formatted student table.
    static void printTableHeader();

    // Prints the closing border line for the formatted student table.
    static void printTableFooter();
};

#endif // STUDENT_H
