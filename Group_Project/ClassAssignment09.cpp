#include <iostream>
#include <string>

using namespace std;

class SpringCharacter {
protected:
    string name;
    int energy;
    public:
    SpringCharacter() { // Default constructor
        name = "unknown";
        energy = 0;
    }

    SpringCharacter(string n, int e) { // Parameterized constructor{
        name = n;
        if (e <= 0) { // Protecting against negative energy values
            e = 0;
        }
        energy = e;
    }

    string getName() const { // Getter for name
        return name;
    }

    int getEnergy() const { // Getter for energy
        return energy;
    }

    void changeEnergy(int amount) { // Method to change energy
        energy += amount;
        if (energy < 0) { // Protecting against negative energy values
            energy = 0;
        }
    }

};

// EXTRA CREDIT: Additional Derived Class (Chick)
class Chick : public SpringCharacter {
public:
    Chick(string n) : SpringCharacter(n, 8) {}

    void cheer() {
        cout << name << " the Chick chirps happily: 'Peep! You can do it!'" << endl;
    }
};

// STEP 2: Derived Class (Bunny)
class Bunny : public SpringCharacter {
private:
    int eggs_decorated;
    int carrot_points;
    int baskets_packed;
    int spring_spirit; // Extra Credit: Spring Spirit meter

public:
    Bunny(string n) : SpringCharacter(n, 10) {
        eggs_decorated = 0;
        carrot_points = 5;
        baskets_packed = 0;
        spring_spirit = 10;
    }

    // STEP 3: Required Methods
    void decorateEgg() {
        if (energy >= 2) {
            eggs_decorated++;
            changeEnergy(-2);
            spring_spirit += 5;
            cout << name << " decorates a beautiful Easter egg! (+5 Spring Spirit)" << endl;
        } else {
            cout << name << " is too tired to decorate an egg. Eat a carrot first!" << endl;
        }
    }

    void eatCarrot() {
        if (carrot_points >= 1) {
            changeEnergy(3);
            carrot_points--;
            spring_spirit += 2;
            cout << name << " munches on a crunchy carrot and gains 3 energy! (+2 Spring Spirit)" << endl;
        } else {
            cout << "No carrots left for " << name << "!" << endl;
        }
    }

    void packBasket() {
        if (energy >= 1) {
            changeEnergy(-1);
            baskets_packed++;
            spring_spirit += 5;
            cout << name << " packs an Easter basket full of treats! (+5 Spring Spirit)" << endl;
        } else {
            cout << name << " has no energy left to pack a basket!" << endl;
        }
    }

    // EXTRA CREDIT: Basket delivery method
    void deliverBasket() {
        if (baskets_packed >= 1 && energy >= 2) {
            baskets_packed--;
            changeEnergy(-2);
            spring_spirit += 10;
            cout << name << " hops around town and delivers a basket! (+10 Spring Spirit)" << endl;
        } else if (baskets_packed < 1) {
            cout << "No packed baskets ready to deliver! Pack a basket first." << endl;
        } else {
            cout << name << " is too tired to deliver a basket!" << endl;
        }
    }

    void showStatus() {
        cout << "\n===============================" << endl;
        cout << "   " << name << "'s Workshop Status" << endl;
        cout << "===============================" << endl;
        cout << "Name:           " << getName() << endl;
        cout << "Energy:         " << getEnergy() << endl;
        cout << "Eggs Decorated: " << eggs_decorated << endl;
        cout << "Carrot Points:  " << carrot_points << endl;
        cout << "Baskets Packed: " << baskets_packed << endl;
        cout << "Spring Spirit:  " << spring_spirit << endl;
        cout << "===============================\n" << endl;
    }
};

// STEP 4 & 5: Main Program & Menu Loop
int main() {
    string bunnyName;
    int choice;

    // EXTRA CREDIT: ASCII Art Banner
    cout << "   (\\(\\" << endl;
    cout << "  ( -.-)   Welcome to the Easter Bunny Helper Simulator!" << endl;
    cout << "  o_(\")(\")" << endl;
    cout << "---------------------------------------------------------" << endl;

    cout << "What is your bunny's name? ";
    getline(cin, bunnyName);

    Bunny myBunny(bunnyName);
    Chick helperChick("Pip"); // Extra credit helper object

    while (true) {
        cout << "\nWhat would you like " << myBunny.getName() << " to do?" << endl;
        cout << "1. Decorate an egg" << endl;
        cout << "2. Eat a carrot" << endl;
        cout << "3. Pack a basket" << endl;
        cout << "4. Show bunny status" << endl;
        cout << "5. Exit" << endl;
        cout << "6. Deliver a basket (Extra Credit)" << endl;
        cout << "7. Ask Pip the Chick for cheer (Extra Credit)" << endl;
        cout << "Enter a choice: ";
        cin >> choice;

        // While loop validation using cin.fail()
        while (cin.fail() || choice < 1 || choice > 7) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 7: ";
            cin >> choice;
        }

        if (choice == 1) {
            myBunny.decorateEgg();
        } else if (choice == 2) {
            myBunny.eatCarrot();
        } else if (choice == 3) {
            myBunny.packBasket();
        } else if (choice == 4) {
            myBunny.showStatus();
        } else if (choice == 5) {
            cout << "Goodbye from " << myBunny.getName() << "! Happy Easter!" << endl;
            break;
        } else if (choice == 6) {
            myBunny.deliverBasket();
        } else if (choice == 7) {
            helperChick.cheer();
        }
    }

    return 0;
}
