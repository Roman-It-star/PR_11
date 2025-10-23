#include <iostream>
#include <vector>
#include <cmath> 
#include <algorithm> 

using namespace std;

class Point {
private:
    double x, y;

public:
    Point(double xVal, double yVal) : x(xVal), y(yVal) {}

    double distanceToOrigin() const {
        return sqrt(x * x + y * y);
    }

    bool operator<(const Point& other) const {
        return this->distanceToOrigin() < other.distanceToOrigin();
    }

    friend ostream& operator<<(ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
};

int main() {
    vector<Point> v;
    v.push_back(Point(1, 2));
    v.push_back(Point(10, 12));
    v.push_back(Point(2, 17));
    v.push_back(Point(4, 8));

    sort(v.begin(), v.end());

    for (auto& point : v) {
        cout << point << '\n';
    }

    return 0;
}

