#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Item {
protected:
	int id;
	string title;
	int year;

	static int countItem;
public:
	Item() { id = 0; title = ""; year = 0; countItem++; }
	Item(int id, string title, int year) { this->id = id; this->title = title; this->year = year; countItem++;}
	Item(const Item& other) { id = other.id; title = other.title; year = other.year; countItem++;}
	virtual void info() const = 0;
	virtual ~Item() {}

	static int getCountItem() { return countItem; }

	Item& operator=(const Item& other) {
		if (this != &other) {
			id = other.id;
			title = other.title;
			year = other.year;
		}
		return *this;
	}

	char operator[](int index) {
		if (index < 0 || index > title.length()) {
			throw out_of_range("Wrong index");
		}

		return title[index];
	}

	friend void compareYear(const Item& a, const Item& b);
};

int Item::countItem = 0;

void compareYear(const Item& a, const Item& b) {
	if (a.year < b.year) {
		cout << "Older Item: " << endl;
		a.info();
	}
	else if (b.year < a.year) {
		cout << "Older Item: " << endl;
		b.info();
	}
	else {
		cout << "Both items have the same year" << endl;
	}
}

class Book : public Item{
private:
	string author;

	static int countBook;
public:
	Book() : Item() { author = ""; countBook++;  }

	Book(int id, string title, int year, string author) : Item(id, title, year) {
		this->author = author; countBook++;}

	Book(const Book& other) : Item(other) { author = other.author; countBook++; }

	~Book() override {};

	void info() const override {
		cout << "INFO BOOK:" << endl;
		cout << "- Title: " << title << endl;
		cout << "- ID: " << id << endl;
		cout << "- Year: " << year << endl;
		cout << "- Author: " << author << endl;
	}

	static int getCountBook() { return countBook; }

	Book& operator=(const Book& other) {
		if (this != &other) {
			Item::operator=(other);
			author = other.author;
		}

		return *this;
	}
};

int Book::countBook = 0;

class Magazine : public Item {
private:
	int mId;

	static int countMagazine;
public:
	Magazine() : Item() { mId = 0; countMagazine++; }

	Magazine(int id, string title, int year, int mId) : Item(id, title, year) { this->mId = mId; countMagazine++; }

	Magazine(const Magazine& other) : Item(other) { mId = other.mId; countMagazine++; }

	~Magazine() override {}

	void info() const override {
		cout << "INFO MAGAZINE:" << endl;
		cout << "- Title: " << title << endl;
		cout << "- ID: " << id << endl;
		cout << "- Year: " << year << endl;
		cout << "- Magazine number: : " << mId << endl;
	}

	static int getCountMagazine() { return countMagazine; }

	Magazine& operator=(const Magazine& other) {
		if (this != &other) {
			Item::operator=(other);
			mId = other.mId;
		}

		return *this;
	}
};

int Magazine::countMagazine = 0;

class DVD : public Item {
private:
	int time;

	static int countDVD;
public:
	DVD() : Item() { time = 0; countDVD++; }

	DVD(int id, string title, int year, int time) : Item(id, title, year) { this->time = time; countDVD++; }

	DVD(const DVD& other) : Item(other) { time = other.time; countDVD++; }

	~DVD() override {}

	void info() const override {
		cout << "INFO DVD:" << endl;
		cout << "- Title: " << title << endl;
		cout << "- ID: " << id << endl;
		cout << "- Year: " << year << endl;
		cout << "- Duration: : " << time << endl;
	}

	static int getCountDVD() { return countDVD; }

	DVD& operator=(const DVD& other) {
		if (this != &other) {
			Item::operator=(other);
			time = other.time;
		}

		return *this;
	}
};

int DVD::countDVD = 0;

int main() {
	Book book1(1, "Hungry Games", 2008, "S. Colliins");
	Book book2(2, "Harry Poter", 1997, "J. K. Rouling");

	Magazine magazine(3, "Animal", 2011, 25);

	DVD dvd(4, "Deadpool", 2016, 113);

	cout << "-= ALl INFORMATION =-" << endl;
	book1.info();
	cout << endl;

	book2.info();
	cout << endl;

	magazine.info();
	cout << endl;

	dvd.info();
	cout << endl;

	cout << "-= INDEXING =-" << endl;
	cout << "Firs character of Hangry Games: " << book1[0] << endl;
	cout << "Last character of Hangry Games: " << book1[11] << endl;
	cout << endl;

	cout << "-= ASSIGMENT =-" << endl;
	book2 = book1;
	book2.info();
	cout << endl;

	cout << "-= COMPARISON =-" << endl;
	compareYear(book1, dvd);
	cout << endl;

	cout << "-= OJECTS COUNT =-" << endl;
	cout << "- Items: " << Item::getCountItem() << endl;
	cout << "- Books: " << Book::getCountBook() << endl;
	cout << "- DVDs: " << DVD::getCountDVD() << endl;
	cout << "- Magazines: " << Magazine::getCountMagazine() << endl;

	return 0;

}