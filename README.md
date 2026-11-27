# Seat Reservation System

A console-based Seat Reservation System developed using C++. The application allows users to manage seat reservations in a single hall through a menu-driven interface.

This project was developed as a practical programming exercise to apply C++ fundamentals, dynamic memory allocation, file handling, vectors, and function-based program organization.

## Features

- **Hall Configuration:** Set the number of rows and seats per row during the first run.
- **Seating Chart:** Display the hall layout and the current status of each seat.
- **Seat Reservation:** Create reservations using a unique ID, customer name, row number, and seat number.
- **Cancel Reservation:** Cancel a specific reservation or all reservations.
- **Find Reservation:** Search for a reservation using its ID.
- **Reservation List:** Display details of all active reservations.
- **Statistics:** View the total number of seats, reserved seats, available seats, and occupancy rate.
- **Data Persistence:** Store hall dimensions and reservation records in text files to preserve data between program runs.

## Technologies & Concepts

- **Programming Language:** C++
- **Standard Libraries:** `iostream`, `vector`, `string`, `fstream`, `iomanip`, `cctype`

### Programming Concepts

- Functions and Structures
- Vectors
- Dynamic Memory Allocation
- Two-Dimensional Dynamic Arrays
- File Handling
- String Manipulation
- Input Validation
- Data Serialization and Deserialization

## Requirements

- A C++ compiler.
- A C++ development environment, such as Visual Studio or Code::Blocks.
- **Dependencies:** No external libraries are required.

## Project Structure

    Seat-Reservation-System/
    │
    ├── main.cpp
    ├── library.h
    └── screenshots/

- **main.cpp:** Contains the main program flow, menus, and user interaction.
- **library.h:** Contains the reservation structure and functions used to manage the system.
- **screenshots/:** Contains selected screenshots of the application's interfaces and features.

### Data Files

The program automatically creates the following files when needed:

- `Reservation.txt`: Stores reservation records.
- `SizeFile.txt`: Stores the hall dimensions.

## Installation & Execution

1. Clone or download the repository.
2. Open the project in a C++ development environment.
3. Compile and run `main.cpp`.
4. On the first run, enter the number of rows and seats per row to configure the hall.
5. Use the main menu to manage seat reservations.

## Screenshots

Selected screenshots demonstrating some of the application's interfaces and features are available in the `screenshots/` directory.

## Project Scope

This is a small educational console application developed to practice C++ programming concepts. It focuses on basic reservation operations and local file-based data storage.

The application currently supports a single hall and does not include a graphical user interface, database integration, or multi-user access.
