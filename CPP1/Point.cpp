#include <iostream>
#include <cmath>
using namespace std;
namespace Geometry {

struct Point {
    double x;
    double y;
};

// Calculate distance between two points
double distance(Point point1, Point point2){
    double distance = sqrt(pow(point2.x - point1.x, 2) + pow(point2.y - point1.y, 2));
    return distance;
}

// Print point - should output in format (x,y)

void printPoint(Point point){
    cout << "(" << point.x << "," << point.y << ")" << '\n';
}

} // namespace Geometry
