#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>
#include <cctype>

using namespace std;

// Abstract base class for Cars
class Cars {
protected:
    string make;
    string model;
    int year;
    double price;
    string type; 
    string vin;
    bool isAvailable;

public:
    Cars(string m, string mdl, int y, double p, string t, string v)
        : make(m), model(mdl), year(y), price(p), type(t), vin(v), isAvailable(true) {}

    // Pure virtual functions
    virtual void displayInfo() const = 0;
    virtual double calculatePrice() const = 0;

    // Getters
    string getMake() const { return make; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    string getType() const { return type; }
    string getVIN() const { return vin; }
    bool getAvailability() const { return isAvailable; }

    // Set availability
    void setAvailability(bool status) { isAvailable = status; }

    virtual ~Cars() {}
};

// Derived class for New Cars
class NewCars : public Cars {
private:
    int warrantyYears;

public:
    NewCars(string m, string mdl, int y, double p, string t, string v, int w)
        : Cars(m, mdl, y, p, t, v), warrantyYears(w) {}

    void displayInfo() const override {
        cout << fixed << setprecision(2);
        cout << "New Car: " << make << " " << model << " (" << year << ")\n"
             << "Type: " << type << "\n"
             << "Price: $" << price << "\n"
             << "VIN: " << vin << "\n"
             << "Warranty: " << warrantyYears << " years\n"
             << "Status: " << (isAvailable ? "Available" : "Sold") << "\n";
    }

    double calculatePrice() const override {
        return price; // New cars have fixed price
    }

    // Load cars from file using DMA
    static NewCars** loadFromFile(const string& filename, int& count) {
        count = 0;
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error opening file: " << filename << endl;
            return nullptr;
        }

        // Count number of cars
        string line;
        while (getline(file, line)) {
            count++;
        }
        file.clear();
        file.seekg(0);

        // Allocate memory
        NewCars** cars = new NewCars*[count];
        string m, mdl, t, v;
        int y, w;
        double p;
        int index = 0;

        while (file >> m >> mdl >> y >> p >> t >> v >> w) {
            cars[index] = new NewCars(m, mdl, y, p, t, v, w);
            index++;
        }
        file.close();
        return cars;
    }

    // Search function to filter by make
    static void searchCars(NewCars** cars, int count) {
        string makeFilter;
        cout << "Enter vehicle make to display (or 'any'): ";
        cin >> makeFilter;

        // Convert makeFilter to lowercase for case-insensitive comparison
        string makeFilterLower = makeFilter;
        for (char& c : makeFilterLower) {
            c = tolower(c);
        }

        bool found = false;
        for (int i = 0; i < count; i++) {
            // Convert car make to lowercase
            string carMake = cars[i]->getMake();
            for (char& c : carMake) {
                c = tolower(c);
            }

            if (cars[i]->getAvailability() &&
                (makeFilterLower == "any" || carMake == makeFilterLower)) {
                cars[i]->displayInfo();
                cout << "------------------------\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No cars match the specified make.\n";
        }
    }

    // Deallocate memory
    static void deleteCars(NewCars** cars, int count) {
        for (int i = 0; i < count; i++) {
            delete cars[i];
        }
        delete[] cars;
    }
};

// Derived class for Used Cars
class UsedCars : public Cars {
private:
    double mileage;
    string condition;

public:
    UsedCars(string m, string mdl, int y, double p, string t, string v, double mil, string cond)
        : Cars(m, mdl, y, p, t, v), mileage(mil), condition(cond) {}

    void displayInfo() const override {
        cout << fixed << setprecision(2);
        cout << "Used Car: " << make << " " << model << " (" << year << ")\n"
             << "Type: " << type << "\n"
             << "Price: $" << calculatePrice() << "\n"
             << "VIN: " << vin << "\n"
             << "Mileage: " << mileage << " miles\n"
             << "Condition: " << condition << "\n"
             << "Status: " << (isAvailable ? "Available" : "Sold") << "\n";
    }

    double calculatePrice() const override {
        double adjustedPrice = price;
        if (mileage > 50000) {
            adjustedPrice *= 0.8; // 20% discount for high mileage
        }
        if (condition == "Poor") {
            adjustedPrice *= 0.7; // Additional discount for poor condition
        }
        return adjustedPrice;
    }

    // Post a new used car ad
    static UsedCars** postAd(UsedCars** usedCars, int& count) {
        string m, mdl, t, v, cond;
        int y;
        double p, mil;

        cout << "Enter make: ";
        cin >> m;
        cout << "Enter model: ";
        cin >> mdl;
        cout << "Enter year: ";
        cin >> y;
        cout << "Enter price: ";
        cin >> p;
        cout << "Enter type (SUV/Sedan/Hatchback): ";
        cin >> t;
        cout << "Enter VIN: ";
        cin >> v;
        cout << "Enter mileage: ";
        cin >> mil;
        cout << "Enter condition (Excellent/Good/Poor): ";
        cin >> cond;

        // Allocate new array with increased size
        UsedCars** newCars = new UsedCars*[count + 1];
        for (int i = 0; i < count; i++) {
            newCars[i] = usedCars[i];
        }
        newCars[count] = new UsedCars(m, mdl, y, p, t, v, mil, cond);
        count++;

        // Free old array
        if (count > 1) {
            delete[] usedCars;
        }

        cout << "Ad posted successfully!\n";
        return newCars;
    }

