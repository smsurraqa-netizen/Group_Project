#include<iostream>
#include<string>
#include<iomanip>
#include<conio.h>
using namespace std;

const int MAX_VISITORS = 30;
const int MAX_QUEUE_SIZE = 30;
const int MAX_RIDES = 6;

enum Weather {
	CLEAR = 1,
	RAIN = 2,
	THUNDERSTORM = 3
};

string weatherName(Weather weather) {
	switch(weather) {
		case CLEAR:
			return "Clear";
		case RAIN:
			return "Rain";
		case THUNDERSTORM:
			return "Thunderstorm";
		default:
			return "Unknown";
	}
}

string getValidStringInput() {
	string input;
	char ch;
	while (true) {
		ch = _getch();
		if (ch == '\r' && !input.empty()) { // Enter key
			cout << endl;
			break;
		}
		else if (ch == '\b') { // Backspace key
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b"; // Move cursor back, print space, move cursor back again
			}
		}
		else if (isalpha(ch) || ch == ' ' && !input.empty()) { // Printable character or space
			input += ch;
			cout << ch; // Echo the character to the console
		}
	}
	return input;
}

int getInterger() {
	string input;
	char ch;
	while (true) {
		ch = _getch();
		if (ch == '\r' && !input.empty()) { // Enter key
			cout << endl;
			break;
		}
		else if (ch == '\b') { // Backspace key
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b"; // Move cursor back, print space, move cursor back again
			}
		}
		else if (isdigit(ch)) { // Numeric character
			input += ch;
			cout << ch; // Echo the character to the console
		}
	}
	return stoi(input);
}

double getDouble() {
	string input;
	char ch;
	while (true) {
		ch = _getch();
		if (ch == '\r' && !input.empty() && input != ".") { // Enter key
			cout << endl;
			break;
		}
		else if (ch == '\b') { // Backspace key
			if (!input.empty()) {
				input.pop_back();
				cout << "\b \b"; // Move cursor back, print space, move cursor back again
			}
		}
		else if (isdigit(ch) || ch == '.' && input.find('.') == string::npos) { // Numeric character or decimal point
			input += ch;
			cout << ch; // Echo the character to the console
		}
	}
	return stod(input);
}

class Visitor {
private:
	int visitorID, visitorAge;
	double visitorHeight;
	string visitorName, visitorTicketType;
public:
	Visitor() {
		visitorID = 0;
		visitorAge = 0;
		visitorHeight = 0.0;
		visitorName = "";
		visitorTicketType = "";
	}
	Visitor(int id, int age, double height, string name) {
		visitorID = id;
		visitorAge = age;
		visitorHeight = height;
		visitorName = name;
		visitorTicketType = determineTicketType();
	}
	bool isValid() const {
		return !visitorName.empty() && visitorAge >= 0 && visitorAge <= 120 && visitorHeight > 0 && visitorHeight <= 250;
	}
	string determineTicketType() const {
		if (visitorAge < 13) 
			return "Child";
		if (visitorAge < 18)
			return "Teen";
		return "Adult";
	}
	void displayInfo() const {
		cout << "Visitor ID:  " << visitorID << endl;
		cout << "Name:        " << visitorName << endl;
		cout << "Age:         " << visitorAge << endl;
		cout << "Height:      " << visitorHeight << " cm" << endl;
		cout << "Ticket Type: " << visitorTicketType << endl;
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
	string getTicketType() const {
		return visitorTicketType;
	}
};

class Ride {
protected:

	string rideID;
	string rideName;
	double minHeight;
	int minAge;
	int capacity;
	int cycleDuration;
	int waitingCount;
	bool isOpen;
	bool equipmentMalfunction;
	int completedAdmissions;
	int queue[MAX_QUEUE_SIZE];
public:
	Ride() {
		rideID = "";
		rideName = "";
		minHeight = 0;
		minAge = 0;
		capacity = 0;
		cycleDuration = 0;
		waitingCount = 0;
		isOpen = true;
		equipmentMalfunction = false;
		completedAdmissions = 0;
		for (int i = 0; i < MAX_QUEUE_SIZE; i++)
		{
			queue[i] = 0;
		}
	}

