/**
 * ============================================================================
 * File:        FileManager.cpp
 * Description: Implementation of the FileManager class declared in
 *              FileManager.h. Handles all reading from and writing to the
 *              students.txt data file so that records persist between runs.
 * ============================================================================
 */

#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <algorithm>

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------

FileManager::FileManager(const std::string &fileName) : fileName(fileName)
{
    // Make sure the data file exists so that later ifstream/ofstream calls
    // do not fail simply because the file has never been created.
    std::ifstream checkFile(this->fileName);
    if (!checkFile.good())
    {
        std::ofstream createFile(this->fileName);
        createFile.close();
    }
    checkFile.close();
}

// ---------------------------------------------------------------------------
// Core read operation
// ---------------------------------------------------------------------------

std::vector<Student> FileManager::loadAllStudents() const
{
    std::vector<Student> students;
    std::ifstream inFile(fileName);

    if (!inFile.is_open())
    {
        // File could not be opened (should not normally happen since the
        // constructor creates it). Return an empty list gracefully.
        return students;
    }

    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty())
        {
            continue; // Skip blank lines
        }

        Student student;
        if (Student::fromFileString(line, student))
        {
            students.push_back(student);
        }
        // Corrupted lines are silently skipped so one bad line doesn't
        // crash the whole application.
    }

    inFile.close();
    return students;
}

// ---------------------------------------------------------------------------
// Core write operation
// ---------------------------------------------------------------------------

bool FileManager::saveAllStudents(const std::vector<Student> &students) const
{
    // Truncate the file and rewrite it completely. This is the simplest
    // reliable way to keep a text file in sync after updates/deletes.
    std::ofstream outFile(fileName, std::ios::trunc);

    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file for writing: " << fileName << std::endl;
        return false;
    }

    for (const auto &student : students)
    {
        outFile << student.toFileString() << std::endl;
    }

    outFile.close();
    return true;
}

// ---------------------------------------------------------------------------
// Add
// ---------------------------------------------------------------------------

bool FileManager::appendStudent(const Student &student) const
{
    std::ofstream outFile(fileName, std::ios::app);

    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file for appending: " << fileName << std::endl;
        return false;
    }

    outFile << student.toFileString() << std::endl;
    outFile.close();
    return true;
}

// ---------------------------------------------------------------------------
// Duplicate check
// ---------------------------------------------------------------------------

bool FileManager::isDuplicateId(int studentId) const
{
    std::vector<Student> students = loadAllStudents();
    for (const auto &student : students)
    {
        if (student.getStudentId() == studentId)
        {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Search by ID
// ---------------------------------------------------------------------------

bool FileManager::findStudentById(int studentId, Student &outStudent) const
{
    std::vector<Student> students = loadAllStudents();
    for (const auto &student : students)
    {
        if (student.getStudentId() == studentId)
        {
            outStudent = student;
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Search by name (case-insensitive substring match)
// ---------------------------------------------------------------------------

static std::string toLowerCase(const std::string &text)
{
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(),
                    [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::vector<Student> FileManager::findStudentsByName(const std::string &nameQuery) const
{
    std::vector<Student> matches;
    std::vector<Student> students = loadAllStudents();
    std::string lowerQuery = toLowerCase(nameQuery);

    for (const auto &student : students)
    {
        std::string lowerName = toLowerCase(student.getFullName());
        if (lowerName.find(lowerQuery) != std::string::npos)
        {
            matches.push_back(student);
        }
    }
    return matches;
}

// ---------------------------------------------------------------------------
// Update
// ---------------------------------------------------------------------------

bool FileManager::updateStudent(const Student &updatedStudent) const
{
    std::vector<Student> students = loadAllStudents();
    bool found = false;

    for (auto &student : students)
    {
        if (student.getStudentId() == updatedStudent.getStudentId())
        {
            student = updatedStudent;
            found = true;
            break;
        }
    }

    if (!found)
    {
        return false;
    }

    return saveAllStudents(students);
}

// ---------------------------------------------------------------------------
// Delete
// ---------------------------------------------------------------------------

bool FileManager::deleteStudent(int studentId) const
{
    std::vector<Student> students = loadAllStudents();
    size_t originalSize = students.size();

    students.erase(
        std::remove_if(students.begin(), students.end(),
                        [studentId](const Student &s) { return s.getStudentId() == studentId; }),
        students.end());

    if (students.size() == originalSize)
    {
        return false; // Nothing was removed -> ID not found
    }

    return saveAllStudents(students);
}

// ---------------------------------------------------------------------------
// Count
// ---------------------------------------------------------------------------

int FileManager::countStudents() const
{
    return static_cast<int>(loadAllStudents().size());
}
