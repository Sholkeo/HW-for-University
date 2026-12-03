#include <iostream>
#include <string>
using namespace std;

struct Date {
	int day;
	int month;
	int year;
};

enum Priority {
	LOW,
	MEDIUM,
	HIGH
};

string priorityToString(Priority p) {
	switch (p) {
	case LOW:    return "LOW";
	case MEDIUM: return "MEDIUM";
	case HIGH:   return "HIGH";
	default:     return "UNKNOWN";
	}
}

class Task {
protected:
	string title;
	Date createdDate;
	Priority priority;

public:
	Task(string t, Date d, Priority p) : title(t), createdDate(d), priority(p){}

	virtual void showInfo() const {
		cout << "Task" << endl;
		cout << "Title: " << title << endl;
		cout << "Created: " << createdDate.day <<"."
			<< createdDate.month << "." 
			<< createdDate.year << endl;
		cout << "Priority: " << priorityToString(priority) << endl;
	}

	virtual ~Task() = default;
};

class TimedTask : public Task {
private:
	string duration;
public:
	TimedTask(string t, Date d, Priority p, string dur)
		: Task(t, d, p), duration(dur) {
	}
	void showInfo() const override {
		cout << "TimedTask" << endl;

		cout << "Title:    " << title << endl;               
		cout << "Created:  " << createdDate.day << "."
			<< createdDate.month << "."
			<< createdDate.year << endl;
		cout << "Priority: " << priorityToString(priority) << endl;
		cout << "Duration: " << duration << endl;
	}
};

int main() {
	Date today = { 11, 11, 2026 };
	Date tomorrow = { 12, 11, 2026 };

	Task simpleTask("Buy bread", today, LOW);
	TimedTask timedTask("Do a project", tomorrow, HIGH, "4 hour");

	cout << "Line call" << endl;
	simpleTask.showInfo();
	cout << endl;
	timedTask.showInfo();

	cout << "\nPolymorfism" << endl;
	Task* tasks[] = { &simpleTask, &timedTask };
	for (Task* t : tasks) {
		t->showInfo();  
		cout << endl;
	}

	return 0;
}