#include <iostream>
#include <stdexcept>
#include <cmath>
#include <string>
using namespace std;

template <typename T>
struct Point {
	T x, y;
	Point() : x(0), y(0) {}
	Point(T x, T y) : x(x), y(y) {}
};

class Shape {
private:
public:
	virtual double area() const = 0;

	virtual ~Shape() {}
};

template <typename T> 
class Polygon : public Shape {
protected:
	Point<T>* points;
	size_t n;
	static int count;
public:
	Polygon(const Point<T>* pts, size_t count_points) {
		if (count_points < 3) {
			throw invalid_argument("Error, min 3 points");
		}
		n = count_points;
		points = new Point <T>[n];
		for (size_t i = 0; i < n; i++) {
			points[i] = pts[i];
		}
		count++;
	}

	Polygon(const Polygon& other) : n(other.n) {
		points = new Point<T>[n];
		for (size_t i = 0; i < n; i++) {
			points[i] = other.points[i];
		}
		count++;
	}

	Polygon& operator=(const Polygon& other) {
		if (this != &other) {
			Point<T>* newPts = new Point<T>[other.n];
			for (size_t i = 0; i < other.n; ++i) newPts[i] = other.points[i];
			delete[] points;
			points = newPts;
			n = other.n;
		}
		return *this;
	}

	virtual ~Polygon() {
		delete[] points;
		count--;
	}

	template <typename U>
	friend ostream& operator<<(ostream& os, const Polygon<U>& p);
	static int getCount() { return count; }
};

template <typename T>
int Polygon<T>::count = 0;

template <typename T>
class Triangle : public Polygon<T> { 
	static int count_t;
public:
	Triangle(const Point<T>* pts) : Polygon<T>(pts, 3) { count_t++; }
	Triangle(const Triangle& other) : Polygon<T>(other) { count_t++; }
	Triangle& operator=(const Triangle& other) { Polygon<T>::operator=(other); return *this; }
	~Triangle() override { count_t--; }

	double area() const override {
		const Point<T>* p = this->points;
		double s = 0.5 * std::abs(
			p[0].x * (p[1].y - p[2].y) +
			p[1].x * (p[2].y - p[0].y) +
			p[2].x * (p[0].y - p[1].y)
		);
		return s;
	}

	static int getCount() { return count_t; }

	template <typename U>
	friend ostream& operator<<(ostream& os, const Triangle<U>& t);
};


template <typename T>
int Triangle<T>::count_t = 0;

template <typename T>
class Rectangle : public Polygon<T> {
	static int count_r;

public:
	Rectangle(const Point<T>* pts) : Polygon<T>(pts, 4) {
		count_r++;
	}

	Rectangle(const Rectangle& other) : Polygon<T>(other) {
		count_r++;
	}

	Rectangle& operator=(const Rectangle& other) {
		Polygon<T>::operator=(other);
		return *this;
	}

	~Rectangle() override {
		count_r--;
	}

	double area() const override {
		const Point<T>* p = this->points;
		double width = abs(static_cast<double>(p[1].x - p[0].x));
		double height = abs(static_cast<double>(p[3].y - p[0].y));
		return width * height;
	}

	static int getCount() { return count_r; }

	template <typename U>
	friend ostream& operator<<(ostream& os, const Rectangle<U>& r);
};

template <typename T>
int Rectangle<T>::count_r = 0;

template <typename T>
ostream& operator<<(ostream& os, const Polygon<T>& p) {
	os << "Polygon с " << p.n << " points: ";
	for (size_t i = 0; i < p.n; i++) {
		os << "(" << p.points[i].x << ", " << p.points[i].y << ") ";
	}
	return os;
}

template <typename T>
ostream& operator<<(ostream& os, const Triangle<T>& t) {
	os << "Triangle: ";
	for (size_t i = 0; i < 3; i++) {
		os << "(" << t.points[i].x << ", " << t.points[i].y << ") ";
	}
	os << " | Area = " << t.area();
	return os;
}

template <typename T>
ostream& operator<<(ostream& os, const Rectangle<T>& r) {
	os << "Rectangle: ";
	for (size_t i = 0; i < 4; i++) {
		os << "(" << r.points[i].x << ", " << r.points[i].y << ") ";
	}
	os << " | Area = " << r.area();
	return os;
}




int main() {
	try {
		Point<double> tri_pts[3] = {
			{ 0.0, 0.0 },
			{ 4.0, 0.0 },
			{ 0.0, 3.0 }
		};
		Triangle<double> t1(tri_pts);
		cout << t1 << endl;

		Point<int> rect_pts[4] = {
			{ 0, 0 },
			{ 5, 0 },
			{ 5, 3 },
			{ 0, 3 }
		};
		Rectangle<int> r1(rect_pts);
		cout << r1 << endl;

		Triangle<double> t2 = t1;
		cout << "Copy triangle: " << t2 << endl;

		cout << "\nCounts:" << endl;
		cout << "Polygon count = " << Polygon<double>::getCount() << endl;
		cout << "Triangle count = " << Triangle<double>::getCount() << endl;
		cout << "Rectangle count = " << Rectangle<int>::getCount() << endl;

		try {
			Point<double> bad_pts[2] = { { 1,1 },{ 2,2 } };
		}
		catch (const invalid_argument& e) {
			cout << "\nError in: " << e.what() << endl;
			throw; 
		}
	}
	catch (const exception& e) {
		cout << "catch find: " << e.what() << endl;
	}

	cout << "\nSucssesfull" << endl;
	return 0;
}
