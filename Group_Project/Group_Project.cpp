/* Park Management System
This is a simple park management system that allows users to manage visitors and rides. */
#include<iostream>
#include<string>
#include<iomanip>
#include<conio.h>

using namespace std;

// Constants Visitor and Ride Limits
const int MAX_VISITORS = 30;
const int MAX_QUEUE_SIZE = 30;
const int MAX_RIDES = 6;

// Enum for Weather Conditions
enum Weather {
	CLEAR = 1,
	RAIN = 2,
	THUNDERSTORM = 3
};


void welcomeMessage() {
	cout << endl << endl << endl << endl << endl << endl << endl << endl << endl << endl;
	cout << "\t\t\t=======================================================================" << endl;
	cout << "                                                                       " << endl;
	cout << "\t\t\t\t  W     W  EEEEE  L       CCCCC  OOOOO  M     M  EEEEE                 " << endl;
	cout << "\t\t\t\t  W     W  E      L      C      O     O MM   MM  E                     " << endl;
	cout << "\t\t\t\t  W  W  W  EEEE   L      C      O     O M M M M  EEEE                  " << endl;
	cout << "\t\t\t\t  W W W W  E      L      C      O     O M  M  M  E                     " << endl;
	cout << "\t\t\t\t   W   W   EEEEE  LLLLL   CCCCC  OOOOO  M     M  EEEEE                 " << endl;
	cout << "                                                                       " << endl << endl << endl;
	cout << "\t\t\t\t                TO ADVENTUREWORLD THEME PARK                        " << endl;
	cout << "                                                                       " << endl;
	cout << "\t\t\t\t                 MANAGEMENT & SAFETY SYSTEM                          " << endl;
	cout << "                                                                       " << endl;
	cout << "\t\t\t=======================================================================" << endl;
	cout << endl << endl << endl;
}


// Function to convert Weather enum to string
string weatherName(Weather weather) {
	switch (weather) {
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


// Function to get valid string input from the user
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


// Function to get valid integer input from the user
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
	// Convert the input string to an integer
	try {
		return stoi(input);
	}
	// Handle the case where the input is too large to convert to an integer
	catch (const out_of_range&) {
		cout << "Number is too large. Please try again: ";
		return getInterger();
	}
}

// Function to get valid double input from the user also handles decimal points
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

	// Convert the input string to a double and handle out_of_range exception
	try {
		return stod(input); // Convert the input string to a double
	}
	catch (const out_of_range&) { // Handle the case where the input is too large to convert to a double
		cout << "Number is too large. Please try again: ";
		return getDouble();
	}
}

// Visitor Class
class Visitor {
private: // Private members for Visitor
	int visitorID, visitorAge;
	double visitorHeight;
	string visitorName, visitorTicketType;
public:
	// Default constructor
	Visitor() {
		visitorID = 0;
		visitorAge = 0;
		visitorHeight = 0.0;
		visitorName = "";
		visitorTicketType = "";
	}
	// Parameterized constructor
	Visitor(int id, int age, double height, string name) {
		visitorID = id;
		visitorAge = age;
		visitorHeight = height;
		visitorName = name;
		visitorTicketType = determineTicketType();
	}

	// Getter Functions
	// 
	// Function to check if the visitor information is valid according to Age and Height limits
	bool isValid() const {
		return !visitorName.empty() && visitorAge >= 0 && visitorAge <= 120 && visitorHeight > 0 && visitorHeight <= 250;
	}

	// Function to determine the ticket type based on the visitor's age
	string determineTicketType() const {
		if (visitorAge < 13)
			return "Child";
		if (visitorAge < 18)
			return "Teen";
		return "Adult";
	}

	// Function to display visitor information
	void displayInfo() const {
		cout << "Visitor ID:  " << visitorID << endl;
		cout << "Name:        " << visitorName << endl;
		cout << "Age:         " << visitorAge << endl;
		cout << "Height:      " << visitorHeight << " cm" << endl;
		cout << "Ticket Type: " << visitorTicketType << endl;
	}

	// Getter functions for visitor attributes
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


// Ride Class to manage the rides in the theme park
class Ride {

	// Protected members for Ride to allow access in derived classes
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

