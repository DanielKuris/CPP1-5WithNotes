#include "Point.hpp"
#include "Circle.hpp"
#include "cmath"
#include "iostream"
#include <span>

using namespace std;

namespace Utils {

// Function that takes an array of points and returns the point closest to the origin

Geometry::Point findClosestToOrigin(Geometry::Point* points, size_t size) {
    if (points == nullptr || size <= 0) {
        throw invalid_argument(
            "size must be greater than zero, size is " + to_string(size)
        );
    }

    span<Geometry::Point> pts(points, size);

    Geometry::Point origin{0, 0};
    Geometry::Point closestPoint = pts[0];

    for (const auto& point : pts) {
        if (Geometry::distance(point, origin) < Geometry::distance(closestPoint, origin)) {
            closestPoint = point;
        }
    }

    return closestPoint;
}

// Function that creates a circle with given center and radius

Geometry::Circle createCircle(double centerX, double centerY, double radius){ // NOLINT(bugprone-easily-swappable-parameters)
    if(radius <= 0){
        throw invalid_argument(
            "Radius must be greater than zero, radius is " + to_string(radius)
        );
    }

    Geometry::Circle circle{};

    circle.center.x = centerX;
    circle.center.y = centerY;
    circle.radius = radius;

    return circle;
}

// Function that takes a double array and returns the average

double calculateAverage(const double* arr, size_t size) { 
    if (arr == nullptr || size <= 0) {
        throw invalid_argument(
            "Radius must be greater than zero, radius is " + to_string(size)
        );
    }

    span<const double> spanArr(arr, size);  

    double sum = 0;
    for (double val : spanArr) {
        sum += val;
    }

    return sum / static_cast<double>(size);
}

} // namespace Utils
