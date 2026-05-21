#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Complex.hpp"
#include "ComplexArray.hpp"

using namespace complex_math;

// ================= COMPLEX EDGE CASES =================

TEST_CASE("Complex - conjugate symmetry") {
    Complex c(5, -7);
    Complex conj = c.conjugate();

    CHECK(conj.getReal() == 5);
    CHECK(conj.getImag() == 7);
}

TEST_CASE("Complex - self arithmetic consistency") {
    Complex c(3, 4);

    CHECK(c + c == c * 2.0);
}

// ================= EXCEPTION TESTS (IMPORTANT) =================

TEST_CASE("ComplexArray - remove throws invalid index") {
    ComplexArray arr;
    arr.add(Complex(1, 1));

    CHECK_THROWS_AS(arr.remove(-5), std::out_of_range);
    CHECK_THROWS_AS(arr.remove(999), std::out_of_range);
}

TEST_CASE("ComplexArray - operator[] throws invalid index") {
    ComplexArray arr;
    arr.add(Complex(2, 2));

    CHECK_THROWS_AS(arr[10], std::out_of_range);
    CHECK_THROWS_AS(arr[-1], std::out_of_range);
}

// ================= EMPTY / EDGE ARRAYS =================

TEST_CASE("ComplexArray - empty array math safety") {
    ComplexArray arr;

    CHECK(arr.sum() == Complex(0, 0));
    CHECK(arr.average() == Complex(0, 0));
    CHECK(arr.max() == Complex(0, 0));
}

TEST_CASE("ComplexArray - clear resets size only") {
    ComplexArray arr;
    arr.add(Complex(1, 2));
    arr.add(Complex(3, 4));

    arr.clear();

    CHECK(arr.getSize() == 0);

    arr.add(Complex(9, 9));
    CHECK(arr.getSize() == 1);
}

// ================= DEEP COPY TESTS =================

TEST_CASE("ComplexArray - deep copy independence") {
    ComplexArray a;
    a.add(Complex(1, 1));
    a.add(Complex(2, 2));

    ComplexArray b(a);

    b[0] = Complex(100, 100);

    CHECK(a[0] == Complex(1, 1));
    CHECK(b[0] == Complex(100, 100));
}

TEST_CASE("ComplexArray - assignment deep copy") {
    ComplexArray a;
    a.add(Complex(5, 5));

    ComplexArray b;
    b = a;

    b[0] = Complex(999, 999);

    CHECK(a[0] == Complex(5, 5));
}

// ================= RESIZE / CAPACITY =================

TEST_CASE("ComplexArray - automatic resize works") {
    ComplexArray arr(1);

    arr.add(Complex(1, 1));
    arr.add(Complex(2, 2)); // triggers resize

    CHECK(arr.getSize() == 2);
    CHECK(arr.getCapacity() >= 2);
}

// ================= MATHEMATICAL CORRECTNESS =================

TEST_CASE("ComplexArray - sum correctness") {
    ComplexArray arr;

    arr.add(Complex(1, 1));
    arr.add(Complex(2, 2));

    CHECK(arr.sum() == Complex(3, 3));
}

TEST_CASE("ComplexArray - average correctness") {
    ComplexArray arr;

    arr.add(Complex(2, 2));
    arr.add(Complex(4, 4));

    CHECK(arr.average() == Complex(3, 3));
}

TEST_CASE("ComplexArray - max correctness") {
    ComplexArray arr;

    arr.add(Complex(1, 1));
    arr.add(Complex(5, 0));

    CHECK(arr.max() == Complex(5, 0));
}

// ================= SEARCH TESTS =================

TEST_CASE("ComplexArray - find and contains correctness") {
    ComplexArray arr;

    arr.add(Complex(3, 3));

    CHECK(arr.contains(Complex(3, 3)));
    CHECK(arr.find(Complex(3, 3)) == 0);

    CHECK_FALSE(arr.contains(Complex(9, 9)));
}

// ================= COMPARISON EDGE CASES =================

TEST_CASE("ComplexArray - equality empty arrays") {
    ComplexArray a;
    ComplexArray b;

    CHECK(a == b);
}

TEST_CASE("ComplexArray - inequality order matters") {
    ComplexArray a;
    ComplexArray b;

    a.add(Complex(1, 1));
    a.add(Complex(2, 2));

    b.add(Complex(2, 2));
    b.add(Complex(1, 1));

    CHECK(a != b);
}

// ================= MIXED OPERATIONS =================

TEST_CASE("ComplexArray - scalar + copy isolation") {
    ComplexArray a;

    a.add(Complex(1, 1));
    ComplexArray b = a + Complex(1, 1);

    b[0] = Complex(777, 777);

    CHECK(a[0] == Complex(1, 1));
}

TEST_CASE("ComplexArray - multiplication isolation") {
    ComplexArray a;

    a.add(Complex(2, 2));
    ComplexArray b = a * 2.0;

    CHECK(b[0] == Complex(4, 4));
    CHECK(a[0] == Complex(2, 2));
}

// ================= SELF ASSIGNMENT SAFETY =================

TEST_CASE("ComplexArray - self assignment stability") {
    ComplexArray a;

    a.add(Complex(1, 1));
    a = a;

    CHECK(a.getSize() == 1);
    CHECK(a[0] == Complex(1, 1));
}