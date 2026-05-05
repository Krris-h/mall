#ifndef PARKING_H
#define PARKING_H

#include <iostream>
#include <fstream>
using namespace std;

// ---------- ADD VEHICLE ----------
void parkVehicle() {
    ofstream file("parking.txt", ios::app);

    string vehicleNo;
    cout << "\nEnter Vehicle Number: ";
    cin >> vehicleNo;

    file << vehicleNo << endl;

    cout << "Vehicle Parked Successfully!\n";
    file.close();
}

// ---------- REMOVE VEHICLE ----------
void exitVehicle() {
    ifstream file("parking.txt");
    ofstream temp("temp.txt");

    string vNo, search;
    bool found = false;

    cout << "\nEnter Vehicle Number to Exit: ";
    cin >> search;

    while (file >> vNo) {
        if (vNo == search && !found) {
            found = true;
            cout << "Vehicle Removed Successfully!\n";
            continue; // skip writing (remove)
        }
        temp << vNo << endl;
    }

    file.close();
    temp.close();

    remove("parking.txt");
    rename("temp.txt", "parking.txt");

    if (!found)
        cout << "Vehicle Not Found!\n";
}

// ---------- COUNT VEHICLES ----------
int countVehicles() {
    ifstream file("parking.txt");

    string vNo;
    int count = 0;

    while (file >> vNo) {
        count++;
    }

    file.close();
    return count;
}

// ---------- SHOW VEHICLES ----------
void showVehicles() {
    ifstream file("parking.txt");

    string vNo;

    cout << "\n--- Parked Vehicles ---\n";

    while (file >> vNo) {
        cout << vNo << endl;
    }

    file.close();
}

// ---------- MENU ----------
void parkingMenu() {
    int choice;

    do {
        cout << "\n\n===== SIMPLE PARKING =====\n";
        cout << "1. Park Vehicle\n";
        cout << "2. Remove Vehicle\n";
        cout << "3. Show Vehicles\n";
        cout << "4. Count Vehicles\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: parkVehicle(); break;
            case 2: exitVehicle(); break;
            case 3: showVehicles(); break;
            case 4:
                cout << "Total Vehicles: " << countVehicles() << endl;
                break;
        }

    } while (choice != 0);
}

#endif