#ifndef GRADE_HPP
#define GRADE_HPP

#include <string>
#include <iostream>

namespace grading {

class Grade {
private:
    double score;
    static int totalGradesCreated;
    static constexpr double PASSING_GRADE = 60.0;

    void clamp(); // keep score in [0,100]

public:
    static constexpr double A_SCORE = 90.0;
    static constexpr double B_SCORE = 80.0;
    static constexpr double C_SCORE = 70.0;
    static constexpr double D_SCORE = 60.0;
    // Constructors
    Grade();
    Grade(double score);
    Grade(const Grade& other);
    // copy assignment operator 
    Grade& operator=(const Grade& other);

    // Destructor
    ~Grade(){};

    // Getters / setters
    double getScore() const;
    void setScore(double score);

    // Other methods
    bool isPassing() const;
    std::string getLetterGrade() const;

    // Static
    static int getTotalGradesCreated();
    static double getPassingGrade();

    // Arithmetic operators
    Grade operator+(double val) const;
    Grade operator-(double val) const;
    Grade operator*(double val) const;
    Grade operator/(double val) const;

    Grade operator+(const Grade& other) const;
    Grade operator-(const Grade& other) const;

    Grade& operator+=(double val);
    Grade& operator+=(const Grade& other);
    Grade& operator-=(double val);
    Grade& operator*=(double val);

    // Increment / decrement
    Grade& operator++();    // prefix
    Grade operator++(int);  // postfix
    Grade& operator--();
    Grade operator--(int);

    // Comparison
    bool operator==(const Grade& other) const;
    bool operator!=(const Grade& other) const;
    bool operator<(const Grade& other) const;
    bool operator>(const Grade& other) const;
    bool operator<=(const Grade& other) const;
    bool operator>=(const Grade& other) const;

    // Explicit conversions
    explicit operator int() const;
    explicit operator double() const;
    explicit operator std::string() const;

    // Stream
    friend std::ostream& operator<<(std::ostream& ost, const Grade& grade);
};

// Non-member operators
Grade operator+(double val, const Grade& grade);
Grade operator*(double val, const Grade& grade);

} // namespace grading

#endif