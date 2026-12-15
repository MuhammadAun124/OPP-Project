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
    Shuttle* buses[10];
    int busCount;
    int today;
    cout << "====================================" << endl;
    cout << "   UNIVERSITY SHUTTLE MANAGEMENT" << endl;
    cout << "====================================" << endl;
    cout << "\nEnter current date (YYYYMMDD): ";
    cin >> today;
    cout << "\nHow many buses do you want to register? (Max 10): ";
    cin >> busCount;
    if (busCount < 1 || busCount > 10)
    {
        cout << "Invalid number of buses." << endl;
        return 0;
    }
    for (int i = 0; i < busCount; i++)
    {
        int id, capacity;
        char name[50];
        cout << "\nEnter details for Bus " << i + 1 << endl;
        cout << "Bus ID: ";
        cin >> id;
        cout << "Bus Name (one word): ";
        cin >> name;
        cout << "Maximum Capacity: ";
        cin >> capacity;
        if (capacity <= 0)
        {
            cout << "Invalid capacity. Enter buses again." << endl;
            for (int j = 0; j < i; j++)
            {
                delete buses[j];
            }
            return 0;
        }
        buses[i] = new Shuttle(id, name, capacity);
        if (coordinator.addShuttle(*buses[i]))
        {
            cout << "Bus registered successfully." << endl;
        }
    }
    int running = 1;
    while (running == 1)
    {
        int studentID;
        int passID;
        int active;
        int choice;
        char studentName[50];
        cout << "\n====================================" << endl;
        cout << "         STUDENT REGISTRATION" << endl;
        cout << "====================================" << endl;

        cout << "Enter Student ID: ";
        cin >> studentID;

        cout << "Enter Student Name (one word): ";
        cin >> studentName;

        cout << "Enter Pass ID: ";
        cin >> passID;

        cout << "Is Pass Active? (1 = Yes, 0 = No): ";
        cin >> active;

        if (active != 0 && active != 1)
        {
            cout << "Invalid pass status." << endl;
            continue;
        }
        cout << "\nSelect Pass Type:" << endl;
        cout << "1. Prepaid Pass" << endl;
        cout << "2. Term Pass" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1)
        {
            double balance, rideCost;
            cout << "\nEnter Current Balance: ";
            cin >> balance;
            cout << "Enter Cost Per Ride: ";
            cin >> rideCost;
            if (balance < 0 || rideCost <= 0)
            {
                cout << "Invalid balance or ride cost." << endl;
                continue;
            }
            PrepaidPass* pass = new PrepaidPass(
                passID, active, studentID,
                studentName, balance, rideCost
            );
            int option = 0;
            while (option != 3)
            {
                cout << "\n========== PREPAID PASS MENU ==========" << endl;
                cout << "Student: " << pass->getStudentName() << endl;
                cout << "Student ID: " << pass->getStudentID() << endl;
                cout << "Pass ID: " << pass->getPassID() << endl;
                cout << "Balance: " << pass->getBalance() << endl;
                cout << "\n1. Request Boarding" << endl;
                cout << "2. Add Money" << endl;
                cout << "3. Finish Student" << endl;
                cout << "Enter choice: ";
                cin >> option;
                if (option == 1)
                {
                    cout << "\nAvailable Buses:" << endl;

                    for (int i = 0; i < busCount; i++)
                    {
                        cout << i + 1 << ". "
                             << buses[i]->getShuttleName()
                             << " (ID: " << buses[i]->getShuttleID()
                             << ", Seats: "
                             << buses[i]->getPassengerCount()
                             << "/"
                             << buses[i]->getMaxCapacity()
                             << endl;
                    }
                    cout << "\nSelect Bus Number: ";
                    int busChoice;
                    cin >> busChoice;
                    if (busChoice < 1 || busChoice > busCount)
                    {
                        cout << "Invalid bus selection." << endl;
                        continue;
                    }
                    Shuttle& selectedBus = *buses[busChoice - 1];
                    cout << "\nBoarding Request:" << endl;
                    cout << "Student: " << pass->getStudentName() << endl;
                    cout << "Bus: " << selectedBus.getShuttleName() << endl;

                    if (coordinator.requestBoarding(
                        *pass, selectedBus, today))
                    {
                        cout << "Boarding Successful!" << endl;
                    }
                    else
                    {
                        cout << "Boarding Denied!" << endl;
                    }
                    cout << "Remaining Balance: "
                         << pass->getBalance() << endl;

                    cout << "Passengers On Board: "
                         << selectedBus.getPassengerCount() << endl;
                }
                else if (option == 2)
                {
                    double amount;
                    cout << "Enter Amount: ";
                    cin >> amount;
                    if (amount > 0)
                    {
                        pass->addMoney(amount);
                        cout << "Money Added Successfully." << endl;
                    }
                    else
                    {
                        cout << "Invalid Amount." << endl;
                    }
                }
                else if (option != 3)
                {
                    cout << "Invalid Choice." << endl;
                }
            }
            delete pass;
        }
        else if (choice == 2)
        {
            int expiry;
            cout << "Enter Expiration Date (YYYYMMDD): ";
            cin >> expiry;
            TermPass* pass = new TermPass(
                passID, active, studentID,
                studentName, expiry
            );
            int option = 0;
            while (option != 2)
            {
                cout << "\n========== TERM PASS MENU ==========" << endl;
                cout << "Student: " << pass->getStudentName() << endl;
                cout << "Student ID: " << pass->getStudentID() << endl;
                cout << "Pass ID: " << pass->getPassID() << endl;

                cout << "\n1. Request Boarding" << endl;
                cout << "2. Finish Student" << endl;
                cout << "Enter choice: ";
                cin >> option;
                if (option == 1)
                {
                    cout << "\nAvailable Buses:" << endl;
                    for (int i = 0; i < busCount; i++)
                    {
                        cout << i + 1 << ". "
                             << buses[i]->getShuttleName()
                             << " (ID: " << buses[i]->getShuttleID()
                             << ", Passengers: "
                             << buses[i]->getPassengerCount()
                             << ")" << endl;
                    }
                    cout << "Select Bus Number: ";
                    int busChoice;
                    cin >> busChoice;
                    if (busChoice < 1 || busChoice > busCount)
                    {
                        cout << "Invalid bus selection." << endl;
                        continue;
                    }
                    Shuttle& selectedBus = *buses[busChoice - 1];
                    cout << "\nBoarding Request:" << endl;
                    cout << "Student: " << pass->getStudentName() << endl;
                    cout << "Bus: " << selectedBus.getShuttleName() << endl;

                    if (coordinator.requestBoarding(
                        *pass, selectedBus, today))
                    {
                        cout << "Boarding Successful!" << endl;
                    }
                    else
                    {
                        cout << "Boarding Denied!" << endl;
                    }

                    cout << "Passengers On Board: "
                         << selectedBus.getPassengerCount() << endl;
                }
                else if (option != 2)
                {
                    cout << "Invalid Choice." << endl;
                }
            }
            delete pass;
        }
        else
        {
            cout << "Invalid Pass Type." << endl;
            continue;
        }
        cout << "\nRegister Another Student?" << endl;
        cout << "1. Yes" << endl;
        cout << "0. No" << endl;
        cout << "Enter choice: ";
        cin >> running;
        if (running != 0 && running != 1)
        {
            running = 0;
        }
    }
    cout << "\n====================================" << endl;
    cout << "         BUS STATUS REPORT" << endl;
    cout << "====================================" << endl;
    for (int i = 0; i < busCount; i++)
    {
        cout << "\nBus Name: " << buses[i]->getShuttleName() << endl;
        cout << "Bus ID: " << buses[i]->getShuttleID() << endl;
        cout << "Passengers: "
             << buses[i]->getPassengerCount() << endl;
    }
    for (int i = 0; i < busCount; i++)
    {
        delete buses[i];
    }
    cout << "\nSystem Closed Successfully." << endl;
    return 0;
}
