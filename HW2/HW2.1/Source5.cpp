#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Vehicle {
private:
	int speed;
	double weight;
	static int objectCount;
public:
	Vehicle(int s, double w) : speed(s), weight(w) {
		objectCount++;
	}

	Vehicle(const Vehicle& other) : speed(other.speed), weight(other.weight) {
		objectCount++;
	}

	virtual ~Vehicle() {
		objectCount--;
	}

	virtual void info() const {
		cout << "Vehicle" << endl;
		cout << "Speed: " << speed << endl;
		cout << "Weight: " << weight << endl;
	}

	static int getCount() {
		return objectCount;
	}

	int getSpeed() const { return speed; }
	double getWeight() const { return weight; }

	friend bool compareByWeight(const Vehicle& a, const Vehicle& b);
};

int Vehicle::objectCount = 0;

bool compareByWeight(const Vehicle& a, const Vehicle& b) {
	cout << "  a.weight = " << a.weight << ", b.weight = " << b.weight << endl;
	return a.weight > b.weight;
}


class Car : public Vehicle {
private: 
	string brand;
public:
	Car(int s, double w, string b): Vehicle(s,w), brand(b) {}

	Car(const Car& other) : Vehicle(other), brand(other.brand) {}

	~Car() override = default;

	virtual void info() const override {
		cout << "Vehicle" << endl;
		cout << "Brand: " << brand << endl;
		cout << "Speed: " << getSpeed() << endl;
		cout << "Weight: " << getWeight() << endl;

	}

	string getBrand() const { return brand; }

	virtual double range() const = 0;
};

class ElectricCar : public Car {
private:
	double batteryCapacity;
public:
	ElectricCar(int s, double w, string b, double bc) : Car(s, w, b), batteryCapacity(bc) {}

	~ElectricCar() override = default;

	void info() const  override {

		cout << "Vehicle" << endl;
		cout << "Brand: " << getBrand() << endl;
		cout << "Battery capacity: " << batteryCapacity << endl;
		cout << "Speed: " << getSpeed() << endl;
		cout << "Weight: " << getWeight() << endl;
		cout << "Range: " << range() << "km" << endl;
	}

	double range() const override {
		return batteryCapacity * 8.0;
	}

	operator double() const {
		return batteryCapacity;
	}

};

int main() {

	Vehicle* v1 = new Vehicle(90, 1200.0);
	Car* c1 = new ElectricCar(220, 2100.0, "Tesla", 75.0);
	Car* c2 = new ElectricCar(180, 1600.0, "Nissan", 40.0);

	cout << "Objects Vehicle: " << Vehicle::getCount() << endl << endl;

	v1->info();
	cout << endl;
	c1->info();
	cout << endl;
	c2->info();
	cout << endl;

	vector<Vehicle*> vehicles = { v1, c1, c2 };
	for (Vehicle* v : vehicles) {
		v->info();          
		cout << endl;
	}

	cout << "Frien function" << endl;
	cout << "v1 и c1 (v1 > c1 of weight?):" << endl;
	bool result = compareByWeight(*v1, *c1);
	cout << "Result: " << (result ? "v1 have more weight" : "v1 low/equal") << endl << endl;

	cout << "c1 и c2 (c1 > c2 of weight?):" << endl;
	result = compareByWeight(*c1, *c2);
	cout << "Result: " << (result ? "c1 have more weight" : "c1 low/equal") << endl << endl;

	cout << "ElectricCar -> double" << endl;
	ElectricCar* ec1 = static_cast<ElectricCar*>(c1);
	ElectricCar* ec2 = static_cast<ElectricCar*>(c2);

	double cap1 = *ec1;  
	double cap2 = static_cast<double>(*ec2); 
	cout << "Battery c1 (Tesla):  " << cap1 << " kWh" << endl;
	cout << "Battery c2 (Nissan): " << cap2 << " kWh" << endl << endl;

	cout << "Correct delete throw Vehicle* " << endl;
	cout << "Objects before delete " << Vehicle::getCount() << endl;

	for (Vehicle* v : vehicles) {
		delete v;   
	}
	vehicles.clear();

	cout << "Objects after delete " << Vehicle::getCount() << endl;

	return 0;
}