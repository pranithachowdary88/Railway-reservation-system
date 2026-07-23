#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include<fstream>

using namespace std;

// Passenger Class
class Passenger
{
public:
    int passengerID;
    string name;
    int age;
    char gender;
    int seatNumber;
    string status;

    Passenger()
    {
        passengerID = 0;
        age = 0;
        gender = 'M';
        seatNumber = -1;
        status = "";
    }
};

// Reservation System Class
class ReservationSystem
{
private:
    vector<Passenger> confirmedPassengers;
    queue<Passenger> waitingQueue;

    int totalSeats;
    int nextPassengerID;

public:
    // Constructor
    ReservationSystem(int seats)
    {
        totalSeats = seats;
        nextPassengerID = 1001;
    }

    // Book Ticket
    void bookTicket()
    {
        Passenger p;

        p.passengerID = nextPassengerID++;

        cin.ignore(1000,'\n');

        cout << "\nEnter Name : ";
        getline(cin, p.name);
        do
{
    cout << "Enter Age (1-120): ";
    cin >> p.age;

    if (p.age <= 0 || p.age > 120)
    {
        cout << "Invalid age. Please enter again.\n";
    }

} while (p.age <= 0 || p.age > 120);

        
do
{
    cout << "Enter Gender (M/F): ";
    cin >> p.gender;

    p.gender = toupper(p.gender);

    if (p.gender != 'M' && p.gender != 'F')
    {
        cout << "Invalid Gender.\n";
    }

} while (p.gender != 'M' && p.gender != 'F');

        if (confirmedPassengers.size() < totalSeats)
        {
            p.seatNumber = confirmedPassengers.size() + 1;
            p.status = "Confirmed";

            confirmedPassengers.push_back(p);

            cout << "\nTicket Booked Successfully!\n";
            cout << "Passenger ID : " << p.passengerID << endl;
            cout << "Seat Number  : " << p.seatNumber << endl;
        }
        else
        {
            p.seatNumber = -1;
            p.status = "Waiting";

            waitingQueue.push(p);

            cout << "\nSeats are Full!\n";
            cout << "Added to Waiting List.\n";
            cout << "Waiting Position : " << waitingQueue.size() << endl;
        }
    }

