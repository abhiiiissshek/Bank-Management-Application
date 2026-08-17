# Bank Management Application

A console-based C++ Bank Management Application that simulates core banking operations using Object-Oriented Programming and file handling.

## Features
- Create a customer account
- Deposit money
- Withdraw money
- Check balance
- Display all accounts
- Prevent duplicate account numbers
- Validate deposits and withdrawals
- Persistent storage using `accounts.txt`
- Menu-driven console interface

## OOP Concepts
- Classes and objects
- Encapsulation
- Constructors
- Private/public members
- Member functions

## Other Concepts
- Vectors
- File handling with `ifstream` and `ofstream`
- Loops and conditionals
- Input validation

## Run

### Windows
```bash
g++ main.cpp -o bank
.\bank.exe
```

### Linux/macOS
```bash
g++ main.cpp -o bank
./bank
```

Account records are saved in `accounts.txt`, so data remains available after restarting the application.
