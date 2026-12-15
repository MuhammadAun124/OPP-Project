#include <iostream>
#include "RidePass.h"
#include "PrepaidPass.h"
#include "TermPass.h"
#include "Shuttle.h"
#include "ServiceCoordinator.h"
using namespace std;
int main()
{
    ServiceCoordinator coordinator;
    int shuttleID, capacity;
    int passID, active;
    int choice, today;
    int expiry;
    double balance, rideCost, amount;
    cout << "===== CAMPUS SHUTTLE SYSTEM =====" << endl;
    cout << "\nEnter current date (YYYYMMDD): ";
    cin >> today;
    cout << "\nEnter Shuttle ID: ";
    cin >> shuttleID;
    cout << "Enter Shuttle Capacity: ";
    cin >> capacity;
    if (capacity <= 0)
    {
        cout << "Invalid capacity." << endl;
        return 0;
    }
    Shuttle shuttle(shuttleID, capacity);
    coordinator.addShuttle(shuttle);
    int running = 1;
    while (running == 1)
    {
        cout << "\n===== CREATE PASS =====" << endl;
        cout << "1. Prepaid Pass" << endl;
        cout << "2. Term Pass" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cout << "Enter Pass ID: ";
        cin >> passID;
        cout << "Is the pass active? (1 = Yes, 0 = No): ";
        cin >> active;
        if (active != 0 && active != 1)
        {
            cout << "Invalid status." << endl;
            continue;
        }
        if (choice == 1)
        {
            cout << "Enter current balance: ";
            cin >> balance;
            cout << "Enter cost per ride: ";
            cin >> rideCost;
            if (balance < 0 || rideCost <= 0)
            {
                cout << "Invalid balance or ride cost." << endl;
                continue;
            }
            PrepaidPass pass(passID, active, balance, rideCost);
            int option = 1;
            while (option == 1)
            {
                cout << "\n===== PREPAID PASS MENU =====" << endl;
                cout << "1. Request Boarding" << endl;
                cout << "2. Add Money" << endl;
                cout << "3. Exit Pass Menu" << endl;
                cout << "Enter choice: ";
                cin >> option;
                if (option == 1)
                {
                    if (coordinator.requestBoarding(pass, shuttle, today))
                        cout << "Boarding successful!" << endl;
                    else
                        cout << "Boarding denied!" << endl;

                    cout << "Remaining Balance: "
                         << pass.getBalance() << endl;

                    cout << "Passengers on Shuttle: "
                         << shuttle.getPassengerCount() << endl;
                }
                else if (option == 2)
                {
                    cout << "Enter amount to add: ";
                    cin >> amount;
                    if (amount > 0)
                    {
                        pass.addMoney(amount);
                        cout << "Money added successfully." << endl;
                    }
                    else
                    {
                        cout << "Invalid amount." << endl;
                    }
                }
                else if (option != 3)
                {
                    cout << "Invalid choice." << endl;
                    option = 1;
                }
            }
        }
        else if (choice == 2)
        {
            cout << "Enter expiration date (YYYYMMDD): ";
            cin >> expiry;
            TermPass pass(passID, active, expiry);
            cout << "\n===== TERM PASS MENU =====" << endl;
            cout << "1. Request Boarding" << endl;
            cout << "2. Exit Pass Menu" << endl;
            int option = 1;
            while (option == 1)
            {
                cout << "Enter choice: ";
                cin >> option;
                if (option == 1)
                {
                    if (coordinator.requestBoarding(pass, shuttle, today))
                        cout << "Boarding successful!" << endl;
                    else
                        cout << "Boarding denied!" << endl;

                    cout << "Passengers on Shuttle: "
                         << shuttle.getPassengerCount() << endl;
                }
                else if (option != 2)
                {
                    cout << "Invalid choice." << endl;
                    option = 1;
                }
            }
        }
        else
        {
            cout << "Invalid pass type." << endl;
            continue;
        }
        cout << "\nDo you want to create another pass?" << endl;
        cout << "1. Yes" << endl;
        cout << "0. No" << endl;
        cout << "Enter choice: ";
        cin >> running;
    }
    cout << "\n===== SYSTEM CLOSED =====" << endl;
    return 0;
}
