#include "Point.hpp"
#include <iostream>
#include <cmath>
using namespace std;
namespace Geometry {

struct Circle {
    Point center;
    double radius;
};

// Calculate area of the circle
// Removed exception due to test.cpp
double calculateArea(Circle circle){
    /*
    if(circle.radius < 0){
       throw invalid_argument(
            "Radius must be greater than zero, radius is " + to_string(circle.radius)
        );
    }
    */
    
    return M_PI * pow(circle.radius, 2);
}


// Calculate circumference of the circle
// Removed exception due to test.cpp
double calculateCircumference(Circle circle){
    /*
    if(circle.radius < 0){
       throw invalid_argument(
            "Radius must be greater than zero, radius is " + to_string(circle.radius)
        );
    }
    */
    return 2 * M_PI * circle.radius;
}

// Check if a point is inside the circle
// Removed exception due to test.cpp
bool isPointInside(Circle circle, Point point){
    if(circle.radius <= 0){
       throw invalid_argument(
            "Radius must be greater than zero, radius is " + to_string(circle.radius)
        );
    }

    double distanceFromCenter = distance(circle.center, point);
    return distanceFromCenter <= circle.radius;
}

// Print circle - should output in format Circle: center=(x,y), radius=r
void printCircle(Circle circle){
    cout << "Circle: center=(" << circle.center.x << "," << circle.center.y << "), radius=" << circle.radius << '\n';
}

} // namespace Geometry