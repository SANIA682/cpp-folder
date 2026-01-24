#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ------------ BASE CLASS ------------
class Booking {
public:
    bool available = false;
};

// ------------ FLIGHT CLASS ------------
class Flight : public Booking {
public:
    string route;
    string airline;
    string seatClass;
    string seatType;
    int price;
    int duration;

    static int airIndiaSeats;
    static int indigoSeats;
    static int akasaSeats;

    void display() {
        cout << "\n--- Flight Details ---";
        cout << "\nRoute      : " << route;
        cout << "\nAirline    : " << airline;
        cout << "\nClass      : " << seatClass;
        cout << "\nSeat Type  : " << seatType;
        cout << "\nDuration   : " << duration << " hrs";
        cout << "\nPrice      : Rs " << price;
        cout << "\nStatus     : Booked\n";
    }
};

// static members
int Flight::airIndiaSeats = 3;
int Flight::indigoSeats   = 3;
int Flight::akasaSeats    = 3;

// ------------ HOTEL CLASS ------------
class Hotel : public Booking {
public:
    string name;
    int pricePerDay;

    void display() {
        cout << "\nHotel: " << name;
        cout << "\nPrice/Day: Rs " << pricePerDay;
        cout << "\nStatus: Booked\n";
    }
};

// ------------ TRANSPORT CLASS ------------
class Transport : public Booking {
public:
    string type;
    int price;
    int duration;

    void display() {
        cout << "\nTransport: " << type;
        cout << "\nPrice: Rs " << price;
        cout << "\nDuration: " << duration << " hrs";
        cout << "\nStatus: Booked\n";
    }
};

// ------------ MAIN SYSTEM ------------
class TravelReservation {
private:
    string customerName;

public:
    Flight flight;
    Hotel hotel;
    Transport transport;

    void getCustomer() {
        cout << "Enter Customer Name: ";
        getline(cin, customerName);
    }

    void bookFlight() {
        vector<string> routes = {
            "Mumbai to Delhi",
            "Delhi to USA",
            "Mumbai to Udaipur",
            "Kolkata to London"
        };

        cout << "\nSelect Route:";
        for (int i = 0; i < routes.size(); i++)
            cout << "\n" << i + 1 << ". " << routes[i];

        int routeChoice;
        cin >> routeChoice;

        flight.route = routes[routeChoice - 1];
        flight.duration = (routeChoice == 2) ? 9 : 2;

        cout << "\nAirlines:";
        cout << "\n1. Air India (" << Flight::airIndiaSeats << " seats)";
        cout << "\n2. Indigo (" << Flight::indigoSeats << " seats)";
        cout << "\n3. Akasa (" << Flight::akasaSeats << " seats)";
        cout << "\nChoose: ";

        int airlineChoice;
        cin >> airlineChoice;

        int* seats = nullptr;

        if (airlineChoice == 1) {
            flight.airline = "Air India";
            seats = &Flight::airIndiaSeats;
        } else if (airlineChoice == 2) {
            flight.airline = "Indigo";
            seats = &Flight::indigoSeats;
        } else {
            flight.airline = "Akasa";
            seats = &Flight::akasaSeats;
        }

        if (*seats <= 0) {
            cout << "\nNo seats available!";
            return;
        }

        cout << "\nSeat Class:\n1. Economy\n2. Business\nChoice: ";
        int classChoice;
        cin >> classChoice;

        if (classChoice == 1) {
            flight.seatClass = "Economy";
            flight.price = 5000;
        } else {
            flight.seatClass = "Business";
            flight.price = 12000;
        }

        vector<string> seatTypes = {"Window", "Aisle", "Middle"};
        cout << "\nSeat Type:";
        for (int i = 0; i < seatTypes.size(); i++)
            cout << "\n" << i + 1 << ". " << seatTypes[i];

        int seatChoice;
        cin >> seatChoice;
        flight.seatType = seatTypes[seatChoice - 1];

        (*seats)--;
        flight.available = true;
        flight.display();
    }

// -------- HOTEL BOOKING (SAME LOGIC) --------
void bookHotel() {
     int choice;
   cout << "\n1. Taj Hotel (8000/day)";
   cout << "\n2. Grand Hyatt (6000/day)";
   cout << "\n3. Hotel Royals (2000/day)";
   cout << "\n4. Budget Inn (3000/day)"<<endl;
   cin >> choice;
    if (choice == 1)
        { hotel.name = "Taj Hotel";
        hotel.pricePerDay = 8000; }
    else if (choice == 2) {
     hotel.name = "Grand Hyatt";
     hotel.pricePerDay = 6000;
     } else if (choice == 3) {
      hotel.name = "Hotel Royals";
      hotel.pricePerDay = 2000; }
      else { hotel.name = "Budget Inn";
       hotel.pricePerDay = 3000;
    }
        hotel.available = true;
        hotel.display();
        }

    void bookTransport() {
        vector<string> modes = {"Cab", "Bus", "Train"};
        cout << "\nSelect Transport:";
        for (int i = 0; i < modes.size(); i++)
            cout << "\n" << i + 1 << ". " << modes[i];

        int choice;
        cin >> choice;

        transport.type = modes[choice - 1];
        transport.price = 500 * choice;
        transport.duration = choice;

        transport.available = true;
        transport.display();
    }

    void showBooking() {
        cout << "\n===== FINAL BOOKING =====";
        cout << "\nCustomer: " << customerName << endl;

        if (flight.available) flight.display();
        if (hotel.available) hotel.display();
        if (transport.available) transport.display();
    }
};

int main() {
    TravelReservation tr;
    tr.getCustomer();

    int choice;
    do {
cout << "\n\n1. Book Flight\n2. Book Hotel\n3. Book Transport\n4. Show Booking\n5. Exit\nChoice: ";
cin >> choice;

        switch (choice) {
            case 1: tr.bookFlight(); break;
            case 2: tr.bookHotel(); break;
            case 3: tr.bookTransport(); break;
            case 4: tr.showBooking(); break;
            case 5: cout << "Thank You!\n"<<endl;
            break;
            default: cout << "Invalid choice\n"<<endl;
        }
    } while (choice != 5);

    return 0;
}
