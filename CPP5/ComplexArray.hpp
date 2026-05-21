#ifndef COMPLEXARRAY_HPP
#define COMPLEXARRAY_HPP

#include <iostream>
#include "Complex.hpp"

namespace complex_math {

class ComplexArray {
private:
    Complex* data;
    int size;
    int capacity;

    static int totalCreated;
    static int currentCount;

    void resize();

public:
    // ===== Constructors / Destructor =====
    ComplexArray();
    ComplexArray(int capacity);
    ComplexArray(const ComplexArray& other);
    ~ComplexArray();

    // ===== Getters ===== (Inline)
    int getSize() const{
        return size;
    }
    int getCapacity() const{
        return capacity;
    }
    bool isEmpty() const{
        return size == 0;
    }

    // ===== Add / Remove / Clear =====
    void add(const Complex& value);
    void remove(int index);
    void clear();

    // ===== Indexing =====
    Complex& operator[](int index);
    const Complex& operator[](int index) const;

    // ===== Assignment (Deep Copy) =====
    ComplexArray& operator=(const ComplexArray& other);

    // ===== Arithmetic =====
    ComplexArray operator+(const ComplexArray& other) const;
    ComplexArray operator+(const Complex& scalar) const;
    ComplexArray operator*(double scalar) const;

    // ===== Comparison =====
    bool operator==(const ComplexArray& other) const;
    bool operator!=(const ComplexArray& other) const;

    // ===== Math Operations =====
    Complex sum() const;
    Complex average() const;
    Complex max() const;

    // ===== Search =====
    int find(const Complex& value) const;
    bool contains(const Complex& value) const;

    // ===== Static ===== (Inline)
    static int getTotalArraysCreated(){
        return totalCreated;
    }
    static int getCurrentArrayCount(){
        return currentCount;
    }

    // ===== Friend Output =====
    friend std::ostream& operator<<(std::ostream& ost, const ComplexArray& arr);
};

} // namespace complex_math

#endif