    // Display Confirmed Passengers
    void displayConfirmed()
    {
        cout << "\n=========== Confirmed Passengers ===========\n";

        if (confirmedPassengers.empty())
        {
            cout << "No Confirmed Passengers.\n";
            return;
        }

        for (auto p : confirmedPassengers)
        {
            cout << "\nPassenger ID : " << p.passengerID;
            cout << "\nName         : " << p.name;
            cout << "\nAge          : " << p.age;
            cout << "\nGender       : " << p.gender;
            cout << "\nSeat Number  : " << p.seatNumber;
            cout << "\nStatus       : " << p.status;
            cout << "\n----------------------------------------";
        }
    }
    // Display Waiting List
void displayWaitingList()
{
    cout << "\n=========== Waiting List ===========\n";

    if (waitingQueue.empty())
    {
        cout << "No passengers in waiting list.\n";
        return;
    }

    queue<Passenger> tempQueue = waitingQueue;

    int position = 1;

    while (!tempQueue.empty())
    {
        Passenger p = tempQueue.front();

        cout << "\nPosition      : " << position++;
        cout << "\nPassenger ID  : " << p.passengerID;
        cout << "\nName          : " << p.name;
        cout << "\nAge           : " << p.age;
        cout << "\nGender        : " << p.gender;
        cout << "\nStatus        : " << p.status;
        cout << "\n--------------------------------";

        tempQueue.pop();
    }
}
void cancelTicket()
{
    int id;

    cout << "\nEnter Passenger ID to Cancel: ";
    cin >> id;

    bool found = false;

    for (int i = 0; i < confirmedPassengers.size(); i++)
    {
        if (confirmedPassengers[i].passengerID == id)
        {
            found = true;

            int freedSeat = confirmedPassengers[i].seatNumber;

            confirmedPassengers.erase(confirmedPassengers.begin() + i);

            cout << "\nTicket Cancelled Successfully!\n";

            // Update seat numbers after removal
            for (int j = 0; j < confirmedPassengers.size(); j++)
            {
                confirmedPassengers[j].seatNumber = j + 1;
            }

            // Move first waiting passenger to confirmed list
            if (!waitingQueue.empty())
            {
                Passenger p = waitingQueue.front();
                waitingQueue.pop();

                p.status = "Confirmed";
                p.seatNumber = confirmedPassengers.size() + 1;

                confirmedPassengers.push_back(p);

                cout << "\nPassenger "
                     << p.name
                     << " moved from Waiting List to Confirmed Seat.\n";
            }

            break;
        }
    }

    if (!found)
    {
        cout << "\nPassenger ID not found.\n";
    }
}
void searchPassenger()
{
    int id;
    bool found = false;

    cout << "\nEnter Passenger ID: ";
    cin >> id;

    for (const auto &p : confirmedPassengers)
    {
        if (p.passengerID == id)
        {
            cout << "\nPassenger Found";
            cout << "\nPassenger ID : " << p.passengerID;
            cout << "\nName         : " << p.name;
            cout << "\nAge          : " << p.age;
            cout << "\nGender       : " << p.gender;
            cout << "\nSeat Number  : " << p.seatNumber;
            cout << "\nStatus       : " << p.status;

            found = true;
            break;
        }
    }

    if (!found)
    {
        queue<Passenger> temp = waitingQueue;

        while (!temp.empty())
        {
            Passenger p = temp.front();

            if (p.passengerID == id)
            {
                cout << "\nPassenger Found";
                cout << "\nPassenger ID : " << p.passengerID;
                cout << "\nName         : " << p.name;
                cout << "\nAge          : " << p.age;
                cout << "\nGender       : " << p.gender;
                cout << "\nStatus       : " << p.status;

                found = true;
                break;
            }

            temp.pop();
        }
    }

    if (!found)
    {
        cout << "\nPassenger Not Found.\n";
    }
}
void reservationSummary()
{
    cout << "\n========== Reservation Summary ==========\n";

    cout << "Total Seats          : " << totalSeats << endl;
    cout << "Booked Seats         : " << confirmedPassengers.size() << endl;
    cout << "Available Seats      : "
         << totalSeats - confirmedPassengers.size() << endl;
    cout << "Waiting Passengers   : " << waitingQueue.size() << endl;

    cout << "=========================================\n";
}
void saveToFile()
{
    ofstream file("PassengerRecords.txt");

    if (!file)
    {
        cout << "Error creating file.\n";
        return;
    }

    file << "Passenger Records\n";
    file << "==============================\n";

    for (const auto &p : confirmedPassengers)
    {
        file << "Passenger ID : " << p.passengerID << endl;
        file << "Name         : " << p.name << endl;
        file << "Age          : " << p.age << endl;
        file << "Gender       : " << p.gender << endl;
        file << "Seat Number  : " << p.seatNumber << endl;
        file << "Status       : " << p.status << endl;
        file << "-----------------------------\n";
    }

    file.close();

    cout << "\nPassenger records saved successfully.\n";
}

};

// Main Function
int main()
{
    cout << "\n=========================================\n";
cout << "     RAILWAY RESERVATION MINI SYSTEM\n";
cout << "=========================================\n";
cout << "Developed using C++\n";
cout << "-----------------------------------------\n";

    ReservationSystem railway(10);

    int choice;

    do
    {
        cout << "\n\n========== Railway Reservation ==========\n";
       cout << "1. Book Ticket\n";
cout << "2. Display Confirmed Passengers\n";
cout << "3. Display Waiting List\n";
cout << "4. Cancel Ticket\n";
cout << "5. Search  Passenger\n";
cout<<"6.Reservation summary\n" ;
cout<<"7.Save records to file \n";
cout<<"8.Exit\n";

        cout << "Enter Choice : ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            railway.bookTicket();
            break;

        case 2:
            railway.displayConfirmed();
            break;

       case 3:
    railway.displayWaitingList();
    break;
    case 4:
    railway.cancelTicket();
    break;

case 5:
    railway.searchPassenger();
    break;

case 6:
    railway.reservationSummary();
    break;

case 7:
    railway.saveToFile();
    break;

case 8:
    cout << "\nThank You!\n";
    break;



           

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}