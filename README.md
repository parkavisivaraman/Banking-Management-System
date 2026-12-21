# Banking Management System in C

## Project Overview

The Banking Management System is a menu-driven application developed using the C programming language. It allows users to create and manage customer bank accounts, perform financial transactions, and maintain transaction records.

The project demonstrates the practical implementation of C programming concepts such as structures, pointers, dynamic memory allocation, linked lists, file handling, functions, and modular programming.

## Features

### 1. Customer Account Management
- Create new customer accounts.
- Generate unique account numbers.
- Generate customer PINs.
- Store customer information.
- Update customer details.
- Delete customer accounts.

### 2. Login System
- Login using account number and PIN.
- Validate customer credentials.
- Allow access to account operations after successful login.

### 3. Banking Transactions
- Deposit money.
- Withdraw money.
- Check available balance.
- Prevent withdrawals exceeding the available balance.
- Maintain transaction records.

### 4. Transaction History
- Generate transaction IDs.
- Store transaction type and amount.
- Maintain the balance after each transaction.
- Store transaction timestamps.
- Display customer transaction history.

### 5. File Handling
- Save customer details and transaction history in a text file.
- Load previously saved customer records when the application starts.
- Preserve customer information between program executions.

### 6. Input Validation
- Validate customer names and other required fields.
- Validate phone numbers.
- Validate email addresses.
- Validate date of birth.
- Validate account type and transaction amounts.
- Handle invalid and excessive input.

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Development Environment: Ubuntu Linux
- Build Tool: GNU Make
- File Handling: Text File Operations

## Project Structure

```text
Banking-Management-System/
│
├── header.h
├── main.c
├── input.c
├── account.c
├── transaction.c
├── update_delete.c
├── save_load.c
├── customers.txt
├── Makefile
└── README.md
```

## Compilation and Execution

### Prerequisites

- GCC compiler
- GNU Make
- Linux terminal or compatible environment
===== BANKING SYSTEM =====

1. Create new account
2. Update account details
3. Delete account
4. View an account
5. Deposit money
6. Withdraw money
7. View all accounts
8. Transaction history
9. Save
0. Exit
```

## Concepts Implemented

This project covers the following C programming concepts:

- Structures and enumerations
- Pointers and pointer-to-pointer
- Singly linked lists
- Dynamic memory allocation using `malloc()` and `calloc()`
- Memory deallocation using `free()`
- Functions and modular programming
- String handling
- Input validation
- File handling using `fopen()`, `fprintf()`, `fscanf()` and `fclose()`
- Time handling using `time()`
- Makefile and separate compilation

## Learning Outcomes

Through this project, I gained practical experience in:

- Developing a modular C application.
- Managing dynamically allocated memory.
- Implementing linked-list operations.
- Handling customer records and banking transactions.
- Working with persistent data using file handling.
- Organizing multiple source files using a Makefile.
- Debugging and testing a menu-driven application.

## Future Enhancements

- Secure PIN storage using password hashing.
- Improved file integrity and recovery mechanisms.
- More advanced authentication.
- Account statements and reporting.
- Enhanced user interface.
