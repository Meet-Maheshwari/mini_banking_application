#include<iostream>
#include<unordered_map>
#include<string>
#include<vector>
#include<fstream>
using namespace std;

static int cus_id = 0, acc_no = 0;

class Customer{
private:
    int customer_id;
    string name;
    int age;

public:
    // Default constructor - initializes customer with default values
    Customer() {
        customer_id = 0;
        name = "";
        age = 0;
    }

    // Parameterized constructor - creates a customer with name and age
    Customer(string name, int age) {
        customer_id = ++cus_id;
        this->name = name;
        this->age = age;
    }

    // Displays customer details including ID, name, and age
    void fetchCustomerDetails() {
        cout << "Customer id: " << customer_id << endl;
        cout << "Customer name: " << name << endl;
        cout << "Customer age: " << age << endl;
    }

    // Saves customer information to a file
    void saveToFile(ofstream &out) {
        out << customer_id << endl;
        out << name << endl;
        out << age << endl;
    }

    // Loads customer information from a file
    void loadFromFile(ifstream &in) {
        in >> customer_id;
        in.ignore();
        getline(in, name);
        in >> age;
    }
};

class Account {
private:
    int account_no;
    int balance;
    Customer customer;
    vector<string> transactions;

public:
    // Default constructor - initializes account with default values
    Account() {
        account_no = 0;
        balance = 0;
    }

    // Parameterized constructor - creates account for a customer with initial balance 0
    Account(Customer c) {
        account_no = ++acc_no;
        customer = c;
        balance = 0;
    }

    // Returns the account number
    int getAccountNo() {
        return account_no;
    }

    // Displays the current account balance
    void checkBalance() {
        cout << "Your balance is " << balance << endl;
    }

    // Withdraws money from account if sufficient balance exists and records transaction
    void withdraw(int amount) {
        if(amount > balance) {
            cout << "Insufficient balance" << endl;
            return;
        }

        balance -= amount;

        transactions.push_back(
            "Withdraw: " + to_string(amount)
            + " | Balance: " + to_string(balance)
        );
        cout << "Amount withdrawn successfully" << endl;
    }

    // Deposits money into account if amount is valid and records transaction
    void deposit(int amount) {
        if(amount <= 0) {
            cout << "Invalid amount" << endl;
            return;
        }

        balance += amount;
        transactions.push_back(
            "Deposit: " + to_string(amount)
            + " | Balance: " + to_string(balance)
        );
        cout << "Amount deposited successfully" << endl;
    }

    // Displays all transactions associated with the account
    void showTransactionHistory() {
        int n = transactions.size();
        if(n == 0) {
            cout << "Zero transactions yet" << endl;
        } else { 
            for(int i = 0; i < n; i++) {
                cout << transactions[i] << endl;
            }
        }
    }

    // Displays complete account details including customer info and transaction count
    void fetchAccountDetails() {
        customer.fetchCustomerDetails();
        cout << "Account no: " << account_no << endl;
        cout << "Balance: " << balance << endl;
        cout << "Total no of transactions: " << transactions.size() << endl;
    }

    // Saves account information including customer data and all transactions to file
    void saveToFile(ofstream &out) {
        out << account_no << endl;
        out << balance << endl;

        customer.saveToFile(out);

        out << transactions.size() << endl;
        for(string t : transactions) {
            out << t << endl;
        }
        out << "---" << endl;
    }

    // Loads account information including customer data and all transactions from file
    void loadFromFile(ifstream &in) {
        int tCount;
        in >> account_no;
        in >> balance;

        customer.loadFromFile(in);

        in >> tCount;
        in.ignore();

        transactions.clear();
        for(int i = 0; i < tCount; i++) {
            string t;
            getline(in, t);
            transactions.push_back(t);
        }

        string dash;
        getline(in, dash);
    }
};

class BankSystem {
private:
    unordered_map<int, Account> data;

public:
    // Creates a new customer account with provided name and age
    void createAccount(string name, int age) {
        Customer cus(name, age);
        Account acc(cus);

        data[acc.getAccountNo()] = acc;
        cout << "Account created successfully!\n" << name << " your account number is " 
        << acc.getAccountNo() << endl;
    }

