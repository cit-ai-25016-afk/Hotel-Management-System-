#include <iostream>
#include <string>
using namespace std;

// Base Class
class Room {
private:
    int roomNumber;
    string roomType;
    double price;
    string status;

public:
    Room() {
        roomNumber = 0;
        roomType = "";
        price = 0;
        status = "Available";
    }

    Room(int number, string type, double p) {
        roomNumber = number;
        roomType = type;
        price = p;
        status = "Available";
    }

    ~Room() {}

    int getRoomNumber() {
        return roomNumber;
    }

    string getStatus() {
        return status;
    }

    double getPrice() {
        return price;
    }

    void setStatus(string s) {
        status = s;
    }

    void displayRoom() {
        cout << "\nRoom Number: " << roomNumber << endl;
        cout << "Room Type: " << roomType << endl;
        cout << "Price per Night: " << price << " IQD" << endl;
        cout << "Status: " << status << endl;
    }
};

// Inheritance
class SingleRoom : public Room {
public:
    SingleRoom(int number)
        : Room(number, "Single", 50000) {}
};

class DoubleRoom : public Room {
public:
    DoubleRoom(int number)
        : Room(number, "Double", 80000) {}
};

// Guest Class
class Guest {
private:
    string name;

public:
    Guest() {
        name = "";
    }

    Guest(string n) {
        name = n;
    }

    ~Guest() {}

    string getName() {
        return name;
    }
};

// Reservation Class
class Reservation {
private:
    int reservationID;
    Guest guest;
    int roomNumber;
    int nights;
    string checkInDate;
    string checkOutDate;
    string status;

public:
    Reservation() {
        reservationID = 0;
        roomNumber = 0;
        nights = 0;
        status = "Empty";
    }

    Reservation(int id, Guest g, int room,
                int n, string in, string out) {
        reservationID = id;
        guest = g;
        roomNumber = room;
        nights = n;
        checkInDate = in;
        checkOutDate = out;
        status = "Reserved";
    }

    ~Reservation() {}

    int getID() {
        return reservationID;
    }

    int getRoomNumber() {
        return roomNumber;
    }

    string getStatus() {
        return status;
    }

    void setStatus(string s) {
        status = s;
    }

    void displayReservation() {
        cout << "\nReservation ID: " << reservationID << endl;
        cout << "Guest Name: " << guest.getName() << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Check-in Date: " << checkInDate << endl;
        cout << "Check-out Date: " << checkOutDate << endl;
        cout << "Number of Nights: " << nights << endl;
        cout << "Status: " << status << endl;
    }

    double calculateTotal(double price) {
        return price * nights;
    }
};

// Hotel Class
class Hotel {
private:
    Room* rooms[20];
    Reservation reservations[100];

    int roomCount;
    int reservationCount;
    int nextID;

public:
    Hotel() {
        roomCount = 4;
        reservationCount = 0;
        nextID = 1;

        rooms[0] = new SingleRoom(101);
        rooms[1] = new SingleRoom(102);
        rooms[2] = new DoubleRoom(201);
        rooms[3] = new DoubleRoom(202);
    }

    ~Hotel() {
        for (int i = 0; i < roomCount; i++) {
            delete rooms[i];
        }
    }

    // Display Rooms
    void displayRooms() {
        cout << "\n===== HOTEL ROOMS =====\n";

        for (int i = 0; i < roomCount; i++) {
            rooms[i]->displayRoom();
            cout << "-------------------\n";
        }
    }

    // Add Room
    void addRoom() {
        if (roomCount >= 20) {
            cout << "Hotel is full!\n";
            return;
        }

        int number, type;

        cout << "Enter room number: ";
        cin >> number;

        for (int i = 0; i < roomCount; i++) {
            if (rooms[i]->getRoomNumber() == number) {
                cout << "Room already exists!\n";
                return;
            }
        }

        cout << "1. Single Room\n";
        cout << "2. Double Room\n";
        cout << "Choose room type: ";
        cin >> type;

        if (type == 1) {
            rooms[roomCount] = new SingleRoom(number);
        }
        else if (type == 2) {
            rooms[roomCount] = new DoubleRoom(number);
        }
        else {
            cout << "Invalid room type!\n";
            return;
        }

        roomCount++;
        cout << "Room added successfully!\n";
    }

    // Book Room
    void bookRoom() {
        if (reservationCount >= 100) {
            cout << "Reservation list is full!\n";
            return;
        }

        string name, in, out;
        int number, nights;

        cout << "Enter guest name: ";
        getline(cin >> ws, name);

        cout << "Enter room number: ";
        cin >> number;

        cout << "Enter check-in date: ";
        cin >> in;

        cout << "Enter check-out date: ";
        cin >> out;

        cout << "Enter number of nights: ";
        cin >> nights;

        if (name.empty() || nights <= 0) {
            cout << "Invalid information!\n";
            return;
        }

        for (int i = 0; i < roomCount; i++) {
            if (rooms[i]->getRoomNumber() == number) {

                if (rooms[i]->getStatus() != "Available") {
                    cout << "Room is not available!\n";
                    return;
                }

                Guest guest(name);

                reservations[reservationCount] =
                    Reservation(nextID, guest, number,
                                nights, in, out);

                rooms[i]->setStatus("Reserved");

                cout << "\nBooking successful!\n";
                cout << "Reservation ID: " << nextID << endl;
                cout << "Total Price: "
                     << reservations[reservationCount]
                        .calculateTotal(rooms[i]->getPrice())
                     << " IQD\n";

                reservationCount++;
                nextID++;

                return;
            }
        }

        cout << "Room not found!\n";
    }

