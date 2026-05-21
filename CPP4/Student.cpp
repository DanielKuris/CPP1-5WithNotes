#include "Student.hpp"
#include <algorithm>
#include <numeric>

namespace grading {

// ===== STATIC =====
int Student::totalStudentsCreated = 0;
int Student::currentStudentCount = 0;

// ===== COURSE =====
Course::Course(const std::string& name, const std::string& code, int credits)
    : name(name), code(code), credits(credits) {}

// ===== PRIVATE =====
void Student::ensureCapacity() {
    if (grades.size() >= capacity) {
        capacity *= 2;
    }
}

// ===== CONSTRUCTORS =====
Student::Student() : 
    name("Unknown")
    , capacity(DEFAULT_CAPACITY) 
{
    totalStudentsCreated++;
    currentStudentCount++;
}

Student::Student(const std::string& name, const std::string& idCode, size_t cap)
    : 
    name(name)
    , id(idCode)
    , capacity(cap) 
{
    totalStudentsCreated++;
    currentStudentCount++;
}

Student::Student(const Student& other)
    : name(other.name),
      id(other.id),
      grades(other.grades),
      courses(other.courses),
      capacity(other.capacity) 
{
    totalStudentsCreated++;
    currentStudentCount++;
}

Student& Student::operator=(const Student& other) {
    if (this == &other){ return *this;}

    name = other.name;
    id = other.id;
    grades = other.grades;
    courses = other.courses;
    capacity = other.capacity;

    return *this;
}

Student::~Student() {
    currentStudentCount--;
}

// ===== ADD =====
void Student::addGrade(const Grade& grade, const Course& course) {
    ensureCapacity();
    grades.push_back(grade);
    courses.push_back(course);
}

void Student::addGrade(const Grade& grade, const std::string& courseName) {
    addGrade(grade, Course(courseName, "", 0));
}

// ===== REMOVE =====
void Student::removeGrade(int index) {
    if (index < 0 || index >= (int)grades.size()){
        throw std::out_of_range("Invalid index");}

    grades.erase(grades.begin() + index);
    courses.erase(courses.begin() + index);
}

// ===== OPERATOR[] =====
Grade& Student::operator[](int index) {
    if (index < 0 || index >= (int)grades.size()){
        throw std::out_of_range("Index out of range");}
    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
    return grades[static_cast<size_t>(index)];
}

const Grade& Student::operator[](int index) const {
    if (index < 0 || index >= (int)grades.size()){
        throw std::out_of_range("Index out of range");}
    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
    return grades[static_cast<size_t>(index)];
}
Grade& Student::operator[](const std::string& courseName) {
    for (size_t i = 0; i < courses.size(); ++i) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
        if (courses[i].name == courseName){
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
            return grades[i];
        }
    }
    throw std::out_of_range("Course not found");
}

const Grade& Student::operator[](const std::string& courseName) const {
    for (size_t i = 0; i < courses.size(); ++i) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
        if (courses[i].name == courseName){
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
            return grades[i];
        }
    }
    throw std::out_of_range("Course not found");
}

// ===== OPERATOR() =====
double Student::operator()() const {
    if (grades.empty()){ return 0.0; }
    double sum = 0;
    for (const auto& grade : grades){ sum += grade.getScore(); }
    return sum / static_cast<double>(grades.size());
}

double Student::operator()(int n) const {
    if (n <= 0 || grades.empty()){ return 0.0; }
    n = std::min(n, (int)grades.size());

    double sum = 0;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
    for (int i = 0; i < n; i++){ sum += grades[static_cast<size_t>(i)].getScore(); }
    return sum / static_cast<double>(n);
}

double Student::operator()(int start, int end) const {
    if (start < 0 || end > (int)grades.size() || start >= end){
        throw std::out_of_range("Invalid range");
    }

    double sum = 0;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
    for (int i = start; i < end; i++){ sum += grades[static_cast<size_t>(i)].getScore(); }
    return sum / static_cast<double>(end - start);
}

double Student::operator()(int index, double weight) const {
    if (index < 0 || index >= (int)grades.size()){
        throw std::out_of_range("Invalid index");}

    double sum = 0;
    for (size_t i = 0; i < grades.size(); i++) {
        if ((int)i == index){
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
            sum += grades[i].getScore() * weight;
        }
        else{
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
            sum += grades[i].getScore();
        }
    }

    return sum / (weight + (static_cast<double>(grades.size()) - 1));
}

// ===== ARITHMETIC =====
Student Student::operator+(double val) const {
    Student result(*this);
    for (auto& grade : result.grades){ grade += val; }
    return result;
}

Student Student::operator*(double val) const {
    Student result(*this);
    for (auto& grade : result.grades){ grade *= val; }
    return result;
}

Student& Student::operator+=(double val) {
    for (auto& grade : grades){ grade += val; }
    return *this;
}

Student& Student::operator*=(double val) {
    for (auto& grade : grades){ grade *= val; }
    return *this;
}

// ===== GPA =====
double Student::calculateGPA() const {
    if (grades.empty()){ return 0.0; }

    double sum = 0;
    for (const auto& grade : grades) {
        double score = grade.getScore();
        if (score >= Grade::A_SCORE){ sum += GPA_A; }
        else if (score >= Grade::B_SCORE) { sum += GPA_B; }
        else if (score >= Grade::C_SCORE) { sum += GPA_C; }
        else if (score >= Grade::D_SCORE) { sum += GPA_D; }
        else { sum += 0.0; }
    }
    return sum / static_cast<double>(grades.size());
}

// ===== OTHER =====
double Student::calculateAverage() const {
    return (*this)();
}

int Student::countPassingGrades() const {
    return static_cast<int>(std::count_if(
    grades.begin(),
    grades.end(),
    [](const Grade& grade) { return grade.isPassing(); }
    ));
}

const Grade& Student::getHighestGrade() const {
    return *std::max_element(grades.begin(), grades.end(),
        [](const Grade& grade1, const Grade& grade2) {
            return grade1.getScore() < grade2.getScore();
        });
}

const Grade& Student::getLowestGrade() const {
    return *std::min_element(grades.begin(), grades.end(),
        [](const Grade& grade1, const Grade& grade2) {
            return grade1.getScore() < grade2.getScore();
        });
}

void Student::printGrades() const {
    for (size_t i = 0; i < grades.size(); ++i) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
        std::cout << courses[i].name << ": " << grades[i] << '\n';
    }
}

// ===== COMPARISON =====
bool Student::operator==(const Student& other) const {
    return calculateGPA() == other.calculateGPA();
}

bool Student::operator!=(const Student& other) const {
    return calculateGPA() != other.calculateGPA();
}

bool Student::operator<(const Student& other) const {
    return calculateGPA() < other.calculateGPA();
}

bool Student::operator>(const Student& other) const {
    return calculateGPA() > other.calculateGPA();
}

// ===== FRIENDS =====
bool compareByAverage(const Student& student1, const Student& student2) {
    return student1.calculateAverage() > student2.calculateAverage();
}

bool haveSameGPA(const Student& student1, const Student& student2) {
    return student1.calculateGPA() == student2.calculateGPA();
}

// ===== STREAM =====
std::ostream& operator<<(std::ostream& ost, const Student& student) {
    ost << student.name << " (" << student.id << ")\n";
    for (size_t i = 0; i < student.grades.size(); i++) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
        ost << student.courses[i].name << ": " << student.grades[i] << "\n";
    }
    return ost;
}

// ===== STATIC =====
int Student::getTotalStudentsCreated() {
    return totalStudentsCreated;
}

int Student::getCurrentStudentCount() {
    return currentStudentCount;
}

} // namespace grading