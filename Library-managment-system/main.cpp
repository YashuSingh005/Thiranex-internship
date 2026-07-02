/**
 * ============================================================================
 * File:        main.cpp
 * Description: Entry point of the Student Management System. Displays the
 *              main menu, collects user input, validates it, and delegates
 *              persistence work to the FileManager class.
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <regex>
#include <cctype>
#include "Student.h"
#include "FileManager.h"

// ---------------------------------------------------------------------------
// Forward declarations of menu handler functions
// ---------------------------------------------------------------------------

void displayMenu();
void handleAddStudent(FileManager &fileManager);
void handleDisplayStudents(FileManager &fileManager);
void handleSearchStudent(FileManager &fileManager);
void handleUpdateStudent(FileManager &fileManager);
void handleDeleteStudent(FileManager &fileManager);

// ---------------------------------------------------------------------------
// Forward declarations of input helper / validation functions
// ---------------------------------------------------------------------------

int         readMenuChoice();
int         readIntInRange(const std::string &prompt, int minValue, int maxValue);
std::string readNonEmptyLine(const std::string &prompt);
std::string readValidGender(const std::string &prompt);
std::string readValidEmail(const std::string &prompt);
std::string readValidPhone(const std::string &prompt);
void        clearInputBuffer();
bool        isValidEmailFormat(const std::string &email);
bool        isValidPhoneFormat(const std::string &phone);

// ---------------------------------------------------------------------------
// main()
// ---------------------------------------------------------------------------

int main()
{
    FileManager fileManager("students.txt");
    bool running = true;

    std::cout << "Welcome to the Student Management System!" << std::endl;

    while (running)
    {
        displayMenu();
        int choice = readMenuChoice();

        switch (choice)
        {
            case 1:
                handleAddStudent(fileManager);
                break;
            case 2:
                handleDisplayStudents(fileManager);
                break;
            case 3:
                handleSearchStudent(fileManager);
                break;
            case 4:
                handleUpdateStudent(fileManager);
                break;
            case 5:
                handleDeleteStudent(fileManager);
                break;
            case 6:
                std::cout << "\nThank you for using the Student Management System. Goodbye!" << std::endl;
                running = false;
                break;
            default:
                // readMenuChoice() already guarantees a value in [1,6],
                // so this branch should never actually execute.
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Menu display
// ---------------------------------------------------------------------------

void displayMenu()
{
    std::cout << "\n====================================" << std::endl;
    std::cout << "     STUDENT MANAGEMENT SYSTEM" << std::endl;
    std::cout << "====================================" << std::endl;
    std::cout << "1. Add Student"      << std::endl;
    std::cout << "2. Display Students" << std::endl;
    std::cout << "3. Search Student"   << std::endl;
    std::cout << "4. Update Student"   << std::endl;
    std::cout << "5. Delete Student"   << std::endl;
    std::cout << "6. Exit"             << std::endl;
    std::cout << "====================================" << std::endl;
}

// ---------------------------------------------------------------------------
// Feature 1: Add Student
// ---------------------------------------------------------------------------

void handleAddStudent(FileManager &fileManager)
{
    std::cout << "\n--- Add New Student ---" << std::endl;

    // Student ID (validated for positivity and duplication)
    int studentId = 0;
    while (true)
    {
        studentId = readIntInRange("Enter Student ID: ", 1, std::numeric_limits<int>::max());

        if (fileManager.isDuplicateId(studentId))
        {
            std::cout << "Error: A student with ID " << studentId
                       << " already exists. Please enter a different ID." << std::endl;
            continue;
        }
        break;
    }

    std::string fullName  = readNonEmptyLine("Enter Full Name: ");
    int age                = readIntInRange("Enter Age (1-120): ", 1, 120);
    std::string gender    = readValidGender("Enter Gender (M/F/O): ");
    std::string course    = readNonEmptyLine("Enter Course: ");
    std::string department = readNonEmptyLine("Enter Department: ");
    int semester            = readIntInRange("Enter Semester (1-12): ", 1, 12);
    std::string phone      = readValidPhone("Enter Phone Number (10 digits): ");
    std::string email      = readValidEmail("Enter Email: ");
    std::string address    = readNonEmptyLine("Enter Address: ");

    Student newStudent(studentId, fullName, age, gender, course, department,
                        semester, phone, email, address);

    if (fileManager.appendStudent(newStudent))
    {
        std::cout << "\nStudent added and saved successfully!" << std::endl;
    }
    else
    {
        std::cout << "\nError: Failed to save student to file." << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Feature 2: Display All Students
// ---------------------------------------------------------------------------

void handleDisplayStudents(FileManager &fileManager)
{
    std::cout << "\n--- All Students ---" << std::endl;

    std::vector<Student> students = fileManager.loadAllStudents();

    if (students.empty())
    {
        std::cout << "No student records found." << std::endl;
        return;
    }

    Student::printTableHeader();
    for (const auto &student : students)
    {
        student.printRow();
    }
    Student::printTableFooter();

    std::cout << "Total Students: " << students.size() << std::endl;
}

// ---------------------------------------------------------------------------
// Feature 3: Search Student
// ---------------------------------------------------------------------------

void handleSearchStudent(FileManager &fileManager)
{
    std::cout << "\n--- Search Student ---" << std::endl;
    std::cout << "1. Search by Student ID" << std::endl;
    std::cout << "2. Search by Student Name" << std::endl;

    int searchOption = readIntInRange("Enter your choice: ", 1, 2);

    if (searchOption == 1)
    {
        int studentId = readIntInRange("Enter Student ID to search: ", 1, std::numeric_limits<int>::max());
        Student result;

        if (fileManager.findStudentById(studentId, result))
        {
            std::cout << "\nStudent found:" << std::endl;
            result.printDetails();
        }
        else
        {
            std::cout << "\nNo student found with ID " << studentId << "." << std::endl;
        }
    }
    else // searchOption == 2
    {
        std::string nameQuery = readNonEmptyLine("Enter Student Name to search: ");
        std::vector<Student> results = fileManager.findStudentsByName(nameQuery);

        if (results.empty())
        {
            std::cout << "\nNo student found matching name \"" << nameQuery << "\"." << std::endl;
        }
        else
        {
            std::cout << "\nFound " << results.size() << " matching student(s):" << std::endl;
            for (const auto &student : results)
            {
                student.printDetails();
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Feature 4: Update Student
// ---------------------------------------------------------------------------

void handleUpdateStudent(FileManager &fileManager)
{
    std::cout << "\n--- Update Student ---" << std::endl;

    int studentId = readIntInRange("Enter Student ID to update: ", 1, std::numeric_limits<int>::max());
    Student existingStudent;

    if (!fileManager.findStudentById(studentId, existingStudent))
    {
        std::cout << "\nNo student found with ID " << studentId << "." << std::endl;
        return;
    }

    std::cout << "\nCurrent details:" << std::endl;
    existingStudent.printDetails();

    std::cout << "\nEnter new details below (Student ID cannot be changed):" << std::endl;

    std::string fullName   = readNonEmptyLine("Enter Full Name: ");
    int age                 = readIntInRange("Enter Age (1-120): ", 1, 120);
    std::string gender     = readValidGender("Enter Gender (M/F/O): ");
    std::string course     = readNonEmptyLine("Enter Course: ");
    std::string department = readNonEmptyLine("Enter Department: ");
    int semester             = readIntInRange("Enter Semester (1-12): ", 1, 12);
    std::string phone       = readValidPhone("Enter Phone Number (10 digits): ");
    std::string email       = readValidEmail("Enter Email: ");
    std::string address     = readNonEmptyLine("Enter Address: ");

    Student updatedStudent(studentId, fullName, age, gender, course, department,
                            semester, phone, email, address);

    if (fileManager.updateStudent(updatedStudent))
    {
        std::cout << "\nStudent record updated successfully!" << std::endl;
    }
    else
    {
        std::cout << "\nError: Failed to update student record." << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Feature 5: Delete Student
// ---------------------------------------------------------------------------

void handleDeleteStudent(FileManager &fileManager)
{
    std::cout << "\n--- Delete Student ---" << std::endl;

    int studentId = readIntInRange("Enter Student ID to delete: ", 1, std::numeric_limits<int>::max());
    Student existingStudent;

    if (!fileManager.findStudentById(studentId, existingStudent))
    {
        std::cout << "\nNo student found with ID " << studentId << "." << std::endl;
        return;
    }

    std::cout << "\nStudent to be deleted:" << std::endl;
    existingStudent.printDetails();

    std::cout << "Are you sure you want to delete this student? (y/n): ";
    std::string confirmation;
    std::getline(std::cin, confirmation);

    if (!confirmation.empty() && (confirmation[0] == 'y' || confirmation[0] == 'Y'))
    {
        if (fileManager.deleteStudent(studentId))
        {
            std::cout << "\nStudent record deleted successfully!" << std::endl;
        }
        else
        {
            std::cout << "\nError: Failed to delete student record." << std::endl;
        }
    }
    else
    {
        std::cout << "\nDeletion cancelled." << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Input helper: clears leftover characters/newlines from cin's buffer
// ---------------------------------------------------------------------------

void clearInputBuffer()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ---------------------------------------------------------------------------
// Input helper: reads and validates the main menu choice (1-6)
// ---------------------------------------------------------------------------

int readMenuChoice()
{
    return readIntInRange("Enter your choice (1-6): ", 1, 6);
}

// ---------------------------------------------------------------------------
// Input helper: reads an integer within [minValue, maxValue], re-prompting
// on invalid (non-numeric or out-of-range) input.
// ---------------------------------------------------------------------------

int readIntInRange(const std::string &prompt, int minValue, int maxValue)
{
    int value = 0;

    while (true)
    {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail())
        {
            std::cout << "Invalid input. Please enter a whole number." << std::endl;
            clearInputBuffer();
            continue;
        }

        clearInputBuffer(); // Remove trailing newline so getline() works later

        if (value < minValue || value > maxValue)
        {
            std::cout << "Invalid input. Please enter a value between "
                       << minValue << " and " << maxValue << "." << std::endl;
            continue;
        }

        return value;
    }
}

// ---------------------------------------------------------------------------
// Input helper: reads a non-empty line of text, re-prompting if blank.
// ---------------------------------------------------------------------------

std::string readNonEmptyLine(const std::string &prompt)
{
    std::string line;

    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, line);

        // Trim leading/trailing whitespace
        size_t start = line.find_first_not_of(" \t");
        size_t end   = line.find_last_not_of(" \t");

        if (start == std::string::npos)
        {
            std::cout << "Invalid input. This field cannot be empty." << std::endl;
            continue;
        }

        line = line.substr(start, end - start + 1);
        return line;
    }
}

// ---------------------------------------------------------------------------
// Input helper: reads and validates gender (M, F, or O)
// ---------------------------------------------------------------------------

std::string readValidGender(const std::string &prompt)
{
    std::string gender;

    while (true)
    {
        gender = readNonEmptyLine(prompt);

        // Normalize to uppercase for validation/storage consistency
        for (auto &ch : gender)
        {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }

        if (gender == "M" || gender == "F" || gender == "O")
        {
            return gender;
        }

        std::cout << "Invalid input. Please enter M, F, or O." << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Input helper: reads and validates an email address (basic format check)
// ---------------------------------------------------------------------------

bool isValidEmailFormat(const std::string &email)
{
    // Basic pattern: something@something.something
    static const std::regex emailPattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    return std::regex_match(email, emailPattern);
}

std::string readValidEmail(const std::string &prompt)
{
    std::string email;

    while (true)
    {
        email = readNonEmptyLine(prompt);

        if (isValidEmailFormat(email))
        {
            return email;
        }

        std::cout << "Invalid email format. Example: name@example.com" << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Input helper: reads and validates a phone number (exactly 10 digits)
// ---------------------------------------------------------------------------

bool isValidPhoneFormat(const std::string &phone)
{
    static const std::regex phonePattern(R"(^[0-9]{10}$)");
    return std::regex_match(phone, phonePattern);
}

std::string readValidPhone(const std::string &prompt)
{
    std::string phone;

    while (true)
    {
        phone = readNonEmptyLine(prompt);

        if (isValidPhoneFormat(phone))
        {
            return phone;
        }

        std::cout << "Invalid phone number. Please enter exactly 10 digits." << std::endl;
    }
}
