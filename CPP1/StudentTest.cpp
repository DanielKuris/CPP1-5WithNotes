#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define _USE_MATH_DEFINES
#include "doctest.h"
#include "Point.hpp"
#include "Circle.hpp"
#include "Utilities.hpp"
#include <cmath>
#include <fstream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using namespace Geometry;
using namespace Utils;
using namespace std;

TEST_CASE("Distance between two points") {
    Point point1 = {2, 2};
    Point point2 = {3, 3};
    double dist = distance(point1, point2);
    CHECK(dist == sqrt(2));
}

TEST_CASE("Distance with negative coordinates") {
    Point point1 = {-2, -2};
    Point point2 = {-3, -3};
    double dist = distance(point1, point2);
    CHECK(dist == sqrt(2));
}

TEST_CASE("Distance with double values") {
    Point point1 = {1.5, 2.5};
    Point point2 = {3.5, 4.5};
    double dist = distance(point1, point2);
    CHECK(dist == sqrt(8));
}

// Had an issue with this test, given the func returns void and the assignment required to test it
// Redirected cout to capture the output
TEST_CASE("Print point with positive coordinates") {
    Point point1 = {2, 3};
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());

    printPoint(point1);

    std::cout.rdbuf(old);

    CHECK(oss.str() == "(2,3)\n");
}

TEST_CASE("Print point with negative coordinates") {
    Point point2 = {-1, -1};
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());

    printPoint(point2);

    std::cout.rdbuf(old);

    CHECK(oss.str() == "(-1,-1)\n");
}

TEST_CASE("Print point with double values") {
    Point point3 = {1.5, 2.5};
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());

    printPoint(point3);

    std::cout.rdbuf(old);

    CHECK(oss.str() == "(1.5,2.5)\n");
}

TEST_CASE("Area of a circle with radius > 0") {
    Circle c1 = {{0, 0}, 2};
    double area = calculateArea(c1);
    CHECK(area == M_PI * 4);
}

TEST_CASE("Area of a circle with radius 0") {
    Circle c2 = {{0, 0}, 0};
    CHECK(calculateArea(c2)== 0);
}

TEST_CASE("Area of a circle with double radius") {
    Circle c3 = {{0, 0}, 1.5};
    double area = calculateArea(c3);
    CHECK(area == M_PI * 2.25);
}
TEST_CASE("Circumference of a circle with radius > 0") {
    Circle c1 = {{0, 0}, 2};
    double circumference = calculateCircumference(c1);
    CHECK(circumference == 2 * M_PI * 2);
}

TEST_CASE("Circumference of a circle with radius = 0 ") {
    Circle c2 = {{0, 0}, 0};
    CHECK(calculateCircumference(c2) == 0);
}

TEST_CASE("Circumference of a circle with double radius") {
    Circle c3 = {{0, 0}, 1.5};
    double circumference = calculateCircumference(c3);
    CHECK(circumference == 2 * M_PI * 1.5);
}

TEST_CASE("Point inside the circle") {
    Circle c1 = {{0, 0}, 2};
    Point point1 = {1, 1};
    CHECK(isPointInside(c1, point1) == true);
}

TEST_CASE("Point outside the circle") {
    Circle c1 = {{0, 0}, 2};
    Point point2 = {3, 3};
    CHECK(isPointInside(c1, point2) == false);
}

TEST_CASE("Point on the edge of the circle") {
    Circle c1 = {{0, 0}, 2};
    Point point3 = {2, 0};
    CHECK(isPointInside(c1, point3) == true);
}

TEST_CASE("Circle with radius <= 0 throws exception") {
    Circle c2 = {{0, 0}, -1};
    Point point4 = {0, 0};
    CHECK_THROWS(isPointInside(c2, point4));
}

TEST_CASE("printCircle check"){
    Circle c1 = {{0, 0}, 2};
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());

    printCircle(c1);

    std::cout.rdbuf(old);

    CHECK(oss.str() == "Circle: center=(0,0), radius=2\n");
}

TEST_CASE("findClosestToOrigin check"){
    SUBCASE("Valid input"){
        Point points[] = {{1, 1}, {2, 2}, {0.5, 0.5}};
        Point closest = findClosestToOrigin(points, 3);
        CHECK(closest.x == 0.5);
        CHECK(closest.y == 0.5);
    }
    SUBCASE("Invalid input - size <= 0"){
        Point points[] = {};
        CHECK_THROWS(findClosestToOrigin(points, 0));
    }
}

TEST_CASE("createCircle check"){
    SUBCASE("Valid input"){
        Circle c = createCircle(1, 2, 3);
        CHECK(c.center.x == 1);
        CHECK(c.center.y == 2);
        CHECK(c.radius == 3);
    }
    SUBCASE("Invalid input - radius <= 0"){
        CHECK_THROWS(createCircle(1, 2, -1));
    }
}

TEST_CASE("calculateAverage check"){
    SUBCASE("Valid input"){
        double arr[] = {1, 2, 3, 4, 5};
        double avg = calculateAverage(arr, 5);
        CHECK(avg == 3);
    }
    SUBCASE("Valid input - size = 1"){
        double arr[] = {1};
        CHECK(calculateAverage(arr, 1)==1);
    }
    SUBCASE(" Negative numbers in array"){
        double arr[] = {-1, -2, -3, -4, -5};
        double avg = calculateAverage(arr, 5);
        CHECK(avg == -3);
    }
}