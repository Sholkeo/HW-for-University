#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

namespace Company {

    class Employee {
    protected:
        string name;
        int id;
        int money;
    public:
        Employee() { name = ""; id = 0; money = 0; }
        Employee(string name, int id, int money) {
            this->name = name; this->id = id; this->money = money;
        }
        Employee(const Employee& other) {
            name = other.name; id = other.id; money = other.money;
        }

        virtual ~Employee() {}

        virtual double calculateBonus() const = 0;

        void setName(string name) { this->name = name; }
        void setId(int id) { this->id = id; }
        void setMoney(int money) {
            if (money < 0) {
                throw invalid_argument("Error");
            }
            this->money = money;
        }

        string getName() const { return name; }
        int getId() const { return id; }
        int getMoney() const { return money; }

        Employee& operator=(int i) {
            if (id != i ) {
                id = i;
            }
            return *this;
        }
    };

    class Manager : public Employee {
    public:
        Manager(string name, int id, int money) : Employee(name, id, money) {}
        double calculateBonus() const override { return money * 2.5; }
    };

    class Developer : public Employee {
    public:
        Developer(string name, int id, int money) : Employee(name, id, money) {}
        double calculateBonus() const override { return money * 1.5; }
    };
    class Intern : public Employee {
    public:
        Intern(string name, int id, int money) : Employee(name, id, money) {}
        double calculateBonus() const override { return money * 0.5; }
    };

}



int main() {
    using namespace Company;
    Manager employee1("Alex", 313, 29750);
    Developer employee2("Ivan", 314, 20000);
    Intern employee3("Max", 315, 10000);

    vector<Employee*> employees;
    employees.push_back(&employee1);
    employees.push_back(&employee2);
    employees.push_back(&employee3);

    double totalBonus = 0;
    for (Employee* employee : employees) {
        if (dynamic_cast<Manager*>(employee)) {
            cout << "Manager: " << employee->getName() << endl;
        }
        else if (dynamic_cast<Developer*>(employee)) {
            cout << "Developer: " << employee->getName() << endl;
        }
        else if (dynamic_cast<Intern*>(employee)) {
            cout << "Intern: " << employee->getName() << endl;
        }
        double bonus = employee->calculateBonus();
        cout << "Bonus: " << bonus << endl;
        totalBonus += bonus;
    }
    cout << "\nTotal bonus: " << totalBonus << endl;

    return 0;
}