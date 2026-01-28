# Mini Banking Application

A simple command-line banking application built in C++ that allows users to create accounts, manage their finances, and maintain transaction history.

## Table of Contents

- [Description](#description)
- [Features](#features)
- [Project Structure](#project-structure)
- [Classes and Methods](#classes-and-methods)
- [Prerequisites](#prerequisites)
- [Installation & Setup](#installation--setup)
- [How to Run](#how-to-run)
- [Usage Guide](#usage-guide)
- [File Format](#file-format)

## Description

The Mini Banking Application is a lightweight banking system implemented in C++. It provides essential banking functionalities including account creation, money deposits, withdrawals, balance inquiries, and transaction history tracking. All account data is persisted to a file (`bank_data.txt`), allowing users to maintain their accounts across multiple sessions.

## Features

- **Create Account**: Register new customers with their name and age
- **Check Balance**: View current account balance
- **Deposit Money**: Add funds to the account
- **Withdraw Money**: Withdraw funds with balance validation
- **View Transaction History**: Access complete record of all transactions
- **Account Details**: Display comprehensive account information
- **Data Persistence**: Automatically save and load account data from file
- **Menu-Driven Interface**: User-friendly command-line menu system

## Project Structure

```
mini_banking_application/
├── mini_banking_app.cpp      # Main application source code
├── bank_data.txt             # Data persistence file (auto-generated)
├── README.md                 # Project documentation
└── screenshots/              # Project screenshots directory
```

## Classes and Methods

### 1. Customer Class

Represents a bank customer with personal information.

**Private Members:**

- `int customer_id`: Unique identifier for the customer
- `string name`: Customer's full name
- `int age`: Customer's age

**Public Methods:**

- `Customer()`: Default constructor - initializes customer with default values
- `Customer(string name, int age)`: Parameterized constructor - creates a customer with name and age
- `void fetchCustomerDetails()`: Displays customer details including ID, name, and age
- `void saveToFile(ofstream &out)`: Saves customer information to a file
- `void loadFromFile(ifstream &in)`: Loads customer information from a file

---

### 2. Account Class

Represents a bank account associated with a customer.

**Private Members:**

- `int account_no`: Unique account number
- `int balance`: Current account balance
- `Customer customer`: Associated customer object
- `vector<string> transactions`: List of all transactions

**Public Methods:**

- `Account()`: Default constructor - initializes account with default values
- `Account(Customer c)`: Parameterized constructor - creates account for a customer with initial balance 0
- `int getAccountNo()`: Returns the account number
- `void checkBalance()`: Displays the current account balance
- `void withdraw(int amount)`: Withdraws money from account if sufficient balance exists and records transaction
- `void deposit(int amount)`: Deposits money into account if amount is valid and records transaction
- `void showTransactionHistory()`: Displays all transactions associated with the account
- `void fetchAccountDetails()`: Displays complete account details including customer info and transaction count
- `void saveToFile(ofstream &out)`: Saves account information including customer data and all transactions to file
- `void loadFromFile(ifstream &in)`: Loads account information including customer data and all transactions from file

---

### 3. BankSystem Class

Main banking system that manages all accounts.

**Private Members:**

- `unordered_map<int, Account> data`: Hash map storing all accounts with account number as key

**Public Methods:**

- `void createAccount(string name, int age)`: Creates a new customer account with provided name and age
- `void deposit(int acc_no, int amount)`: Deposits money into account if account exists
- `void withdraw(int acc_no, int amount)`: Withdraws money from account if account exists
- `void getAccountDetails(int acc_no)`: Retrieves and displays complete details for an account
- `void getBalance(int acc_no)`: Retrieves and displays balance for an account
- `void showTransactionHistory(int acc_no)`: Retrieves and displays transaction history for an account
- `void saveDataToFile()`: Saves all bank data (all accounts and their information) to a file
- `void loadDataFromFile()`: Loads all bank data from file and restores account information

---

### 4. Main Function

Entry point of the application - handles user interface and menu-driven operations.

## Prerequisites

- **C++ Compiler**: g++ or any C++11 compatible compiler
- **Operating System**: Windows, Linux, or macOS
- **Libraries**: Standard C++ Library (iostream, unordered_map, string, vector, fstream)

## Installation & Setup

### Step 1: Clone or Download the Repository

```bash
git clone https://github.com/yourusername/mini-banking-app.git
cd mini-banking-app
```

Or simply download the `mini_backing_app.cpp` file.

### Step 2: Verify You Have a C++ Compiler

**On Windows (MinGW):**

```bash
g++ --version
```

**On Linux/macOS:**

```bash
g++ --version
```

If not installed, install MinGW (Windows) or GCC (Linux/macOS).

### Step 3: Compile the Program

Navigate to the project directory and compile:

```bash
g++ mini_backing_app.cpp -o mini_backing_app
```

This creates an executable file named `mini_backing_app` (or `mini_backing_app.exe` on Windows).

## How to Run

### On Windows:

```bash
mini_backing_app.exe
```

### On Linux/macOS:

```bash
./mini_backing_app
```

## Usage Guide

Upon running the application, you'll see an interactive menu:

```
1. Create Account
2. Check account details
3. Withdraw money
4. Deposit money
5. Check account balance
6. Show transactions history
Enter any one of the above given options:
```

### Option 1: Create Account

```
Enter your name: John Doe
Enter your age(<= 18): 25
Account created successfully!
John Doe your account number is 1
```

**Requirements:**

- Name must not be empty
- Age must be 18 or older

### Option 2: Check Account Details

```
Enter account number: 1
Customer id: 1
Customer name: John Doe
Customer age: 25
Account no: 1
Balance: 0
Total no of transactions: 0
```

### Option 3: Withdraw Money

```
Enter account number: 1
Enter amount to withdraw: 50
Insufficient balance
```

(Requires sufficient balance)

### Option 4: Deposit Money

```
Enter account number: 1
Enter amount to deposit: 500
Amount deposited successfully
```

### Option 5: Check Account Balance

```
Enter account number: 1
Your balance is 500
```

### Option 6: Show Transaction History

```
Enter account number: 1
Deposit: 500 | Balance: 500
Withdraw: 100 | Balance: 400
```

### Exiting the Program

Enter any option number other than 1-6 to save data and exit:

```
Enter any one of the above given options: 0
Data saved successfully. Exiting...
```

## File Format

### bank_data.txt

The application automatically creates and maintains a `bank_data.txt` file to persist all account data. The format is as follows:

```
<number of accounts>
<account_no>
<balance>
<customer_id>
<customer_name>
<customer_age>
<number of transactions>
<transaction 1>
<transaction 2>
...
---
<next account data>
```

Example:

```
1
1
400
1
John Doe
25
2
Deposit: 500 | Balance: 500
Withdraw: 100 | Balance: 400
---
```

## Key Features Explained

### Data Persistence

- All account data is automatically saved to `bank_data.txt` when you exit the application
- Data is loaded from the file when the application starts, allowing accounts to persist across sessions

### Transaction Tracking

- Every deposit and withdrawal is recorded with the transaction type and resulting balance
- Complete transaction history can be viewed at any time

### Input Validation

- Age must be >= 18 years old
- Withdrawal amount must not exceed account balance
- Deposit amount must be greater than 0
- Account numbers must exist in the system

### Account Number Generation

- Account numbers are automatically generated and incremented for each new account
- Customer IDs are also auto-incremented for each new customer

## Example Workflow

1. Run the application
2. Create a new account with name "Alice Smith" and age 30
3. Deposit $1000
4. Withdraw $250
5. Check balance (should show $750)
6. View transaction history
7. Exit and save data