    // Deposits money into account if account exists
    void deposit(int acc_no, int amount) {
        if(data.find(acc_no) == data.end()) {
            cout << "Invalid account number" << endl;
            return;
        }
        
        data[acc_no].deposit(amount);
    }

    // Withdraws money from account if account exists
    void withdraw(int acc_no, int amount) {
        if(data.find(acc_no) == data.end()) {
            cout << "Invalid account number" << endl;
            return;
        }

        data[acc_no].withdraw(amount);
    }

    // Retrieves and displays complete details for an account
    void getAccountDetails(int acc_no) {
        if(data.find(acc_no) == data.end()) {
            cout << "Invalid account number" << endl;
            return;
        }

        data[acc_no].fetchAccountDetails();
    }

    // Retrieves and displays balance for an account
    void getBalance(int acc_no) {
        if(data.find(acc_no) == data.end()) {
            cout << "Invalid account number" << endl;
            return;
        }

        data[acc_no].checkBalance();
    }

    // Retrieves and displays transaction history for an account
    void showTransactionHistory(int acc_no) {
        if(data.find(acc_no) == data.end()) {
            cout << "Invalid account number" << endl;
            return;
        }
        data[acc_no].showTransactionHistory();
    }

    // Saves all bank data (all accounts and their information) to a file
    void saveDataToFile() {
        ofstream out("bank_data.txt");

        out << data.size() << endl;

        for(auto &pair : data) {
            pair.second.saveToFile(out);
        }

        out.close();
    }
    // Loads all bank data from file and restores account information
    void loadDataFromFile() {
        ifstream in("bank_data.txt");
        if(!in) return;

        int totalAccounts;
        in >> totalAccounts;

        for(int i = 0; i < totalAccounts; i++) {
            Account acc;
            acc.loadFromFile(in);
            data[acc.getAccountNo()] = acc;

            if(acc.getAccountNo() > acc_no)
                acc_no = acc.getAccountNo();
        }

        in.close();
    }

};

// Main function - handles user interface and menu-driven operations
int main() {
    BankSystem bank;
    bank.loadDataFromFile();
    int choice;

    while(true) {
        cout << "1. Create Account" << endl;
        cout << "2. Check account details" << endl;
        cout << "3. Withdraw money" << endl;
        cout << "4. Deposit money" << endl;
        cout << "5. Check account balance" << endl;
        cout << "6. Show transactions history" << endl;
        cout << "Enter any one of the above given options: ";
        cin >> choice;
        
        if(choice == 1) {
            string name = "";
            int age = 0;

            cout << "Enter your name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter your age(<= 18): ";
            cin >> age;
            if(name == "" || age < 18) {
                cout << "Invalid name or age" << endl;
                cout << "-----------------------------\n\n";
            } else {
                bank.createAccount(name, age);
                cout << "-----------------------------\n\n";
            } 
        } else if(choice == 2) {
            int account;
            cout << "Enter account number: ";
            cin >> account;

            bank.getAccountDetails(account);
            cout << "-----------------------------\n\n";
        } else if(choice == 3) {
            int account, amount;
            cout << "Enter account number: ";
            cin >> account;
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            bank.withdraw(account, amount);
            cout << "-----------------------------\n\n";
        } else if(choice == 4) {
            int account, amount;
            cout << "Enter account number: ";
            cin >> account;
            cout << "Enter amount to deposit: ";
            cin >> amount;
            bank.deposit(account, amount);
            cout << "-----------------------------\n\n";
        } else if(choice == 5) {
            int account;
            cout << "Enter account number: ";
            cin >> account;
            bank.getBalance(account);
            cout << "-----------------------------\n\n";
        } else if(choice == 6){
            int account;
            cout << "Enter account number: ";
            cin >> account;
            bank.showTransactionHistory(account);
            cout << "-----------------------------\n\n";
        } else {
            bank.saveDataToFile();
            cout << "Data saved successfully. Exiting...\n";
            break;
        }
    }
}