#ifndef FILEIO_H
#define FILEIO_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// ================= READ TOTAL =================
int readTotal(string filename)
{
    ifstream file(filename);

    if (!file)
    {
        return 0;
    }

    int sum = 0;
    string word;

    while (file >> word)
    {
        stringstream ss(word);
        int x;

        if (ss >> x)
        {
            sum += x;
        }
    }

    file.close();
    return sum;
}

// ================= REPORT =================
void showReport()
{
    int food    = readTotal("food.txt");
    int cinema  = readTotal("cinema.txt");
    int parking = readTotal("parking.txt");
    int gaming  = readTotal("gaming.txt");

    int total = food + cinema + parking + gaming;

    cout << "\n========================================\n";
    cout << "          MALL REVENUE REPORT\n";
    cout << "========================================\n";

    cout << left << setw(20) << "Food Revenue"    << ": Rs. " << food    << endl;
    cout << left << setw(20) << "Cinema Revenue"  << ": Rs. " << cinema  << endl;
    cout << left << setw(20) << "Parking Revenue" << ": Rs. " << parking << endl;
    cout << left << setw(20) << "Gaming Revenue"  << ": Rs. " << gaming  << endl;

    cout << "----------------------------------------\n";
    cout << left << setw(20) << "TOTAL" << ": Rs. " << total << endl;
    cout << "========================================\n";
}

#endif