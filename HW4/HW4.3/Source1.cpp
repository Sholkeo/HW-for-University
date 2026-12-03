#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Person {
private:
	string name;
	int age;
public:
	Person(string name, int age) {
		this->name = name; if (age < 0) {
			throw invalid_argument("Not correct age!");
		}
		this->age = age;
	}

	virtual void printInfo() const = 0;
	void printInfo(const string& prefix) {
		cout << prefix << endl;
	}

	virtual ~Person() {

	}

	string getName() const { return name; }
	int getAge() const { return age; }


	friend const Person& Comparison(const Person& a, const Person& b);
};

class Employee : virtual public Person {
private:
	int money;
public:
	Employee(string name, int age, int money) : Person(name, age) {
		if (money < 0) {
			throw invalid_argument("Not correct money!");
		}
		this->money = money; }

	void printInfo() const override {
		cout << "Info of Employee: " << endl;
		cout << "Money: " << money << endl;
	}

	virtual ~Employee() override {}

	int getMoney() const { return money; }
};

class Student : virtual public Person {
private:
	int averageScore;
public:
	Student(string name, int age, int averageScore) : Person(name, age) {
		if (averageScore < 0) {
			throw invalid_argument("Not correct score!");
		}
		this->averageScore = averageScore; }

	void printInfo() const override {
		cout << "Info of Student: " << endl;
		cout << "Average Score: " << averageScore << endl;
	}

	virtual ~Student() override {}

	int getAvS() const { return averageScore; }
};

class WorkingStudent : public Employee, public Student {
public:
	WorkingStudent(string name, int age, int money, int averageScore) : Person(name, age), Employee(name, age, money),
		Student(name, age, averageScore) {}

	void printInfo() const override {
		cout << "All info of Student: " << endl;
		cout << "Name: " << getName() << endl;
		cout << "Age: " << getAge() << endl;
		cout << "Value of money: " << getMoney() << " $" << endl;
		cout << "Average score: " << getAvS() << endl;
	}

	virtual ~WorkingStudent() override {}
};

const Person& Comparison(const Person& a, const Person& b) {
	return (a.age >= b.age) ? a : b;
};

int main() {
	WorkingStudent ws1("Alex", 21, 2100, 79);

	try {
		Student p1("Zlatan", -12, -30);
		cout << "This won't be printed" << endl;
	}
	catch (const invalid_argument& e) {
		cout << "Error creating student: " << e.what() << endl;
	}

	Student st1("Nikk", 24, 85);

	Person* p = &ws1;
	WorkingStudent* ws = dynamic_cast<WorkingStudent*>(p);
	if (ws) {
		cout << ws->Person::getName() << " is WorkingStudent" << endl;
	}

	Employee* e = dynamic_cast<Employee*>(p);
	if (e) {
		cout << e->getName() << " is Employee" << endl;
	}

	Student* s = dynamic_cast<Student*>(p);
	if (s) {
		cout << s->getName() << " is Student" << endl;
	}

	p->printInfo();
	
	ws1.Person::printInfo("Prefix");

	const Person& o = Comparison(ws1, st1);
	cout << "Older - " << o.getName() << ", Age: " << o.getAge() << endl;

	
	return 0;
}