    // Remove a used car ad
    static UsedCars** removeAd(UsedCars** usedCars, int& count) {
        string vin;
        cout << "Enter VIN of the car to remove: ";
        cin >> vin;

        int index = -1;
        for (int i = 0; i < count; i++) {
            if (usedCars[i]->getVIN() == vin) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Car with VIN " << vin << " not found.\n";
            return usedCars;
        }

        // Allocate new array with reduced size
        UsedCars** newCars = new UsedCars*[count - 1];
        int newIndex = 0;
        for (int i = 0; i < count; i++) {
            if (i != index) {
                newCars[newIndex++] = usedCars[i];
            } else {
                delete usedCars[i];
            }
        }

        delete[] usedCars;
        count--;
        cout << "Ad removed successfully!\n";
        return newCars;
    }

    // Buy a used car
    static void buyCar(UsedCars** usedCars, int count) {
        string vin;
        cout << "Enter VIN of the car to buy: ";
        cin >> vin;

        for (int i = 0; i < count; i++) {
            if (usedCars[i]->getVIN() == vin && usedCars[i]->getAvailability()) {
                usedCars[i]->setAvailability(false);
                cout << "Car purchased successfully!\n";
                usedCars[i]->displayInfo();
                return;
            }
        }
        cout << "Car not found or already sold.\n";
    }

    // New search function for used cars
    static void searchCars(UsedCars** usedCars, int count) {
        if (count == 0) {
            cout << "No used cars available.\n";
            return;
        }

        string makeFilter;
        cout << "Enter vehicle make to search (or 'any'): ";
        cin >> makeFilter;

        // Convert makeFilter to lowercase for case-insensitive comparison
        string makeFilterLower = makeFilter;
        for (char& c : makeFilterLower) {
            c = tolower(c);
        }

        bool found = false;
        for (int i = 0; i < count; i++) {
            // Convert car make to lowercase
            string carMake = usedCars[i]->getMake();
            for (char& c : carMake) {
                c = tolower(c);
            }

            if (makeFilterLower == "any" || carMake == makeFilterLower) {
                usedCars[i]->displayInfo();
                cout << "------------------------\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No used cars match the specified make.\n";
        }
    }

    // Display all used cars, filtered by make
    static void displayAll(UsedCars** usedCars, int count) {
        if (count == 0) {
            cout << "No used cars available.\n";
            return;
        }

        string makeFilter;
        cout << "Enter vehicle make to display (or 'any'): ";
        cin >> makeFilter;

        // Convert makeFilter to lowercase for case-insensitive comparison
        string makeFilterLower = makeFilter;
        for (char& c : makeFilterLower) {
            c = tolower(c);
        }

        bool found = false;
        for (int i = 0; i < count; i++) {
            // Convert car make to lowercase
            string carMake = usedCars[i]->getMake();
            for (char& c : carMake) {
                c = tolower(c);
            }

            if (makeFilterLower == "any" || carMake == makeFilterLower) {
                usedCars[i]->displayInfo();
                cout << "------------------------\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No used cars match the specified make.\n";
        }
    }

    // Deallocate memory
    static void deleteCars(UsedCars** cars, int count) {
        for (int i = 0; i < count; i++) {
            delete cars[i];
        }
        delete[] cars;
    }
};

// Main menu
void displayMenu() {
    cout<<"-------------------------------------------------------------------------"<<endl;
    cout << "\n              Vehicle Management System                     \n";
    cout<<"\n-------------------------------------------------------------------------"<<endl;
      cout << "1. Search New Cars\n"
         << "2. Search Used Cars\n"
         << "3. Post Used Car Ad\n"
         << "4. Remove Used Car Ad\n"
         << "5. Buy Used Car\n"
         << "6. Display All Used Cars\n"
         << "7. Exit\n"
         << "Enter choice: ";
}

int main() {
    int newCarCount = 0;
    NewCars** newCars = NewCars::loadFromFile("newcars.txt", newCarCount);
    int usedCarCount = 0;
    UsedCars** usedCars = nullptr;

    int choice;
    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                NewCars::searchCars(newCars, newCarCount);
                break;
            case 2:
                UsedCars::searchCars(usedCars, usedCarCount);
                break;
            case 3:
                usedCars = UsedCars::postAd(usedCars, usedCarCount);
                break;
            case 4:
                if (usedCarCount > 0) {
                    usedCars = UsedCars::removeAd(usedCars, usedCarCount);
                } else {
                    cout << "No used cars to remove.\n";
                }
                break;
            case 5:
                UsedCars::buyCar(usedCars, usedCarCount);
                break;
            case 6:
                UsedCars::displayAll(usedCars, usedCarCount);
                break;
            case 7:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    // Clean up memory
    NewCars::deleteCars(newCars, newCarCount);
    UsedCars::deleteCars(usedCars, usedCarCount);

    return 0;
}

