
# Bus Reservation System

A console-based bus reservation system implemented in C that allows users to book and manage bus tickets efficiently using a Binary Search Tree (BST) data structure.

## Features

- **View Bus List**: Display available buses and their destinations
- **Book Ticket**: Reserve a seat on a specific bus
- **Cancel Ticket**: Cancel an existing reservation
- **Seat Status**: Check availability of seats for any bus
- **Reservation Info**: Retrieve details of a reservation using reservation number

## Bus Routes

1. Bus 1 → Delhi
2. Bus 2 → Jaipur
3. Bus 3 → Agra

## System Specifications

- **Total Buses**: 3
- **Seats per Bus**: 10
- **Data Structure**: Binary Search Tree (BST) for efficient reservation management

## Requirements

- C compiler (GCC recommended)
- Standard C library support

## Compilation

```bash
gcc bus.c -o bus
```

## Running the Program

```bash
./bus
```

## Usage

After running the program, you'll see a menu with the following options:

1. **View Bus List** - Displays all available buses and their destinations
2. **Book Ticket** - Book a seat by selecting bus number, seat number, reservation number, and passenger name
3. **Cancel Ticket** - Cancel a reservation using the reservation number
4. **Seat Status** - View the availability status of all seats for a specific bus (0 = Available, 1 = Booked)
5. **Reservation Info** - Retrieve reservation details by entering the reservation number
0. **Exit** - Exit the program

## How It Works

- The system uses a **Binary Search Tree** to store and manage reservations efficiently
- Each reservation contains:
  - Reservation Number
  - Passenger Name
  - Bus Number
  - Seat Number
- Seat availability is tracked using a 2D array (`busSeat[MAX_BUSES][SEATS]`)
- BST operations include:
  - Insert: Add new reservations
  - Search: Find reservations by reservation number
  - Delete: Remove reservations when tickets are cancelled

## Example Usage Flow

1. Select option 1 to view available buses
2. Select option 2 to book a ticket:
   - Choose bus number (1-3)
   - Select seat number (1-10)
   - Enter reservation number
   - Enter passenger name
3. Select option 4 to check seat availability
4. Select option 5 to view reservation details
5. Select option 3 to cancel a ticket if needed

## Technical Details

- **Language**: C
- **Data Structures**: Binary Search Tree, 2D Array
- **Memory Management**: Dynamic memory allocation using `malloc()` and `free()`

## Notes

- Reservation numbers must be unique
- Seats cannot be double-booked (system prevents booking already reserved seats)
- All data is stored in memory (no persistent storage)



