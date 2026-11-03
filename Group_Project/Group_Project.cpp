#include<iostream>
#include<string>
using namespace std;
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
	int getId() const;
	int getAge() const;
	double getHeight() const;
};
int main()
{
	cout << "Hello World6";
	return 0;
}