	Ride(string id, string name, double height, int age, int cap, int duration) {
		rideID = id;
		rideName = name;
		minHeight = height;
		minAge = age;
		capacity = cap;
		cycleDuration = duration;
		waitingCount = 0;
		isOpen = true;
		equipmentMalfunction = false;
		completedAdmissions = 0;
		for (int i = 0; i < MAX_QUEUE_SIZE; i++)
		{
			queue[i] = 0;
		}

	}

	// Getter Functions
	string getRideID() const {
		return rideID;
	}

	string getRideName() const {
		return rideName;
	}

	double getMinHeight() const {
		return minHeight;
	}

	int getMinAge() const {
		return minAge;
	}

	int getCapacity() const {
		return capacity;
	}

	int getCycleDuration() const {
		return cycleDuration;
	}

	int getWaitingCount() const {
		return waitingCount;
	}

	int getCompletedAdmissions() const {
		return completedAdmissions;
	}

	bool getOperatingStatus() const {
		return isOpen;
	}

	bool getEquipmentMalfunction() const {
		return equipmentMalfunction;
	}

	void setEquipmentMalfunction(bool status) {
		equipmentMalfunction = status;
		if (equipmentMalfunction) {
			isOpen = false;
		}
	}

	bool isInQueue(int visitorID) const {
		for (int i = 0;i < waitingCount; i++) {
			if (queue[i] == visitorID) {
				return true;
			}
		}
		return false;
	}

	bool addToQueue(int visitorID) {
		if (!isOpen || visitorID <= 0 || waitingCount >= MAX_QUEUE_SIZE || isInQueue(visitorID)) {
			return false;
		}
		queue[waitingCount] = visitorID;
		waitingCount++;
		return true;
	}

	int processCycle() {
		if (!isOpen || capacity <= 0 || waitingCount == 0) {
			return 0;
		}
		int passengersToRide = waitingCount;
		if (passengersToRide > capacity) {
			passengersToRide = capacity;
		}
		for (int i = passengersToRide; i < waitingCount; i++) {
			queue[i - passengersToRide] = queue[i];
		}
		waitingCount -= passengersToRide;
		for (int i = waitingCount; i < MAX_QUEUE_SIZE; i++) {
			queue[i] = 0;
		}
		recordAdmission(passengersToRide);
		return passengersToRide;
	}

	// Display Ride Information
	void displayRideInfo() const {
		cout << "Ride ID              : " << rideID << endl;
		cout << "Ride Name            : " << rideName << endl;
		cout << "Minimum Age          : " << minAge << endl;
		cout << "Minimum Height       : " << minHeight << endl;
		cout << "Capacity             : " << capacity << endl;
		cout << "Cycle Duration       : " << cycleDuration << endl;
		cout << "Waiting Visitors     : " << waitingCount << endl;
		cout << "Completed Admissions : " << completedAdmissions << endl;
		if (isOpen) {
			cout << "Status               : OPEN" << endl;
		}
		else {
			cout << "Status               : CLOSED" << endl;
		}
	}

	bool isRideOpen() const {
		return isOpen;
	}

	bool checkEligibility(int age, double height) const {
		return age >= minAge && height >= minHeight;
	}

	void updateWaitingCount(int count) {
		if (count >= 0 && count <= MAX_QUEUE_SIZE) {
			waitingCount = count;
		}
	}

	void updateOperatingStatus(bool status) {
		if (equipmentMalfunction) {
			isOpen = false;
		}
		else {
			isOpen = status;
		}
	}

	void recordAdmission(int count) {
		if (count > 0) {
			completedAdmissions += count;
		}
	}
	
};

class ThrillRide : public Ride {
public:
	ThrillRide() : Ride() {

	}

	ThrillRide(string id, string name, double height, int age, int cap, int duration)
		: Ride(id, name, height, age, cap, duration) {

	}

