#include <iostream>
#include <vector>
using namespace std;

class Shape {
private:

public:
	virtual double area() const = 0;

	virtual ~Shape() {}

	friend class ShapePrinter;
};

class Rectangle : public Shape {
private:
	int width;
	int height;
public:
	Rectangle() {
		width = 0;
		height = 0;
	}

	Rectangle(int width, int height) { this->width = width; this->height = height; }

	Rectangle(const Rectangle& other) { width = other.width; height = other.height; }

	~Rectangle() override {}

	double area() const override {
		cout << "The area:" << endl;
		return width * height;
	}

	friend class ShapePrinter;
};

class Circle : public Shape {
private:
	int radius;

	static double pi;
public:
	Circle() { radius = 0;
	}

	Circle(int radius) { this->radius = radius; }

	Circle(const Circle& other) { radius = other.radius; }

	~Circle() override {}

	double area() const override{
		cout << "The area:" << endl;
		return radius * radius * pi;
		}

	friend class ShapePrinter;
};

double Circle::pi = 3.14;

class Triangle : public Shape {
private:
	int height1;
	int a1;
	
public:
	Triangle() { height1 = 0; a1 = 0; }

	Triangle(int height1, int a1) { this->height1 = height1; this->a1 = a1; }

	Triangle(const Triangle& other) { height1 = other.height1; a1 = other.a1; }

	~Triangle() override {}

	double area() const override {
		cout << "The area:" << endl;
		return a1 / 2.0 * height1;
	}

	friend class ShapePrinter;

};

class ShapePrinter {
public:
	int getHeight(const Rectangle& h) { return h.height; }
	int getWidth(const Rectangle& w) { return w.width; }
	int getA(const Triangle& a1) { return a1.a1; }
	int getHeight1(const Triangle& h1) { return h1.height1; }
	double getRadius(const Circle& c) { return c.radius; }
};

class Color {
public:
	int color;
	Color(int color) { this->color = color; }
	~Color() {}
};

class ColoredShape : public Shape, public Color {
};

int main() {
	Circle circle1(3);
	Triangle triangle1(6, 5);
	Rectangle rectangle1(6,5);
	ShapePrinter printer;

	double (Shape:: * areaPtr)() const = &Shape::area;
	
	Shape* shapes[] = { &circle1, &triangle1, &rectangle1 };

	for (Shape* s : shapes) {
		double a = (s->*areaPtr)();
		cout << "area = " << a << endl;
	}

	cout << "Width of Ractangle = " << printer.getWidth(rectangle1) << endl;
}