    // Check In
    void checkIn() {
        int id;

        cout << "Enter reservation ID: ";
        cin >> id;

        for (int i = 0; i < reservationCount; i++) {
            if (reservations[i].getID() == id &&
                reservations[i].getStatus() == "Reserved") {

                reservations[i].setStatus("Checked In");

                for (int j = 0; j < roomCount; j++) {
                    if (rooms[j]->getRoomNumber() ==
                        reservations[i].getRoomNumber()) {
                        rooms[j]->setStatus("Occupied");
                        break;
                    }
                }

                cout << "Check-in completed successfully!\n";
                return;
            }
        }

        cout << "Reservation not found!\n";
    }

    // Check Out
    void checkOut() {
        int id;

        cout << "Enter reservation ID: ";
        cin >> id;

        for (int i = 0; i < reservationCount; i++) {
            if (reservations[i].getID() == id &&
                reservations[i].getStatus() == "Checked In") {

                int number = reservations[i].getRoomNumber();

                for (int j = 0; j < roomCount; j++) {
                    if (rooms[j]->getRoomNumber() == number) {

                        cout << "Total Payment: "
                             << reservations[i].calculateTotal(
                                    rooms[j]->getPrice())
                             << " IQD\n";

                        rooms[j]->setStatus("Available");
                        break;
                    }
                }

                reservations[i].setStatus("Completed");

                cout << "Check-out completed successfully!\n";
                return;
            }
        }

        cout << "Reservation not found or guest is not checked in!\n";
    }

    // Display Reservations
    void displayReservations() {
        if (reservationCount == 0) {
            cout << "No reservations found!\n";
            return;
        }

        cout << "\n===== ALL RESERVATIONS =====\n";

        for (int i = 0; i < reservationCount; i++) {
            reservations[i].displayReservation();
            cout << "-------------------\n";
        }
    }

    // Search Room
    void searchRoom() {
        int number;

        cout << "Enter room number: ";
        cin >> number;

        for (int i = 0; i < roomCount; i++) {
            if (rooms[i]->getRoomNumber() == number) {
                rooms[i]->displayRoom();
                return;
            }
        }

        cout << "Room not found!\n";
    }

    // Cancel Reservation
    void cancelReservation() {
        int id;

        cout << "Enter reservation ID: ";
        cin >> id;

        for (int i = 0; i < reservationCount; i++) {
            if (reservations[i].getID() == id &&
                reservations[i].getStatus() == "Reserved") {

                int number = reservations[i].getRoomNumber();

                for (int j = 0; j < roomCount; j++) {
                    if (rooms[j]->getRoomNumber() == number) {
                        rooms[j]->setStatus("Available");
                        break;
                    }
                }

                reservations[i].setStatus("Cancelled");

                cout << "Reservation cancelled successfully!\n";
                return;
            }
        }

        cout << "Reservation not found or cannot be cancelled!\n";
    }

    // Room Maintenance
    void roomMaintenance() {
        int number;

        cout << "Enter room number: ";
        cin >> number;

        for (int i = 0; i < roomCount; i++) {
            if (rooms[i]->getRoomNumber() == number) {

                if (rooms[i]->getStatus() == "Available") {
                    rooms[i]->setStatus("Maintenance");
                    cout << "Room set to Maintenance!\n";
                }
                else if (rooms[i]->getStatus() == "Maintenance") {
                    rooms[i]->setStatus("Available");
                    cout << "Room is Available again!\n";
                }
                else {
                    cout << "Room must be Available first!\n";
                }

                return;
            }
        }

        cout << "Room not found!\n";
    }
};

// Main Function
int main() {
    Hotel hotel;
    int choice;

    do {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. Display All Rooms\n";
        cout << "2. Add New Room\n";
        cout << "3. Book a Room\n";
        cout << "4. Check In\n";
        cout << "5. Check Out\n";
        cout << "6. Display All Reservations\n";
        cout << "7. Search for a Room\n";
        cout << "8. Cancel Reservation\n";
        cout << "9. Room Maintenance\n";
        cout << "10. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            hotel.displayRooms();
            break;

        case 2:
            hotel.addRoom();
            break;

        case 3:
            hotel.bookRoom();
            break;

        case 4:
            hotel.checkIn();
            break;

        case 5:
            hotel.checkOut();
            break;

        case 6:
            hotel.displayReservations();
            break;

        case 7:
            hotel.searchRoom();
            break;

        case 8:
            hotel.cancelReservation();
            break;

        case 9:
            hotel.roomMaintenance();
            break;

        case 10:
            cout << "Thank you for using Hotel Management System!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 10);

    return 0;
}

