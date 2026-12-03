#include <iostream>
#include <string>
using namespace std;

class Shape {
public: 
	virtual void draw() {
		cout << "Drawing Shape" << endl;
	}
	void showDraw() {
		draw();
	}
};

class Circle : public Shape {
public:
	void draw() override {
		cout << "Drawing circle" << endl;
	}

	void onlyCircle() {
		cout << "Only in the Circle" << endl;
	}
};

void callDraw(Shape* shape) {
	if (shape == nullptr) return;
	Circle* circle = dynamic_cast<Circle*>(shape);
	if (circle != nullptr)
	{
		cout << "Succes join in Circle" << endl;
		circle->draw();
		circle->onlyCircle();
	}
	else
	{
		cout << "This is not circle, call base method" << endl;
		shape->draw();
	}
}


int main() {
	Shape s;
	Circle c;

	callDraw(&s);
	callDraw(&c);

	return 0;
}