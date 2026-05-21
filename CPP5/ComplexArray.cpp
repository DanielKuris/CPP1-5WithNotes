#include "ComplexArray.hpp"
#include <stdexcept>

namespace complex_math {

// ================= STATIC INIT =================
int ComplexArray::totalCreated = 0;
int ComplexArray::currentCount = 0;

// ================= CONSTRUCTORS =================

ComplexArray::ComplexArray()
: data(new Complex[Complex::DEFAULT_CAPACITY])
, size(0)
, capacity(Complex::DEFAULT_CAPACITY)
{
    totalCreated++;
    currentCount++;
}

ComplexArray::ComplexArray(int capacity)
: data(new Complex[capacity])
, size(0)
, capacity(capacity)
{
    totalCreated++;
    currentCount++;
}

ComplexArray::ComplexArray(const ComplexArray& other)
: data(new Complex[other.capacity])
, size(other.size)
, capacity(other.capacity)
{
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }

    totalCreated++;
    currentCount++;
}

ComplexArray::~ComplexArray()
{
    delete[] data;
    currentCount--;
}

// ================= RESIZE =================

void ComplexArray::resize()
{
    Complex* newData = new Complex[capacity * Complex::RESIZE_FACTOR];

    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = capacity * Complex::RESIZE_FACTOR;
}

// ================= ADD / REMOVE / CLEAR =================

void ComplexArray::add(const Complex& value)
{
    if (size >= capacity) {
        resize();
    }

    data[size++] = value;
}

void ComplexArray::remove(int index)
{
    if (index < 0 || index >= size) {
        throw std::out_of_range("Attempted to remove with index out of range");
    }

    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }

    size--;
}

void ComplexArray::clear()
{
    size = 0;
}

// ================= INDEXING =================

Complex& ComplexArray::operator[](int index)
{
    if(index < 0 || index >= size) {
        throw std::out_of_range("Attempted to access with index out of range");
    }
    return data[index];
}

const Complex& ComplexArray::operator[](int index) const
{
    if(index < 0 || index >= size) {
        throw std::out_of_range("Attempted to access with index out of range");
    }
    return data[index];
}

// ================= ASSIGNMENT (DEEP COPY) =================

ComplexArray& ComplexArray::operator=(const ComplexArray& other)
{
    if (this == &other) {
        return *this;
    }

    delete[] data;

    capacity = other.capacity;
    size = other.size;
    data = new Complex[capacity];

    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }

    return *this;
}

// ================= ARITHMETIC =================

ComplexArray ComplexArray::operator+(const ComplexArray& other) const // Adds 0s if sizes differ
{
   
    int minSize = (size < other.size) ? size : other.size;

    ComplexArray result(minSize);

    for (int i = 0; i < minSize; i++) {
        result.add(data[i] + other.data[i]);
    }

    return result;
}

ComplexArray ComplexArray::operator+(const Complex& scalar) const
{

    ComplexArray result(size);

    for (int i = 0; i < size; i++) {
        result.add(data[i] + scalar);
    }

    return result;
}

ComplexArray ComplexArray::operator*(double scalar) const
{

    ComplexArray result(size);

    for (int i = 0; i < size; i++) {
        result.add(data[i] * scalar);
    }

    return result;
}

// ================= COMPARISON =================

bool ComplexArray::operator==(const ComplexArray& other) const
{

    if (size != other.size) {
        return false;
    }

    for (int i = 0; i < size; i++) {
        if (!(data[i] == other.data[i])) {
            return false;
        }
    }

    return true;
}

bool ComplexArray::operator!=(const ComplexArray& other) const
{
    return !(*this == other);
}

// ================= MATH OPS =================

Complex ComplexArray::sum() const
{
    Complex result(0, 0);
    
    for (int i = 0; i < size; i++) {
        result += data[i];
    }

    return result;
}

Complex ComplexArray::average() const
{
    if (size == 0) {
        return Complex(0, 0);
    }

    return sum() * (1.0 / size);
}

Complex ComplexArray::max() const
{
    if (size == 0) {
        return Complex(0, 0);
    }

    Complex maxVal = data[0];

    for (int i = 1; i < size; i++) {
        if (data[i] > maxVal) {
            maxVal = data[i];
        }
    }

    return maxVal;
}

// ================= SEARCH =================

int ComplexArray::find(const Complex& value) const
{
    for (int i = 0; i < size; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return -1;
}

bool ComplexArray::contains(const Complex& value) const
{
    return find(value) != -1;
}


// ================= OUTPUT =================

std::ostream& operator<<(std::ostream& os, const ComplexArray& arr)
{
    os << "[";

    for (int i = 0; i < arr.size; i++) {
        os << arr.data[i];
        if (i < arr.size - 1) {
            os << ", ";
        }
    }

    os << "]";

    return os;
}

} // namespace complex_math