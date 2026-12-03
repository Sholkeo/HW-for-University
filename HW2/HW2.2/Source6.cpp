#include <iostream>
#include <string>
using namespace std;

class Shape {
private:

public:
	virtual double area() const = 0;

	virtual ~Shape() = default;
};

class Rectangle:public Shape {
protected:
	double height;
	double width;
public:
	Rectangle(double h, double w) : width(w), height(h) {}
	virtual ~Rectangle() = default;

	double area() const override {
		return width * height;
	}

	double getWidth() const { return width; }
	double getHeight() const { return height; }

	void setWidth(double w) { width = w; }
	void setHeight(double h) { height = h; }
};

class Colored {
private:
	string color;
public:
	Colored(string c) : color(c) {}
	virtual ~Colored() = default;

	string getColor() const { return color; }
	void setColor(string c) { color = c; }
};

class ColoredRectangle : public Rectangle, public Colored {
private:
	using Rectangle::setWidth;
	using Rectangle::setHeight;

	friend void info(const ColoredRectangle& cr);
public:
	ColoredRectangle(double h, double w, string c) : Rectangle(h,w), Colored(c) {}
	virtual ~ColoredRectangle() = default;

	double area() const override {
		return Rectangle::area();
	}

};

void info(const ColoredRectangle& cr) {
	cout << "Info: " << endl;
	cout << "Color: " << cr.getColor() << endl;
	cout << "Width: " << cr.getWidth() << endl;
	cout << "Height: " << cr.getHeight() << endl;
	cout << "S: " << cr.area() << endl;
}

int main() {
	ColoredRectangle cr(10.5, 5.0, "Red");
	info(cr);

	Shape* shape1 = &cr;
	Shape* shape2 = new Rectangle(3, 4);

	ColoredRectangle* test1 = dynamic_cast<ColoredRectangle*>(shape1);
	if (test1 != nullptr) {
		cout << "shape1 is ColoredRectangle" << endl;
		cout << "Him color: " << test1->getColor() << endl;
	}
	else {
		cout << "shape1 not is ColoredRectangle" << endl;
	}

	ColoredRectangle* test2 = dynamic_cast<ColoredRectangle*>(shape2);
	if (test2 != nullptr) {
		cout << "shape 2 is ColoredRectangle" << endl;
		cout << "His color: " << test2->getColor() << endl;
	}
	else {
		cout << "shape2 not is ColoredRectangle" << endl;
	}

	delete shape2;

	return 0;
}