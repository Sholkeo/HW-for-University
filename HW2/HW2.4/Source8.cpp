#include <iostream>
using namespace std;

class Currency {
protected:
	double amount;
public:
	Currency(double a) : amount(a) {}

	virtual double toUSD() const = 0;
	virtual string getSymbol() const = 0;
	virtual ~Currency() = default;

	double getAmount() const { return amount; }
	virtual operator double() const { return amount; }

	friend ostream& operator<<(ostream& os, const Currency& c);
};

ostream& operator<<(ostream& os, const Currency& c) {
	os << c.amount << " " << c.getSymbol();
	return os;
}

class Euro : public Currency {
public: 
	Euro (double a) : Currency(a) {}
	virtual double toUSD() const override {return amount * 1.10;}

	operator double() const override {return amount;}
	string getSymbol() const override { return "EUR"; }
};

class Pound : public Currency {
public:
	Pound(double a) : Currency(a) {}

	virtual double toUSD() const override {return amount * 1.25;}

	operator double() const override {return amount;}
	string getSymbol() const override { return "GBP"; }
};

class Yen : public Currency {
public:
	Yen(double a) : Currency(a) {}

	virtual double toUSD() const override {return amount * 0.0067;}

	operator double() const override {return amount;}
	string getSymbol() const override { return "JPY"; }
};

int main() {
	Currency* wallet[] = {
		new Euro(100.0),
		new Pound(50.0),
		new Yen(10000.0),
		new Euro(250.0),
		new Yen(30000.0)
	};

	const int size = sizeof(wallet) / sizeof(wallet[0]);

	cout << "Value of wallet" << endl;
	double totalUSD = 0.0;

	for (int i = 0; i < size; i++) {
		cout << "[" << i << "] " << *wallet[i];

		double usd = wallet[i]->toUSD();
		cout << "  →  " << usd << " USD" << endl;

		totalUSD += usd;
	}

	cout << "\n=== Итого ===" << endl;
	cout << "Sum in USD: " << totalUSD << " USD" << endl;
	for (int i = 0; i < size; i++) {
		delete wallet[i];
	}

	return 0;
}