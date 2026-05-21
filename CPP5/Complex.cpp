#include "Complex.hpp"
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace complex_math {

// ================= STATIC INIT =================
int Complex::totalCreated = 0;
int Complex::currentCount = 0;

// ================= CONSTRUCTORS =================

Complex::Complex()
: real(0)
, imag(0)
{
    totalCreated++;
    currentCount++;
}

Complex::Complex(double real)
: real(real)
, imag(0)
{
    totalCreated++;
    currentCount++;
}

Complex::Complex(double real, double imag)
: real(real)
, imag(imag)
{
    totalCreated++;
    currentCount++;
}

Complex::Complex(const Complex& other)
: real(other.real)
, imag(other.imag)
{
    totalCreated++;
    currentCount++;
}

Complex::~Complex()
{
    currentCount--;
}

// ================= CORE METHODS =================

double Complex::magnitude() const
{
    return std::sqrt(real * real + imag * imag);
}

Complex Complex::conjugate() const
{
    return Complex(real, -imag);
}

bool Complex::isZero() const
{
    return real == 0.0 && imag == 0.0;
}

bool Complex::isReal() const
{
    return imag == 0.0;
}

std::string Complex::toRectangularString() const
{
    std::ostringstream oss;

    oss << real;

    if (imag >= 0)
        oss << "+" << imag << "i";
    else
        oss << imag << "i";

    return oss.str();
}

// ================= CONVERSION OPERATORS =================

Complex::operator double() const
{
    return magnitude();
}

Complex::operator bool() const
{
    return !isZero();
}

Complex::operator std::string() const
{
    return toRectangularString();
}

// ================= ARITHMETIC =================

Complex Complex::operator+(const Complex& other) const
{
    return Complex(real + other.real, imag + other.imag);
}

Complex Complex::operator-(const Complex& other) const
{
    return Complex(real - other.real, imag - other.imag);
}

Complex Complex::operator*(const Complex& other) const
{
    return Complex(
        real * other.real - imag * other.imag,
        real * other.imag + imag * other.real
    );
}

Complex Complex::operator/(const Complex& other) const
{
    if (other.isZero()) {
        throw std::invalid_argument("division by zero");
    }

    double denom = other.real * other.real + other.imag * other.imag;

    return Complex(
        (real * other.real + imag * other.imag) / denom,
        (imag * other.real - real * other.imag) / denom
    );
}

Complex Complex::operator+(double scalar) const
{
    return Complex(real + scalar, imag);
}

Complex Complex::operator*(double scalar) const
{
    return Complex(real * scalar, imag * scalar);
}

// ================= COMPOUND ASSIGN =================

Complex& Complex::operator+=(const Complex& other)
{
    real += other.real;
    imag += other.imag;
    return *this;
}

Complex& Complex::operator-=(const Complex& other)
{
    real -= other.real;
    imag -= other.imag;
    return *this;
}

Complex& Complex::operator*=(double scalar)
{
    real *= scalar;
    imag *= scalar;
    return *this;
}

// ================= UNARY =================

Complex Complex::operator-() const
{
    return Complex(-real, -imag);
}

// ================= INCREMENT / DECREMENT =================

Complex& Complex::operator++()
{
    real += 1;
    return *this;
}

Complex& Complex::operator--()
{
    real -= 1;
    return *this;
}

// ================= COMPARISON =================

bool Complex::operator==(const Complex& other) const
{
    return real == other.real && imag == other.imag;
}

bool Complex::operator!=(const Complex& other) const
{
    return !(*this == other);
}

bool Complex::operator<(const Complex& other) const
{
    return magnitude() < other.magnitude();
}

bool Complex::operator>(const Complex& other) const
{
    return magnitude() > other.magnitude();
}

Complex Complex::fromPolar(double radius, double theta)
{
    return Complex(
        radius * std::cos(theta),
        radius * std::sin(theta)
    );
}

// ================= FRIENDS =================

double distance(const Complex& point1, const Complex& point2)
{
    double dr = point1.real - point2.real;
    double di = point1.imag - point2.imag;
    return std::sqrt(dr * dr + di * di);
}

std::ostream& operator<<(std::ostream& ost, const Complex& comp)
{
    ost << comp.toRectangularString();
    return ost;
}

} // namespace complex_math