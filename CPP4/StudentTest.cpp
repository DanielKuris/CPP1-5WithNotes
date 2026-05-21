#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Student.hpp"
#include "Grade.hpp"

using namespace grading;

// ===== EDGE CASES: EMPTY STUDENT =====
TEST_CASE("Empty student behavior") {
    Student s("Empty", "E001");

    CHECK(s.getGradeCount() == 0);
    CHECK(s.calculateAverage() == 0.0);
    CHECK(s.calculateGPA() == 0.0);
    CHECK(s.countPassingGrades() == 0);
}

// ===== EDGE: SINGLE GRADE =====
TEST_CASE("Single grade behavior") {
    Student s("Single", "S001");
    s.addGrade(Grade(88.0), "OnlyCourse");

    CHECK(s() == doctest::Approx(88.0));
    CHECK(s(1) == doctest::Approx(88.0));
    CHECK(s.getHighestGrade().getScore() == 88.0);
    CHECK(s.getLowestGrade().getScore() == 88.0);
}

// ===== INVALID INDEX ACCESS =====
TEST_CASE("Invalid index access throws") {
    Student s("IndexTest", "I001");
    s.addGrade(Grade(80.0), "C1");

    CHECK_THROWS_AS(s[-1], std::out_of_range);
    CHECK_THROWS_AS(s[5], std::out_of_range);
}

// ===== INVALID COURSE NAME =====
TEST_CASE("Invalid course name throws") {
    Student s("CourseTest", "C001");
    s.addGrade(Grade(85.0), "Math");

    CHECK_THROWS_AS(s["Physics"], std::out_of_range);
}

// ===== RANGE OPERATOR INVALID =====
TEST_CASE("Invalid range in operator() throws") {
    Student s("RangeTest", "R001");
    s.addGrade(Grade(80.0), "C1");
    s.addGrade(Grade(90.0), "C2");

    CHECK_THROWS(s(2, 1));
    CHECK_THROWS(s(-1, 1));
    CHECK_THROWS(s(0, 5));
}

// ===== WEIGHTED EDGE =====
TEST_CASE("Weighted average extreme weight") {
    Student s("WeightTest", "W001");
    s.addGrade(Grade(50.0), "C1");
    s.addGrade(Grade(100.0), "C2");

    double result = s(0, 100.0); // huge weight
    CHECK(result < 60.0); // dominated by first grade
}

// ===== REMOVE FIRST / LAST =====
TEST_CASE("Remove first and last grade") {
    Student s("RemoveTest", "RM1");
    s.addGrade(Grade(70.0), "C1");
    s.addGrade(Grade(80.0), "C2");
    s.addGrade(Grade(90.0), "C3");

    s.removeGrade(0); // remove first
    CHECK(s[0].getScore() == 80.0);

    s.removeGrade(1); // remove last
    CHECK(s.getGradeCount() == 1);
}

// ===== CAPACITY MULTIPLE RESIZE =====
TEST_CASE("Multiple resizes") {
    Student s("ResizeTest", "RS1", 1);

    for (int i = 0; i < 10; i++) {
        s.addGrade(Grade(70 + i), "C" + std::to_string(i));
    }

    CHECK(s.getCapacity() >= 10);
    CHECK(s.getGradeCount() == 10);
}

// ===== GPA ALL FAIL =====
TEST_CASE("GPA all failing") {
    Student s("FailTest", "F001");

    s.addGrade(Grade(10.0), "C1");
    s.addGrade(Grade(20.0), "C2");

    CHECK(s.calculateGPA() == 0.0);
}

// ===== GPA ALL PERFECT =====
TEST_CASE("GPA perfect scores") {
    Student s("Perfect", "P001");

    s.addGrade(Grade(100.0), "C1");
    s.addGrade(Grade(100.0), "C2");

    CHECK(s.calculateGPA() == 4.0);
}

// ===== MODIFY THROUGH REFERENCE =====
TEST_CASE("Modify grade through reference") {
    Student s("RefTest", "RF1");
    s.addGrade(Grade(80.0), "Math");

    CHECK(s[0].getScore() == 80.0);
}

// ===== CONST ACCESS =====
TEST_CASE("Const access correctness") {
    Student s("ConstTest", "CT1");
    s.addGrade(Grade(85.0), "Math");

    const Student cs = s;
    CHECK(cs[0].getScore() == 85.0);
}

// ===== ARITHMETIC DOES NOT MODIFY ORIGINAL =====
TEST_CASE("Arithmetic does not mutate original") {
    Student s("Immutable", "IM1");
    s.addGrade(Grade(80.0), "Math");

    Student s2 = s + 10.0;

    CHECK(s[0].getScore() == 80.0);
    CHECK(s2[0].getScore() == 90.0);
}

// ===== MULTIPLY CLAMP =====
TEST_CASE("Multiplication clamps grades") {
    Student s("ClampTest", "CL1");
    s.addGrade(Grade(95.0), "Math");

    Student s2 = s * 2.0;
    CHECK(s2[0].getScore() == 100.0);
}

// ===== COMPARISON EQUAL GPA =====
TEST_CASE("Students equal GPA different grades") {
    Student s1("A", "A1");
    Student s2("B", "B1");

    s1.addGrade(Grade(90.0), "C1");
    s2.addGrade(Grade(95.0), "C1");

    CHECK(haveSameGPA(s1, s2));
}

// ===== MANY PASSING COUNT =====
TEST_CASE("Count passing mixed") {
    Student s("PassTest", "PT1");

    s.addGrade(Grade(60.0), "C1");
    s.addGrade(Grade(59.9), "C2");
    s.addGrade(Grade(100.0), "C3");

    CHECK(s.countPassingGrades() == 2);
}

// ===== COURSE NAME CASE SENSITIVITY =====
TEST_CASE("Course name case sensitivity") {
    Student s("CaseTest", "CS1");
    s.addGrade(Grade(80.0), "Math");

    CHECK_THROWS(s["math"]); // different case
}

// ===== SELF REMOVE EDGE =====
TEST_CASE("Remove until empty") {
    Student s("EmptyRemove", "ER1");
    s.addGrade(Grade(70.0), "C1");

    s.removeGrade(0);
    CHECK(s.getGradeCount() == 0);
}

// ===== WEIGHTED SINGLE ELEMENT =====
TEST_CASE("Weighted with single grade") {
    Student s("SingleWeight", "SW1");
    s.addGrade(Grade(80.0), "C1");

    double result = s(0, 5.0);
    CHECK(result == doctest::Approx(80.0));
}

// ===== CHAIN OPERATIONS =====
TEST_CASE("Chained arithmetic operations") {
    Student s("Chain", "CH1");
    s.addGrade(Grade(50.0), "C1");

    s += 10.0;
    s *= 2.0;

    CHECK(s[0].getScore() == 100.0); // clamped
}

// ===== LARGE NUMBER OF GRADES =====
TEST_CASE("Stress many grades") {
    Student s("Stress", "ST1");

    for (int i = 0; i < 100; i++) {
        s.addGrade(Grade(i % 101), "C" + std::to_string(i));
    }

    CHECK(s.getGradeCount() == 100);
}