	// Default constructor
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
			queue[i] = 0; // Initialize queue with 0
		}
	}

	// Parameterized constructor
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
			queue[i] = 0; // Initialize queue with 0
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
	// Function to get the ID of a visitor in the queue
	int getQueueVisitorID(int index) const {
		if (index >= 0 && index < waitingCount) {
			return queue[index];
		}
		return -1; // Invalid index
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

	// This function sets the equipment malfunction status and closes the ride if there is a malfunction
	void setEquipmentMalfunction(bool status) {
		equipmentMalfunction = status;
		if (equipmentMalfunction) {
			isOpen = false;
		}
	}

	// Function to check if a visitor is already in the queue
	bool isInQueue(int visitorID) const {
		for (int i = 0;i < waitingCount; i++) {
			if (queue[i] == visitorID) {
				return true;
			}
		}
		return false;
	}


	// Function to add a visitor to the queue if the ride is open and the visitor is eligible
	bool addToQueue(int visitorID) {
		// Check if the ride is open, visitor ID is valid, and the queue is not full
		if (!isOpen || visitorID <= 0 || waitingCount >= MAX_QUEUE_SIZE || isInQueue(visitorID)) {
			return false;
		}
		// Add visitor to the queue
		queue[waitingCount] = visitorID;
		waitingCount++;
		return true;
	}

	// Function to process a ride cycle, admitting visitors from the queue based on the ride's capacity
	int processCycle() {
		// Check if the ride is open, has capacity, and there are visitors waiting
		if (!isOpen || capacity <= 0 || waitingCount == 0) {
			return 0;
		}
		int passengersToRide = waitingCount;  // Number of passengers to admit is the number of waiting visitors

		// If the number of waiting visitors exceeds the ride's capacity, limit it to the capacity
		if (passengersToRide > capacity) {
			passengersToRide = capacity;
		}

		// Shift the remaining visitors in the queue forward after admitting passengers
		for (int i = passengersToRide; i < waitingCount; i++) {
			queue[i - passengersToRide] = queue[i];
		}
		waitingCount -= passengersToRide; // Update the waiting count after admitting passengers

		// Clear the remaining slots in the queue after processing the cycle
		for (int i = waitingCount; i < MAX_QUEUE_SIZE; i++) {
			queue[i] = 0;  // Reset the queue slots to 0
		}

		// Record the number of passengers admitted in this cycle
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

		// Display the operating status of the ride
		if (isOpen) {
			cout << "Status               : OPEN" << endl;
		}
		else {
			cout << "Status               : CLOSED" << endl;
		}
	}


	// Function to check if the ride is open
	bool isRideOpen() const {
		return isOpen;
	}


	// Function to check if a visitor meets the eligibility criteria for the ride
	bool checkEligibility(int age, double height) const {
		return age >= minAge && height >= minHeight;
	}


	// Function to update the waiting count for the ride, ensuring it stays within valid limits
	void updateWaitingCount(int count) {

		// Ensure the waiting count is within valid limits
		if (count >= 0 && count <= MAX_QUEUE_SIZE) {
			waitingCount = count;
		}
	}

	// Function to update the operating status of the ride based on equipment malfunction conditions
	void updateOperatingStatus(bool status) {
		if (equipmentMalfunction) {
			isOpen = false;
		}
		else {
			isOpen = status;
		}
	}

	// Function to record the number of completed admissions for the ride
	void recordAdmission(int count) {
		if (count > 0) {
			completedAdmissions += count; // update the completed admissions count after a successful ride cycle
		}
	}

};


// Derived classes for different types of rides
class ThrillRide : public Ride {
public:
	// Default constructor
	ThrillRide() : Ride() {

	}

	// Parameterized constructor
	ThrillRide(string id, string name, double height, int age, int cap, int duration)
		: Ride(id, name, height, age, cap, duration) {

	}

	// Function to display safety message specific to thrill rides
	void displaySafetyMessage() const {
		cout << "Thrill Ride Safety:" << endl;
		cout << "\t1. Make sure your safety restraints are secured." << endl;
		cout << "\t2. Follow all ride operation instructions. " << endl;
	}

	// Function to determine if the ride must close due to weather conditions
	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};

// Derived class for Water Rides
class WaterRide : public Ride {
public:

	// Default constructor
	WaterRide() : Ride() {

	}