	void displaySafetyMessage() const {
		cout << "Thrill Ride Safety:" << endl;
		cout << "\t1. Make sure your safety restraints are secured." << endl;
		cout << "\t2. Follow all ride operation instrustions. " << endl;
	}

	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};


class WaterRide : public Ride {
public:
	WaterRide() : Ride() {

	}


	WaterRide(string id, string name, double height, int age, int cap, int duration)
		: Ride(id, name, height, age, cap, duration) {

	}

	void displaySafetyMesage() const {
		cout << "Water Ride Safety:" << endl;
		cout << "\t1. Remain seated during the ride." << endl;
		cout << "\t2. Follow all ride operation instrustions. " << endl;
	}

	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};

class FamilyRide : public Ride {
public:
	FamilyRide() : Ride() {

	}


	FamilyRide(string id, string name, int cap, int duration)
		: Ride(id, name, 0.0, 0, cap, duration) {

	}

	void displaySafetyMesage() const {
		cout << "Family Ride Safety:" << endl;
		cout << "\t1. Enjoy your ride and remain seated." << endl;
		cout << "\t2. Follow all ride operation instrustions. " << endl;
	}
  
	bool checkFamilyEligibility(int age, double height) const {
		return age >= 0 && height > 0;
	}
		 
	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};

// Class to manage the theme park system
class ThemePark {
private:
	// Private members for ThemePark
	int choice;
	Visitor visitors[MAX_VISITORS];
	int visitorCount;
	int nextVisitorID;
	int totalDeniedRequests;
	Weather currentWeather;

	// Six ride objects
	ThrillRide dragonCoaster{ "T01", "Dragon Coaster", 140, 12, 12, 4 };
	ThrillRide skyDropTower{ "T02", "Sky Drop Tower", 130, 10, 8, 3 };
	WaterRide splashMountain{ "W01", "Splash Mountain", 120, 8, 10, 5 };
	WaterRide riverRapids{ "W02", "River Rapids", 110, 7, 8, 6 };
	FamilyRide magicCarousel{ "F01", "Magic Carousel", 20, 3 };
	FamilyRide adventureTrain{ "F02", "Advanture Train", 24, 5 };
public:

	// Default constructor
	ThemePark() {
		choice = 0;
		visitorCount = 0;
		nextVisitorID = 1;
		totalDeniedRequests = 0;
		currentWeather = CLEAR;
	}

	int findVisitor(int id) {
		for (int i = 0; i < visitorCount; i++) {
			if (visitors[i].getId() == id) {
				return i;
			}
		}
		return -1;
	}

	Ride& getRide(int number) {
		switch (number) {
		case 1: return dragonCoaster;
		case 2: return skyDropTower;
		case 3: return splashMountain;
		case 4: return riverRapids;
		case 5: return magicCarousel;
		case 6: return adventureTrain;
		}
	}

	void registerVisitor() {
		if (visitorCount >= MAX_VISITORS) {
			cout << "Maximum visitor limit reached. Cannot registor more visitors." << endl;
			return;
		}

		string name;
		int age;
		double height;

		cout << "Enter visitor information" << endl << endl;
		cout << "Enter full name: ";
		name = getValidStringInput();
		cout << "Enter age: ";
		age = getInterger();
		cout << "Enter height: ";
		height = getDouble();

		Visitor newVisitor(nextVisitorID, age, height, name);

		if (!newVisitor.isValid()) {
			cout << "Invalid visitor information. Registration failed." << endl;
			return;
		}

		visitors[visitorCount++] = newVisitor;

		cout << "Visitor registered successfully." << endl;
		cout << "Assigned Visitor ID: " << newVisitor.getId() << endl;
		nextVisitorID++;
	}

	void displayRegisteredVisitors() {
		if (visitorCount == 0) {
			cout << "No Registered Visitor Found, Thnaks You!" << endl;
			return;
		}
		int count = 0;
		while (count < visitorCount) {
			cout << "===================================" << endl;
			visitors[count++].displayInfo();
			cout << "===================================" << endl;
			cout << endl;
		}
	}


