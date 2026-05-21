#include "Grade.hpp"
#include <iomanip>
#include <algorithm>

namespace grading {

// ===== STATIC MEMBER =====
int Grade::totalGradesCreated = 0;

// ===== PRIVATE =====
void Grade::clamp() {
    if (score < 0.0){
        score = std::max(0.0, score);
    }
    if (score > 100.0){
        score = std::min(100.0, score);
    }
}

// ===== CONSTRUCTORS =====
Grade::Grade() : score(0.0) {
    totalGradesCreated++;
}

Grade::Grade(double score) : score(score) {
    clamp();
    totalGradesCreated++;
}

Grade::Grade(const Grade& other) : score(other.score) {
    totalGradesCreated++;
}

// copy assignment operator
Grade& Grade::operator=(const Grade& other) {
    if (this == &other){ return *this;} // self-assignment check
    score = other.score;
    clamp();
    return *this;
}


// ===== GETTERS / SETTERS =====
double Grade::getScore() const {
    return score;
}

void Grade::setScore(double score) {
    score = score;
    clamp();
}

bool Grade::isPassing() const {
    return score >= PASSING_GRADE;
}

std::string Grade::getLetterGrade() const {
    if (score >= A_SCORE){ return "A"; }
    if (score >= B_SCORE){ return "B"; }
    if (score >= C_SCORE){ return "C"; }
    if (score >= D_SCORE){ return "D"; }
    return "F";
}

// ===== STATIC =====
int Grade::getTotalGradesCreated() {
    return totalGradesCreated;
}

double Grade::getPassingGrade() {
    return PASSING_GRADE;
}

// ===== ARITHMETIC =====
Grade Grade::operator+(double val) const {
    return Grade(score + val);
}

Grade Grade::operator-(double val) const {
    return Grade(score - val);
}

Grade Grade::operator*(double val) const {
    return Grade(score * val);
}

Grade Grade::operator/(double val) const {
    return Grade(score / val);
}

Grade Grade::operator+(const Grade& other) const {
    return Grade(score + other.score);
}

Grade Grade::operator-(const Grade& other) const {
    return Grade(score - other.score);
}

Grade& Grade::operator+=(double val) {
    score += val;
    clamp();
    return *this;
}

Grade& Grade::operator+=(const Grade& other) {
    score += other.score;
    clamp();
    return *this;
}

Grade& Grade::operator-=(double val) {
    score -= val;
    clamp();
    return *this;
}

Grade& Grade::operator*=(double val) {
    score *= val;
    clamp();
    return *this;
}

// ===== NON-MEMBER =====
Grade operator+(double val, const Grade& grade) {
    return Grade(val + grade.getScore());
}

Grade operator*(double val, const Grade& grade) {
    return Grade(val * grade.getScore());
}

// ===== INCREMENT / DECREMENT =====
Grade& Grade::operator++() {
    score += 1;
    clamp();
    return *this;
}

Grade Grade::operator++(int) {
    Grade temp(*this);
    score += 1;
    clamp();
    return temp;
}

Grade& Grade::operator--() {
    score -= 1;
    clamp();
    return *this;
}

Grade Grade::operator--(int) {
    Grade temp(*this);
    score -= 1;
    clamp();
    return temp;
}

// ===== COMPARISON =====
bool Grade::operator==(const Grade& other) const {
    return score == other.score;
}

bool Grade::operator!=(const Grade& other) const {
    return score != other.score;
}

bool Grade::operator<(const Grade& other) const {
    return score < other.score;
}

bool Grade::operator>(const Grade& other) const {
    return score > other.score;
}

bool Grade::operator<=(const Grade& other) const {
    return score <= other.score;
}

bool Grade::operator>=(const Grade& other) const {
    return score >= other.score;
}

// ===== CONVERSION =====
Grade::operator int() const {
    return static_cast<int>(score);
}

Grade::operator double() const {
    return score;
}

Grade::operator std::string() const {
    return getLetterGrade();
}

// ===== STREAM =====
std::ostream& operator<<(std::ostream& ost, const Grade& grade) {
    ost << std::fixed << std::setprecision(2)
       << grade.score << " (" << grade.getLetterGrade() << ")";
    return ost;
}

} // namespace grading