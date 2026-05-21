#ifndef COMPLEX_HPP
#define COMPLEX_HPP

#include <string>
#include <iostream>
#include <cmath>

namespace complex_math {

class Complex {
private:
    double real;
    double imag;

    static int totalCreated;
    static int currentCount;
    

public:

    static constexpr int DEFAULT_CAPACITY = 10;
    static constexpr int RESIZE_FACTOR = 2;

    // ===== Constructors / Destructor =====
    Complex();
    Complex(double real);
    Complex(double real, double imag);
    Complex(const Complex& other);
    ~Complex();

    // ===== Getters / Setters =====
    // ===== Getters Inline =====
    double getReal() const{
        return real;
    }
    double getImag() const{
        return imag;
    }
    // ===== Setters Inline =====
    void setReal(double real){
        this->real = real;
    }
    void setImag(double imag){
        this->imag = imag;
    }

    // ===== Core Methods =====
    double magnitude() const;
    Complex conjugate() const;
    bool isZero() const;
    bool isReal() const;
    std::string toRectangularString() const;

    // ===== Conversion Operators =====
    explicit operator double() const;
    explicit operator bool() const;
    explicit operator std::string() const;

    // ===== Arithmetic Operators =====
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double scalar) const;
    Complex operator*(double scalar) const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(double scalar);

    Complex operator-() const;

    // ===== Increment / Decrement =====
    Complex& operator++(); // prefix
    Complex& operator--();

    // ===== Comparison =====
    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;
    bool operator<(const Complex& other) const;
    bool operator>(const Complex& other) const;

    // ===== Static ===== (Inline)
    static int getTotalComplexCreated(){
        return totalCreated;
    }
    static int getCurrentComplexCount(){
        return currentCount;
    }

    static Complex fromPolar(double radius, double theta);

    // ===== Friend Functions =====
    friend double distance(const Complex& point1, const Complex& point2);
    friend std::ostream& operator<<(std::ostream& ost, const Complex& comp);
};

} // namespace complex_math

#endif