	// Parameterized constructor
	WaterRide(string id, string name, double height, int age, int cap, int duration)
		: Ride(id, name, height, age, cap, duration) {

	}

	// Function to display safety message specific to water rides
	void displaySafetyMessage() const {
		cout << "Water Ride Safety:" << endl;
		cout << "\t1. Remain seated during the ride." << endl;
		cout << "\t2. Follow all ride operation instructions. " << endl;
	}

	// 
	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};


//
class FamilyRide : public Ride {
public:

	//
	FamilyRide() : Ride() {

	}

	//
	FamilyRide(string id, string name, int cap, int duration)
		: Ride(id, name, 0.0, 0, cap, duration) {

	}

	// Function to display safety message specific to family rides
	void displaySafetyMessage() const {
		cout << "Family Ride Safety:" << endl;
		cout << "\t1. Enjoy your ride and remain seated." << endl;
		cout << "\t2. Follow all ride operation instructions. " << endl;
	}

	// Function to check if a visitor meets the eligibility criteria for family rides
	bool checkFamilyEligibility(int age, double height) const {
		return age >= 0 && height > 0;
	}

	// Function to determine if the ride must close due to weather conditions
	bool mustCloseForWeather(Weather weather) const {
		return weather == THUNDERSTORM;
	}
};

// Class to manage all the operations of the theme park system 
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
	FamilyRide adventureTrain{ "F02", "Adventure Train", 24, 5 };
