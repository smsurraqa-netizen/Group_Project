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

class ThemePark
{
private:
	// Private members for ThemePark
	int choice; 
public:
	ThemePark() {
		choice = 0;
	}
	
	// this function displays the main menu of the Theme Park Management System
	void displayMenu() {
		cout << "===================================" << endl;
		cout << " ADVENTUREWORLD MANAGEMENT SYSTEM " << endl;
		cout << "===================================" << endl;
		cout << "1. Register New Visitor" << endl;
		cout << "2. Display Registered Visitors" << endl;
		cout << "3. View Theme Park Attractions" << endl;
		cout << "4. Check Visitor Ride Eligibility" << endl;
		cout << "5. Add Visitor to Ride Queue" << endl;
		cout << "6. Process a Ride Cycle" << endl;
		cout << "7. Update Weather Conditions" << endl;
		cout << "8. Report or Resolve Equipment Malfunction" << endl;
		cout << "9. Display Queue Information" << endl;
		cout << "10. Generate Park Activity Report" << endl;
		cout << "11. Exit" << endl;
		cout << "===================================" << endl;

		cout << "Enter your choice (1-11): ";

		do {
			choice = stoi(getValidNumberInput());
			if (choice < 1 || choice > 11) {
				cout << "Error. Please enter a number between 1 and 11: ";
			}
		} while (choice < 1 || choice > 11);

		system("cls");
		cout << "You Selected Option: " << choice << endl;
		system("pause");

	}
	void handleChoice(int choice);
};


int main()
{
	ThemePark park;
	park.displayMenu();
	return 0;
}