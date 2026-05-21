#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include "Grade.hpp"

namespace grading {

struct Course {
    std::string name;
    std::string code;
    int credits;

    Course(const std::string& name = "", const std::string& code = "", int credits = 0);
};

class Student {
private:
    std::string name;
    std::string id;

    std::vector<Grade> grades;
    std::vector<Course> courses;

    size_t capacity; // for tests

    static int totalStudentsCreated;
    static int currentStudentCount;

    void ensureCapacity();

public:
    static constexpr double GPA_A = 4.0;
    static constexpr double GPA_B = 3.0;
    static constexpr double GPA_C = 2.0;
    static constexpr double GPA_D = 1.0;
    static constexpr double DEFAULT_CAPACITY = 10;
    // Constructors
    Student();
    Student(const std::string& name, const std::string& idCode, size_t capacity = DEFAULT_CAPACITY);
    Student(const Student& other);
    Student& operator=(const Student& other);
    // Destructor
    ~Student();

    // Getters 
    // Inline
    std::string getName() const { return name; }
    std::string getStudentID() const { return id; }
    int getGradeCount() const { return static_cast<int>(grades.size()); }
    size_t getCapacity() const { return capacity; }
    // Setters
    // Inline
    void setName(const std::string& name) { this->name = name; }
    void setStudentID(const std::string& idCode) { this->id = idCode; }

    // Add grades
    void addGrade(const Grade& grade, const Course& course);
    void addGrade(const Grade& grade, const std::string& courseName);

    // Remove grade
    void removeGrade(int index);

    // operator[]
    Grade& operator[](int index);
    const Grade& operator[](int index) const;

    Grade& operator[](const std::string& courseName);
    const Grade& operator[](const std::string& courseName) const;

    // operator()
    double operator()() const;
    double operator()(int num) const;
    double operator()(int start, int end) const;
    double operator()(int index, double weight) const;

    // Arithmetic
    Student operator+(double val) const;
    Student operator*(double val) const;

    Student& operator+=(double val);
    Student& operator*=(double val);

    // Comparison (by GPA)
    bool operator==(const Student& other) const;
    bool operator!=(const Student& other) const;
    bool operator<(const Student& other) const;
    bool operator>(const Student& other) const;

    // Calculations
    double calculateAverage() const;
    double calculateGPA() const;

    int countPassingGrades() const;

    const Grade& getHighestGrade() const;
    const Grade& getLowestGrade() const;

    void printGrades() const;

    // Stream
    friend std::ostream& operator<<(std::ostream& ost, const Student& student);

    // Friend functions
    friend bool compareByAverage(const Student& student1, const Student& student2);
    friend bool haveSameGPA(const Student& student1, const Student& student2);

    // Static
    static int getTotalStudentsCreated();
    static int getCurrentStudentCount();
};

} // namespace grading

#endif