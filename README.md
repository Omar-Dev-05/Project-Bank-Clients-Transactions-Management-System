# Bank Clients Transactions Management System

A console-based banking management system developed in C++.

The application provides a complete interface for managing bank clients and performing financial transactions. It allows users to add, delete, update, search, and display client records, as well as perform deposits, withdrawals, and view total account balances. Client data is stored persistently in a text file.

## Features

- Display all registered clients.
- Add new clients.
- Prevent duplicate account numbers.
- Delete clients by account number.
- Update client information.
- Search for clients by account number.
- Display detailed client information.
- Deposit money into client accounts.
- Withdraw money from client accounts.
- Prevent withdrawals exceeding the available balance.
- Calculate and display total balances.
- Store and retrieve client data using a text file.
- Convert client records between structured data and text-file format.
- Separate client management and transaction menus.
- Menu-driven console interface.

## Client Information

Each client record contains:

- Account Number
- PIN Code
- Name
- Phone Number
- Account Balance

## Technologies Used

- C++
- Standard Library
- File Handling (`fstream`)
- Vectors (`vector`)
- Structures (`struct`)
- Enumerations (`enum`)
- String Manipulation
- Console Input/Output
- Data Processing

## Data Storage

Client records are stored in a text file named:

`Clients.txt`

Each record is stored as a single line using the following separator:

`#//#`

The application reads client records from the file when required and writes changes back to the file after client updates and financial transactions.

## Getting Started

### Prerequisites

To build and run this project, you need:

- A C++ compiler such as GCC or Microsoft Visual C++.
- A C++ development environment such as Visual Studio or Visual Studio Code.

### How to Run

1. Clone the repository:

`git clone https://github.com/Omar-Dev-05/Bank-Clients-Transactions-Management-System.git`

2. Open the project in your preferred C++ IDE.

3. Make sure `Clients.txt` is available in the project directory.

4. Build the project.

5. Run `main.cpp`.

6. Use the main menu to manage clients and perform banking transactions.

## Main Menu

The application provides the following options:

`[1] Show Client List`  
`[2] Add New Client`  
`[3] Delete Client`  
`[4] Update Client Info`  
`[5] Find Client`  
`[6] Transaction`  
`[7] Exit`

## Transaction Menu

The transaction section provides:

`[1] Deposit`  
`[2] Withdraw`  
`[3] Total Balance`  
`[4] Main Menu`

## Project Structure

The project is implemented as a C++ console application and includes functionality for:

- Bank client management
- Client record searching
- Client information updating
- File-based data persistence
- Deposit and withdrawal operations
- Total balance calculation
- Transaction management
- Record conversion
- Main menu navigation
- Console-based user interaction

## About the Author

**Omar Abobakr** is a software developer focused on problem-solving and building practical software projects.
