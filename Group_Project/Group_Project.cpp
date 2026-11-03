#include<iostream>
#include<string>
#include<conio.h>
using namespace std;

string getValidStringInput() {
	string input;
	char ch;
	while (true) {
		ch = _getch();
		if (ch == '\r') { // Enter key
			cout << endl;
			break;
		}
		else if (ch == '\b') { // Backspace key
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b"; // Move cursor back, print space, move cursor back again
			}
		}
		else if (isalpha(ch) || ch == ' ') { // Printable character or space
			input += ch;
			cout << ch; // Echo the character to the console
		}
	}
	return input;
}

string getValidNumberInput() {
	string input;
	char ch;
	while (true) {
		ch = _getch();
		if (ch == '\r') { // Enter key
			cout << endl;
			break;
		}
		else if (ch == '\b') { // Backspace key
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b"; // Move cursor back, print space, move cursor back again
			}
		}
		else if (isdigit(ch) || ch == '.') { // Numeric character or decimal point
			input += ch;
			cout << ch; // Echo the character to the console
		}
	}
	return input;
}

class Visitor {
private:
	int visitorID, visitorAge;
	double visitorHeight;
	string visitorName, visitorTicketType;
public:
	Visitor(int id, int age, double height, string name, string ticketType);
	bool isValid() const;
	string determineTicketType() const;
	void displayInfo() const;
	void setId(int id);
	void setAge(int age);
	void setHeight(double height);
	void setName(string name) {
		visitorName = name;
	}
	string  getName() const {
		return visitorName;
	}
	int getId() const {
		return visitorID;
	}
	int getAge() const {
		return visitorAge;
	}
	double getHeight() const {
		return visitorHeight;
	}
};
int main()
{
	int a;
	float b;
	double c;
	string name;
	name = getValidStringInput();
	cout << "This is string: " << name << endl;

	a = stoi(getValidNumberInput());
	cout << "This is number: " << a << endl;

	b = stof(getValidNumberInput());
	cout << "This is float: " << b << endl;

	c = stod(getValidNumberInput());
	cout << "This is double: " << c << endl;
	return 0;
}