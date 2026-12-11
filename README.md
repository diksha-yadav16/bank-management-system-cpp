# bank-management-system-cpp
Console-based Bank Management System in C++ using OOP, STL and file handling
A console-based banking application written in C++. Users can create an
account, log in with a PIN, and manage money. All data is saved in a file,
so accounts are not lost when the program is closed.

## Features
- Create a new account with name, 4-digit PIN and initial deposit
- Login using account number and PIN
- Check balance
- Deposit and withdraw money
- Transfer money to another account
- View transaction history
- Input validation (invalid amounts, wrong PIN, insufficient balance)
- Permanent data storage using file handling

## Concepts Used
- Object-Oriented Programming (classes, encapsulation)
- STL containers: map and vector
- File handling (ifstream / ofstream)
- Pointers and const functions

## How to Run
1. Install a C++ compiler (g++).
2. Compile the code:
   g++ bank_management.cpp -o bank
3. Run the program:
   - Windows: .\bank.exe
   - Mac/Linux: ./bank

## Project Structure
- `Account` class: stores one customer's data and handles deposit/withdraw
- `Bank` class: manages all accounts, login, transfers and file save/load
- `main()`: shows the menu and runs the program

## Possible Improvements
- Store PINs in hashed form instead of plain text
- Add admin options (delete account, change PIN)

## Author
Diksha Yadav, ECE, Manipal University