	void displayAttractions() {
		cout << "\n";
		cout << "========================================================================================================\n";
		cout << "                                      THEME PARK ATTRACTIONS\n";
		cout << "========================================================================================================\n";

		cout << left
			<< setw(8) << "ID"
			<< setw(22) << "Ride Name"
			<< setw(12) << "Category"
			<< setw(10) << "Min Age"
			<< setw(14) << "Min Height"
			<< setw(10) << "Capacity"
			<< setw(12) << "Duration"
			<< "Status" << endl;

		cout << "--------------------------------------------------------------------------------------------------------\n";

		cout << setw(8) << dragonCoaster.getRideID()
			<< setw(22) << dragonCoaster.getRideName()
			<< setw(12) << "Thrill"
			<< setw(10) << dragonCoaster.getMinAge()
			<< setw(14) << dragonCoaster.getMinHeight()
			<< setw(10) << dragonCoaster.getCapacity()
			<< setw(12) << dragonCoaster.getCycleDuration()
			<< (dragonCoaster.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << setw(8) << skyDropTower.getRideID()
			<< setw(22) << skyDropTower.getRideName()
			<< setw(12) << "Thrill"
			<< setw(10) << skyDropTower.getMinAge()
			<< setw(14) << skyDropTower.getMinHeight()
			<< setw(10) << skyDropTower.getCapacity()
			<< setw(12) << skyDropTower.getCycleDuration()
			<< (skyDropTower.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << setw(8) << splashMountain.getRideID()
			<< setw(22) << splashMountain.getRideName()
			<< setw(12) << "Water"
			<< setw(10) << splashMountain.getMinAge()
			<< setw(14) << splashMountain.getMinHeight()
			<< setw(10) << splashMountain.getCapacity()
			<< setw(12) << splashMountain.getCycleDuration()
			<< (splashMountain.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << setw(8) << riverRapids.getRideID()
			<< setw(22) << riverRapids.getRideName()
			<< setw(12) << "Water"
			<< setw(10) << riverRapids.getMinAge()
			<< setw(14) << riverRapids.getMinHeight()
			<< setw(10) << riverRapids.getCapacity()
			<< setw(12) << riverRapids.getCycleDuration()
			<< (riverRapids.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << setw(8) << magicCarousel.getRideID()
			<< setw(22) << magicCarousel.getRideName()
			<< setw(12) << "Family"
			<< setw(10) << magicCarousel.getMinAge()
			<< setw(14) << magicCarousel.getMinHeight()
			<< setw(10) << magicCarousel.getCapacity()
			<< setw(12) << magicCarousel.getCycleDuration()
			<< (magicCarousel.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << setw(8) << adventureTrain.getRideID()
			<< setw(22) << adventureTrain.getRideName()
			<< setw(12) << "Family"
			<< setw(10) << adventureTrain.getMinAge()
			<< setw(14) << adventureTrain.getMinHeight()
			<< setw(10) << adventureTrain.getCapacity()
			<< setw(12) << adventureTrain.getCycleDuration()
			<< (adventureTrain.isRideOpen() ? "OPEN" : "CLOSED") << endl;

		cout << "========================================================================================================\n";
	}

	void checkVisitorEligibility() {
		displayAttractions();
		cout << endl << endl;
		cout << "Check Visitor Ride Eligibility" << endl;
		int visitorID, rideNumber;
		cout << "Enter Visitor ID: ";
		visitorID = getInterger();
		int visitorIndex = findVisitor(visitorID);
		if (visitorIndex == -1) {
			cout << "Visitor not found." << endl;
			return;
		}
		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();
		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		Ride& selectedRide = getRide(rideNumber);

		if (!selectedRide.isRideOpen()) {
			cout << "Access Denied: The selected ride is currently closed." << endl;
			totalDeniedRequests++;
			return;
		}

		if (selectedRide.checkEligibility(visitors[visitorIndex].getAge(), visitors[visitorIndex].getHeight())) {
			cout << "Access Granted: Visitor is eligible for " << selectedRide.getRideName() << "." << endl;
		}
		else {
			cout << "Access Denied: Visitor does not meet the ride requirements." << endl;
			totalDeniedRequests++;
		}
	}

	void addVisitorToRideQueue() {
		int visitorID, rideNumber;

		cout << "===========================================" << endl;
		cout << "         ADD VISITOR TO RIDE QUEUE" << endl;
		cout << "===========================================" << endl;

		cout << "Enter Visitor ID: ";
		visitorID = getInterger();

		int visitorIndex = findVisitor(visitorID);
		if (visitorIndex == -1) {
			cout << "Visitor not found." << endl;
			totalDeniedRequests++;
			return;
		}

		cout << endl;
		displayAttractions();
		cout << endl;

		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();

		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		Ride& selectedRide = getRide(rideNumber);

		if (!selectedRide.isRideOpen()) {
			cout << "Access Denied: The selected ride is currently closed." << endl;
			totalDeniedRequests++;
			return;
		}

		if (!selectedRide.checkEligibility(visitors[visitorIndex].getAge(), visitors[visitorIndex].getHeight())) {
			cout << "Access Denied: Visitor does not meet the ride requirements." << endl;
			totalDeniedRequests++;
			return;
		}

		if (selectedRide.isInQueue(visitorID)) {
			cout << "Visitor is already in the queue for this ride." << endl;
			totalDeniedRequests++;
			return;
		}

		if (selectedRide.getWaitingCount() >= MAX_QUEUE_SIZE) {
			cout << "Access Denied: The queue for this ride is full." << endl;
			totalDeniedRequests++;
			return;
		}

		int estimatedWaitingTime = (selectedRide.getWaitingCount() / selectedRide.getCapacity()) * selectedRide.getCycleDuration();

		if (selectedRide.addToQueue(visitorID)) {
			cout << endl;
			cout << "Visitor added to queue successfully!" << endl << endl;
			cout << "Visitor Name           : " << visitors[visitorIndex].getName() << endl;
			cout << "Ride Name              : " << selectedRide.getRideName() << endl;
			cout << "Estimated Waiting Time : " << estimatedWaitingTime << " minutes" << endl;
			cout << "Total Waiting Visitors : " << selectedRide.getWaitingCount() << endl << endl;
		}
	}

	void processRideCycle() {
		int rideNumber;
		
		cout << "===========================================" << endl;
		cout << "          PROCESS A RIDE CYCLE" << endl;
		cout << "===========================================" << endl;

		cout << endl;
		displayAttractions();
		cout << endl;

		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();

		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		Ride& selectedRide = getRide(rideNumber);

		if (!selectedRide.isRideOpen()) {
			cout << "Cannot process ride cycle: The selected ride is currently closed." << endl;
			return;
		}

		if (selectedRide.getWaitingCount() == 0) {
			cout << "No visitors in the queue for this ride." << endl;
			return;
		}

		int passengersProcessed = selectedRide.processCycle();

		cout << endl;
		cout << "Ride Cycle Completed Successfully!" << endl;
		cout << "Ride Name                  : " << selectedRide.getRideName() << endl;
		cout << "Passenger Completed Ride   : " << passengersProcessed << endl;
		cout << "Remaining Waiting Visitors : " << selectedRide.getWaitingCount() << endl;
		cout << "Total Completed Admissions : " << selectedRide.getCompletedAdmissions() << endl;
		cout << endl;
	}

	void updateRideStatus() {
		dragonCoaster.updateOperatingStatus(!dragonCoaster.mustCloseForWeather(currentWeather));
		skyDropTower.updateOperatingStatus(!skyDropTower.mustCloseForWeather(currentWeather));
		splashMountain.updateOperatingStatus(!splashMountain.mustCloseForWeather(currentWeather));
		riverRapids.updateOperatingStatus(!riverRapids.mustCloseForWeather(currentWeather));
		magicCarousel.updateOperatingStatus(!magicCarousel.mustCloseForWeather(currentWeather));
		adventureTrain.updateOperatingStatus(!adventureTrain.mustCloseForWeather(currentWeather));
	}

	void updateWeatherConditions() {
		int weatherChoice;

		cout << "===========================================" << endl;
		cout << "         UPDATE WEATHER CONDITIONS" << endl;
		cout << "===========================================" << endl;

		cout << "Select Weather Condition:" << endl;
		cout << "1. Clear" << endl;
		cout << "2. Rain" << endl;
		cout << "3. Thunderstorm" << endl;
		cout << "Enter your choice (1-3): ";
		do {
			weatherChoice = getInterger();
			if (weatherChoice < 1 || weatherChoice > 3) {
				cout << "Invalid choice. Enter between 1-3: ";
			}
		} while (weatherChoice < 1 || weatherChoice > 3);
		currentWeather = static_cast<Weather>(weatherChoice);
		
		updateRideStatus();

		cout << endl;
		cout << "Weather condition updated to: " << weatherName(currentWeather) << endl;

		if (currentWeather == THUNDERSTORM) {
			cout << "Wearing: All rides are CLOSED!" << endl;
		}
		else {
			cout << "Rides without equipment problems can operate." << endl;
	
		}

		cout << endl;
	}
	
	// this function displays the main menu of the Theme Park Management System
	void displayMenu() {
		cout << "===========================================" << endl;
		cout << " ADVENTUREWORLD MANAGEMENT SYSTEM " << endl;
		cout << "===========================================" << endl;
		cout << "1.  Register New Visitor" << endl;
		cout << "2.  Display Registered Visitors" << endl;
		cout << "3.  View Theme Park Attractions" << endl;
		cout << "4.  Check Visitor Ride Eligibility" << endl;
		cout << "5.  Add Visitor to Ride Queue" << endl;
		cout << "6.  Process a Ride Cycle" << endl;
		cout << "7.  Update Weather Conditions" << endl;
		cout << "8.  Report or Resolve Equipment Malfunction" << endl;
		cout << "9.  Display Queue Information" << endl;
		cout << "10. Generate Park Activity Report" << endl;
		cout << "11. Exit" << endl;
		cout << "===========================================" << endl;

		cout << "Enter your choice (1-11): ";

		do {
			choice = getInterger();
			if (choice < 1 || choice > 11) {
				cout << "Error. Please enter a number between 1 and 11: ";
			}
		} while (choice < 1 || choice > 11);

		system("cls");

	}

	void pauseCls() {
		cout << endl << endl;
		system("pause");
		system("cls");
	}

	void run() {
		while (true) {
			displayMenu();
			switch (choice) {
			case 1:
				registerVisitor(); // create this function in the visitor class
				pauseCls();
				break;
			case 2:
				displayRegisteredVisitors(); // Display Registered Visitors
				pauseCls();
				break;
			case 3:
				// View Theme Park Attractions
				displayAttractions();
				pauseCls();
				break;
			case 4:
				checkVisitorEligibility(); // Check Visitor Ride Eligibility
				pauseCls();
				break;
			case 5:
				addVisitorToRideQueue(); // Add Visitor to Ride Queue
				pauseCls();
				break;
			case 6:
				processRideCycle(); // Process a Ride Cycle
				pauseCls();
				break;
			case 7:
				updateWeatherConditions(); // Update Weather Conditions
				pauseCls();
				break;
			case 8:
				// Report or Resolve Equipment Malfunction
				break;
			case 9:
				// Display Queue Information
				break;
			case 10:
				// Generate Park Activity Report
				break;
			case 11:
				cout << "Exiting the system. Goodbye!" << endl;
				pauseCls();
				return; // Exit the loop and terminate the program
			default:
				cout << "Invalid choice. Please try again." << endl;
			}
		}

		
	}

	
};

// Main function to run the Theme Park Management System
int main()
{
	ThemePark park;
	park.run();
	return 0;
}