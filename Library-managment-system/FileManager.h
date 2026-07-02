/**
 * ============================================================================
 * File:        FileManager.h
 * Description: Declaration of the FileManager class, which is responsible
 *              for all permanent-storage operations (read/write/update/
 *              delete) on the student records file.
 * ============================================================================
 */

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include "Student.h"

class FileManager
{
private:
    std::string fileName; // Path to the data file used for persistence

public:
    // Constructor takes the name/path of the file to operate on.
    explicit FileManager(const std::string &fileName = "students.txt");

    // Reads every student record from the data file into a vector.
    // Returns an empty vector if the file does not exist yet.
    std::vector<Student> loadAllStudents() const;

    // Overwrites the data file with the given list of students.
    // Used internally after add/update/delete operations.
    bool saveAllStudents(const std::vector<Student> &students) const;

    // Appends a single new student record to the data file.
    bool appendStudent(const Student &student) const;

    // Checks whether a student with the given ID already exists.
    bool isDuplicateId(int studentId) const;

    // Finds a student by ID. Returns true and fills outStudent if found.
    bool findStudentById(int studentId, Student &outStudent) const;

    // Finds all students whose name contains the given (case-insensitive)
    // search text. Returns the matching records.
    std::vector<Student> findStudentsByName(const std::string &nameQuery) const;

    // Updates an existing student record (matched by ID) with new data.
    bool updateStudent(const Student &updatedStudent) const;

    // Deletes a student record by ID.
    bool deleteStudent(int studentId) const;

    // Returns the total number of student records currently stored.
    int countStudents() const;
};

#endif // FILE_MANAGER_H