public:

	// Default constructor
	ThemePark() {
		choice = 0;
		visitorCount = 0;
		nextVisitorID = 1;
		totalDeniedRequests = 0;
		currentWeather = CLEAR;
	}

	// Function to find a visitor by ID and return the index in the visitors array
	int findVisitor(int id) {
		for (int i = 0; i < visitorCount; i++) {
			if (visitors[i].getId() == id) {
				return i; // Return the index of the visitor if found
			}
		}
		return -1;
	}

	// Function to get a reference to a ride object based on the ride number
	Ride& getRide(int number) {
		switch (number) { // Return the corresponding ride object based on the ride number
		case 1: return dragonCoaster;
		case 2: return skyDropTower;
		case 3: return splashMountain;
		case 4: return riverRapids;
		case 5: return magicCarousel;
		case 6: return adventureTrain;
		}
	}

	// Function to register a new visitor in the theme park system
	void registerVisitor() {
		if (visitorCount >= MAX_VISITORS) {  // Check if the maximum visitor limit has been reached
			cout << "Maximum visitor limit reached. Cannot registor more visitors." << endl;
			return;
		}

		// Prompt the user to enter visitor information
		string name;
		int age;
		double height;

		// Get visitor information from the user
		cout << "Enter visitor information" << endl << endl;
		cout << "Enter full name: ";
		name = getValidStringInput();
		cout << "Enter age: ";
		age = getInterger();
		cout << "Enter height: ";
		height = getDouble();

		Visitor newVisitor(nextVisitorID, age, height, name);

		// Check if the visitor information is valid before registering
		if (!newVisitor.isValid()) {
			cout << "Invalid visitor information. Registration failed." << endl;
			return;
		}

		// Add the new visitor to the visitors array and increment the visitor count
		visitors[visitorCount++] = newVisitor;

		// Display a success message with the assigned visitor ID
		cout << "Visitor registered successfully." << endl;
		cout << "Assigned Visitor ID: " << newVisitor.getId() << endl;
		nextVisitorID++;
	}

	// Function to display all registered visitors in the theme park system
	void displayRegisteredVisitors() {
		if (visitorCount == 0) { // Check if there are any registered visitors
			cout << "No Registered Visitor Found, Thnak You!" << endl;
			return;
		}

		// Display the header for the registered visitors list
		int count = 0;
		while (count < visitorCount) {
			cout << "===================================" << endl;
			visitors[count++].displayInfo();
			cout << "===================================" << endl;
			cout << endl;
		}
	}


	// Function to display all attractions in the theme park system
	void displayAttractions() {
		cout << "\n";
		cout << "========================================================================================================\n";
		cout << "                                      THEME PARK ATTRACTIONS\n";
		cout << "========================================================================================================\n";

		// Display the header for the attractions list using setw for formatting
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


		// Display information for each ride in the theme park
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

	// Function to display safety messages for a specific ride based on the ride number
	void displaySafetyMessages(int rideNum) {

		// Display the header for the safety messages section
		cout << endl << endl;
		cout << "==========================================================" << endl;
		cout << "                    SAFETY MESSAGES" << endl;
		cout << "==========================================================" << endl;
		
		// Use a switch statement to display the appropriate safety message based on the ride number
		switch (rideNum) {
			case 1:
				skyDropTower.displaySafetyMessage();
				break;
			case 2:
				dragonCoaster.displaySafetyMessage();
				break;
			case 3:
				splashMountain.displaySafetyMessage();
				break;
			case 4:
				riverRapids.displaySafetyMessage();
				break;
			case 5:
				magicCarousel.displaySafetyMessage();
				break;
			case 6:
				adventureTrain.displaySafetyMessage();
				break;
			default:
				cout << "Invalid ride number. No safety messages available." << endl;
				break;

		}
		cout << "==========================================================" << endl;
		cout << endl << endl;
	}

	// Function to check if a visitor is eligible for a specific ride based on age and height
	void checkVisitorEligibility() {

		// Display the list of attractions to the user
		displayAttractions();
		cout << endl << endl;

		cout << "Check Visitor Ride Eligibility" << endl;

		// Prompt the user to enter the visitor ID and ride number for eligibility check
		int visitorID, rideNumber;
		cout << "Enter Visitor ID: ";
		visitorID = getInterger();
		int visitorIndex = findVisitor(visitorID);  // Find the index

		// Check if the visitor exists in the system
		if (visitorIndex == -1) {
			cout << "Visitor not found." << endl;
			return;
		}

		// Prompt the user to enter the ride number and validate it against the maximum number of rides
		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();
		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		// Get a reference to the selected ride based on the ride number
		Ride& selectedRide = getRide(rideNumber);

		// Check if the selected ride is open before checking eligibility
		if (!selectedRide.isRideOpen()) {
			cout << "Access Denied: The selected ride is currently closed." << endl;
			totalDeniedRequests++;
			return;
		}

		// Check if the visitor meets the eligibility criteria for the selected ride
		if (selectedRide.checkEligibility(visitors[visitorIndex].getAge(), visitors[visitorIndex].getHeight())) {
			cout << "Access Granted: Visitor is eligible for " << selectedRide.getRideName() << "." << endl;
			displaySafetyMessages(rideNumber);
		}
		else {
			cout << "Access Denied: Visitor does not meet the ride requirements." << endl;
			totalDeniedRequests++;
		}
	}

	// Function to add a visitor to the queue for a specific ride
	void addVisitorToRideQueue() {
		int visitorID, rideNumber;

		cout << "===========================================" << endl;
		cout << "         ADD VISITOR TO RIDE QUEUE" << endl;
		cout << "===========================================" << endl;

		// Prompt the user to enter the visitor ID and ride number
		cout << "Enter Visitor ID: ";
		visitorID = getInterger();

		// Find the index of the visitor in the visitors array based on the provided visitor ID
		int visitorIndex = findVisitor(visitorID);
		if (visitorIndex == -1) {
			cout << "Visitor not found." << endl;
			totalDeniedRequests++;
			return;
		}

		// Display the list of attractions to the user
		cout << endl;
		displayAttractions();
		cout << endl;

		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();

		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		// Get a reference to the selected ride based on the ride number
		Ride& selectedRide = getRide(rideNumber);

		// Check if the selected ride is open before adding the visitor to the queue
		if (!selectedRide.isRideOpen()) {
			cout << "Access Denied: The selected ride is currently closed." << endl;
			totalDeniedRequests++;
			return;
		}

		// Check if the visitor meets the eligibility criteria for the selected ride
		if (!selectedRide.checkEligibility(visitors[visitorIndex].getAge(), visitors[visitorIndex].getHeight())) {
			cout << "Access Denied: Visitor does not meet the ride requirements." << endl;
			totalDeniedRequests++;
			return;
		}

		// Check if the visitor is already in the queue for the selected ride
		if (selectedRide.isInQueue(visitorID)) {
			cout << "Visitor is already in the queue for this ride." << endl;
			totalDeniedRequests++;
			return;
		}

		// Check if the queue for the selected ride is full before adding the visitor
		if (selectedRide.getWaitingCount() >= MAX_QUEUE_SIZE) {
			cout << "Access Denied: The queue for this ride is full." << endl;
			totalDeniedRequests++;
			return;
		}

		// Calculate the estimated waiting time based on the number of visitors in the queue, ride capacity, and cycle duration
		int estimatedWaitingTime = (selectedRide.getWaitingCount() / selectedRide.getCapacity()) * selectedRide.getCycleDuration();

		// Attempt to add the visitor to the queue for the selected ride
		if (selectedRide.addToQueue(visitorID)) {
			cout << endl;
			cout << "Visitor added to queue successfully!" << endl << endl;
			cout << "Visitor Name           : " << visitors[visitorIndex].getName() << endl;
			cout << "Ride Name              : " << selectedRide.getRideName() << endl;
			cout << "Estimated Waiting Time : " << estimatedWaitingTime << " minutes" << endl;
			cout << "Total Waiting Visitors : " << selectedRide.getWaitingCount() << endl << endl;
		}
	}

	// Function to process a ride cycle for a specific ride
	void processRideCycle() {
		int rideNumber;

		cout << "===========================================" << endl;
		cout << "          PROCESS A RIDE CYCLE" << endl;
		cout << "===========================================" << endl;

		cout << endl;
		displayAttractions();
		cout << endl;

		// Prompt the user to enter the ride number for processing the ride cycle
		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();

		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}

		Ride& selectedRide = getRide(rideNumber);

		// Check if the selected ride is open before processing the ride cycle
		if (!selectedRide.isRideOpen()) {
			cout << "Cannot process ride cycle: The selected ride is currently closed." << endl;
			return;
		}

		// Check if there are any visitors in the queue for the selected ride before processing the ride cycle
		if (selectedRide.getWaitingCount() == 0) {
			cout << "No visitors in the queue for this ride." << endl;
			return;
		}

		// Process the ride cycle and get the number of passengers processed
		int passengersProcessed = selectedRide.processCycle();

		cout << endl;
		cout << "Ride Cycle Completed Successfully!" << endl;
		cout << "Ride Name                  : " << selectedRide.getRideName() << endl;
		cout << "Passenger Completed Ride   : " << passengersProcessed << endl;
		cout << "Remaining Waiting Visitors : " << selectedRide.getWaitingCount() << endl;
		cout << "Total Completed Admissions : " << selectedRide.getCompletedAdmissions() << endl;
		cout << endl;
	}

	// Function to update the operating status of all rides based on the current weather conditions
	void updateRideStatus() {
		dragonCoaster.updateOperatingStatus(!dragonCoaster.mustCloseForWeather(currentWeather));
		skyDropTower.updateOperatingStatus(!skyDropTower.mustCloseForWeather(currentWeather));
		splashMountain.updateOperatingStatus(!splashMountain.mustCloseForWeather(currentWeather));
		riverRapids.updateOperatingStatus(!riverRapids.mustCloseForWeather(currentWeather));
		magicCarousel.updateOperatingStatus(!magicCarousel.mustCloseForWeather(currentWeather));
		adventureTrain.updateOperatingStatus(!adventureTrain.mustCloseForWeather(currentWeather));
	}

	// Function to update the weather conditions in the theme park system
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
		// Get the user's choice for the weather condition and validate it
		do {
			weatherChoice = getInterger();
			if (weatherChoice < 1 || weatherChoice > 3) {
				cout << "Invalid choice. Enter between 1-3: ";
			}
		} while (weatherChoice < 1 || weatherChoice > 3);
		currentWeather = static_cast<Weather>(weatherChoice); // Update the current weather based on the user's choice

		updateRideStatus(); // Update the operating status of all rides based on the new weather conditions

		cout << endl;
		cout << "Weather condition updated to: " << weatherName(currentWeather) << endl;

		// Display the impact of the current weather on ride operations
		if (currentWeather == THUNDERSTORM) {
			cout << "WARNING: All rides are CLOSED!" << endl;
		}
		else {
			cout << "Rides without equipment problems can operate." << endl;

		}

		cout << endl;
	}

	// Function to manage equipment malfunctions for rides in the theme park system
	void manageEquipmentMalfunction() {
		int rideNumber, option;

		cout << "===========================================" << endl;
		cout << "   REPORT OR RESOLVE EQUIPMENT MALFUNCTION" << endl;
		cout << "===========================================" << endl;

		cout << endl;
		displayAttractions();
		cout << endl;

		// Prompt the user to enter the ride number for managing equipment malfunctions
		cout << "Enter Ride Number (1-" << MAX_RIDES << "): ";
		rideNumber = getInterger();
		while (rideNumber < 1 || rideNumber > MAX_RIDES) {
			cout << "Invalid ride number. Please enter a number between 1 and " << MAX_RIDES << ": ";
			rideNumber = getInterger();
		}
		Ride& selectedRide = getRide(rideNumber);

		// Display options for reporting or resolving equipment malfunctions
		cout << endl;
		cout << "1. Report Equipment Malfunction" << endl;
		cout << "2. Resolve Equipment Malfunction" << endl;
		cout << "Enter your choice (1-2): ";
		option = getInterger();
		while (option < 1 || option > 2) {
			cout << "Invalid choice. Please enter a number between 1 and 2: ";
			option = getInterger();
		}

		// Handle the user's choice for reporting or resolving equipment malfunctions
		if (option == 1) {

			// Check if the equipment malfunction has already been reported for the selected ride
			if (selectedRide.getEquipmentMalfunction()) {
				cout << "Equipment malfunction already reported." << endl;
				return;
			}

			// Report the equipment malfunction by setting the status to true
			selectedRide.setEquipmentMalfunction(true);
			cout << endl;
			cout << "Equipment malfunction reported successfully!" << endl;
		}

		// Handle the case for resolving equipment malfunctions
		else {

			// Check if there is an equipment malfunction reported for the selected ride
			if (!selectedRide.getEquipmentMalfunction()) {
				cout << "No equipment malfunction reported for this ride." << endl;
				return;
			}

			// Resolve the equipment malfunction by setting the status to false
			selectedRide.setEquipmentMalfunction(false);
			cout << endl;
			cout << "Equipment malfunction resolved successfully!" << endl;
		}

		updateRideStatus(); // Update the operating status of all rides based on the equipment malfunction
		cout << endl;
		cout << "Ride Name: " << selectedRide.getRideName() << endl;
		cout << "Ride Status: " << (selectedRide.isRideOpen() ? "OPEN" : "CLOSED") << endl;
		cout << endl;

	}

	// Function to display the queue information for all rides in the theme park system
	void displayQueueInformation() {
		cout << "===========================================" << endl;
		cout << "         DISPLAY QUEUE INFORMATION" << endl;
		cout << "===========================================" << endl;

		// Loop through all rides to display their queue information
		for (int i = 1; i <= MAX_RIDES;i++) {
			Ride& selectedRide = getRide(i); // Get a reference to the selected ride based on the ride number

			cout << endl;
			cout << "-------------------------------------------" << endl;
			cout << "Ride Name          : " << selectedRide.getRideName() << endl;
			cout << "Ride ID            : " << selectedRide.getRideID() << endl;
			cout << "Waiting Visitors   : " << selectedRide.getWaitingCount() << endl;
			cout << "Ride Status        : " << (selectedRide.isRideOpen() ? "OPEN" : "CLOSED") << endl; // Display= the operating status of the ride

			// Check if there are any visitors waiting in the queue for the selected ride
			if (selectedRide.getWaitingCount() == 0) {
				cout << "No visitors are waiting for this ride." << endl;
			}

			// If there are visitors waiting in the queue, display their information in a formatted manner
			else {
				cout << endl;
				cout << "Visitors in Queue:" << endl << endl;

				cout << left
					<< setw(10) << "Position"
					<< setw(15) << "Visitor ID"
					<< setw(25) << "Visitor Name" << endl;

				cout << "--------------------------------------------------" << endl;

				// Display all visitors waiting in the queue
				for (int j = 0; j < selectedRide.getWaitingCount(); j++) {
					int visitorID = selectedRide.getQueueVisitorID(j);
					int visitorIndex = findVisitor(visitorID);

					cout << left
						<< setw(10) << (j + 1)
						<< setw(15) << visitorID;

					// Check if the visitor index is valid before displaying the visitor name
					if (visitorIndex != -1) {
						cout << setw(25) << visitors[visitorIndex].getName();
					}
					else {
						cout << setw(25) << "Unknown";
					}

					cout << endl;
				}
			}

		}
	}

	// Function to generate a comprehensive park activity report, including visitor statistics and ride information
	void generateParkActivityReport() {
		int totalAdmissions = 0;
		int totalWaiting = 0;
		int highestAdmissions = 0;

		cout << "===============================================================" << endl;
		cout << "                    PARK ACTIVITY REPORT" << endl;
		cout << "===============================================================" << endl;

		// Display overall park statistics, including total registered visitors, denied requests, and current weather conditions
		cout << endl;
		cout << "Total Registered Visitors : " << visitorCount << endl;
		cout << "Total Denied Requests     : " << totalDeniedRequests << endl;
		cout << "Current Weather           : " << weatherName(currentWeather) << endl;

		cout << endl;
		cout << "=================== RIDE STATISTICS ==========================" << endl;

		cout << left
			<< setw(22) << "Ride Name"
			<< setw(12) << "Waiting"
			<< setw(15) << "Admissions"
			<< setw(12) << "Status" << endl;

		cout << "---------------------------------------------------------------" << endl;

		// Loop through all rides to display their statistics and calculate total admissions and waiting visitors
		for (int i = 1; i <= MAX_RIDES; i++) {
			Ride& selectedRide = getRide(i);

			// Display ride statistics in a formatted manner using setw for alignment
			cout << left
				<< setw(22) << selectedRide.getRideName()
				<< setw(12) << selectedRide.getWaitingCount()
				<< setw(15) << selectedRide.getCompletedAdmissions()
				<< setw(12) << (selectedRide.isRideOpen() ? "OPEN" : "CLOSED")
				<< endl;

			totalAdmissions += selectedRide.getCompletedAdmissions();
			totalWaiting += selectedRide.getWaitingCount();

			// Update the highest admissions count if the current ride has more completed admissions than the previous highest
			if (selectedRide.getCompletedAdmissions() > highestAdmissions) {
				highestAdmissions = selectedRide.getCompletedAdmissions();
			}
		}

		cout << "---------------------------------------------------------------" << endl;

		// Display the total completed admissions and total waiting visitors across all rides
		cout << endl;
		cout << "Total Completed Admissions : " << totalAdmissions << endl;
		cout << "Total Waiting Visitors     : " << totalWaiting << endl;

		cout << endl;
		cout << "Most Popular Ride(s):" << endl;

		// Check if there are any completed admissions; if not, display a message indicating that there are no completed admissions yet
		if (highestAdmissions == 0) {
			cout << "No completed admissions yet." << endl;
		}
		else {
			for (int i = 1; i <= MAX_RIDES; i++) {
				Ride& selectedRide = getRide(i);

				if (selectedRide.getCompletedAdmissions() == highestAdmissions) {
					cout << selectedRide.getRideName()
						<< " - " << highestAdmissions
						<< " admissions" << endl;
				}
			}
		}

		cout << endl;
		cout << "===============================================================" << endl;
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

		// Get the user's choice and validate it to ensure it's between 1 and 11
		do {
			choice = getInterger();
			if (choice < 1 || choice > 11) {
				cout << "Error! Please enter a number between 1 and 11: ";
			}
		} while (choice < 1 || choice > 11);

		system("cls");

	}

	// This function pauses the program and clears the console screen
	// This function I'm using just to save few lines of code in the run() function
	void pauseCls() {
		cout << endl << endl;
		system("pause");
		system("cls");
	}

	// This function runs the main loop of the Theme Park Management System, displaying the menu and handling user choices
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
				manageEquipmentMalfunction(); // Report or Resolve Equipment Malfunction
				pauseCls();
				break;
			case 9:
				displayQueueInformation(); // Display Queue Information
				pauseCls();
				break;
			case 10:
				generateParkActivityReport(); // Generate Park Activity Report
				pauseCls();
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
	welcomeMessage();
	system("pause");
	system("cls");
	ThemePark park;
	park.displaySafetyMessages(2);
	return 0;
	park.run();
	return 0;
}