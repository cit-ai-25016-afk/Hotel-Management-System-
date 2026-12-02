Hotel Management System

Project Description

Hotel Management System is a simple C++ console-based program used to manage hotel rooms and guest reservations.

The system allows the user to add rooms, book rooms, check in guests, check out guests, and manage room status.

Classes Used

1. Room: Stores room number, room type, price, and status.
2. SingleRoom: Inherits from the Room class and represents a single room.
3. DoubleRoom: Inherits from the Room class and represents a double room.
4. Guest: Stores guest information, including the guest name.
5. Reservation: Stores reservation details, dates, number of nights, and reservation status.
6. Hotel: Manages rooms and reservations.

OOP Concepts Used

- Classes and Objects: Used to organize the program.
- Encapsulation: Data members are private and accessed through public functions.
- Constructors: Used to initialize objects.
- Destructors: Used when objects are destroyed.
- Inheritance: SingleRoom and DoubleRoom inherit from the Room class.

Main Features

1. Display All Rooms.
2. Add New Room.
3. Book a Room.
4. Check In.
5. Check Out.
6. Display All Reservations.
7. Search for a Room.
8. Cancel Reservation.
9. Room Maintenance.
10. Exit.

Room Types and Prices

Room Type| Price per Night
Single Room| 50,000 IQD
Double Room| 80,000 IQD

How to Use

1. Run the program.
2. Choose an option from the main menu.
3. Enter the required information.
4. The system displays the result.
5. Choose Exit to close the program.

Booking Information

When booking a room, the user enters:

- Guest name.
- Room number.
- Check-in date.
- Check-out date.
- Number of nights.

The system automatically generates a reservation ID and calculates the total price.

Technologies Used

- Programming Language: C++
- IDE: Code::Blocks

Note

Reservations are stored during program execution only. They are not saved after closing the program.
