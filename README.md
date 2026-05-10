# Vehicle Management System (C++)

A robust console application designed to manage a dual inventory of new and used vehicles using Object-Oriented Programming (OOP) principles. The system automates vehicle tracking, dynamic pricing adjustments, and advertisement management through a structured, modular architecture.

## 🚀 Key Features

* **Dual Inventory Management**: Separate handling for New and Used cars with specialized data fields (e.g., warranty for new, mileage/condition for used).
* **Dynamic Price Engine**: Used car pricing is automatically adjusted based on mileage (20% discount for >50,000 miles) and vehicle condition.
* **Case-Insensitive Search**: Integrated search functionality to filter the entire inventory by vehicle make.
* **Ad Management System**: Interactive interface to post or remove advertisements for used cars with dynamic memory updates.
* **Transaction Processing**: Built-in "Buy" functionality to update vehicle availability in real-time.
* **Data Persistence**: Loads vehicle records from external text files to maintain system state between sessions.

## 🛠️ Technical Implementation

This project serves as a comprehensive demonstration of core OOP and systems programming concepts:

* **Abstraction**: Utilizes an abstract base class `Cars` with pure virtual functions (`displayInfo`, `calculatePrice`) to define a standard interface.
* **Inheritance**: Employs public inheritance to derive `NewCars` and `UsedCars`, promoting code reuse and a logical hierarchy.
* **Polymorphism**: Implements method overriding to provide specific behavior for price calculations and displays across different vehicle classes.
* **Encapsulation**: Protects sensitive data using `protected` and `private` access specifiers with public getters/setters.
* **Dynamic Memory Management**: Uses Dynamic Memory Allocation (DMA) to manage object arrays, ensuring efficient memory usage based on real-time data.
* **File I/O**: Implemented `fstream` for persistent storage and retrieval of inventory data.

## 💻 Technologies Used

* **Language**: C++
* **Standard Libraries**: `<iostream>`, `<fstream>`, `<iomanip>`, `<string>`, `<cstring>`, `<cctype>`
* **Platform**: Console-based interface

## 📂 Project Structure

* `main.cpp`: Contains the core logic and class implementations.
* `newcars.txt`: External data source for vehicle inventory.
* `VehicleManager.exe`: Compiled executable for quick testing.

## 🏁 How to Run

1.  Ensure you have a C++ compiler installed (e.g., GCC/MinGW).
2.  Clone the repository:
    ```bash
    git clone [https://github.com/Salman-Shoaib/Vehicle-Management-System.git](https://github.com/Salman-Shoaib/Vehicle-Management-System.git)
    ```
3.  Compile the source:
    ```bash
    g++ main.cpp -o VehicleManager
    ```
4.  Execute the program:
    ```bash
    ./VehicleManager
    ```
