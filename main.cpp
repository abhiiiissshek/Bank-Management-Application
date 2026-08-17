#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;

class Account {
private:
    long long accountNumber;
    string customerName;
    double balance;

public:
    Account() : accountNumber(0), customerName(""), balance(0.0) {}
    Account(long long number, const string& name, double amount = 0.0)
        : accountNumber(number), customerName(name), balance(amount) {}

    long long getAccountNumber() const { return accountNumber; }
    string getCustomerName() const { return customerName; }
    double getBalance() const { return balance; }

    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }
};

class Bank {
private:
    vector<Account> accounts;
    const string fileName = "accounts.txt";

    Account* findAccount(long long number) {
        for (auto& account : accounts)
            if (account.getAccountNumber() == number) return &account;
        return nullptr;
    }

    void saveData() const {
        ofstream file(fileName);
        for (const auto& account : accounts) {
            file << account.getAccountNumber() << '|'
                 << account.getCustomerName() << '|'
                 << fixed << setprecision(2) << account.getBalance() << '\n';
        }
    }

    void loadData() {
        accounts.clear();
        ifstream file(fileName);
        long long number;
        string name;
        double balance;
        char separator;

        while (file >> number >> separator && separator == '|') {
            getline(file, name, '|');
            if (file >> balance)
                accounts.emplace_back(number, name, balance);
        }
    }

    long long getAccountNumber() const {
        long long number;
        cout << "Enter account number: ";
        cin >> number;
        return number;
    }

public:
    Bank() { loadData(); }

    void createAccount() {
        long long number;
        string name;

        cout << "\n--- Create Account ---\n";
        cout << "Enter account number: ";
        cin >> number;

        if (findAccount(number)) {
            cout << "Account already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter customer name: ";
        getline(cin, name);

        accounts.emplace_back(number, name, 0.0);
        saveData();
        cout << "Account created successfully.\n";
    }

    void depositMoney() {
        cout << "\n--- Deposit Money ---\n";
        long long number = getAccountNumber();
        Account* account = findAccount(number);

        if (!account) {
            cout << "Account not found.\n";
            return;
        }

        double amount;
        cout << "Enter deposit amount: ";
        cin >> amount;

        if (account->deposit(amount)) {
            saveData();
            cout << "Deposit successful.\n";
            cout << "Current balance: Rs. " << fixed << setprecision(2)
                 << account->getBalance() << '\n';
        } else {
            cout << "Invalid deposit amount.\n";
        }
    }

    void withdrawMoney() {
        cout << "\n--- Withdraw Money ---\n";
        long long number = getAccountNumber();
        Account* account = findAccount(number);

        if (!account) {
            cout << "Account not found.\n";
            return;
        }

        double amount;
        cout << "Enter withdrawal amount: ";
        cin >> amount;

        if (account->withdraw(amount)) {
            saveData();
            cout << "Withdrawal successful.\n";
            cout << "Current balance: Rs. " << fixed << setprecision(2)
                 << account->getBalance() << '\n';
        } else {
            cout << "Invalid amount or insufficient balance.\n";
        }
    }

    void checkBalance() {
        cout << "\n--- Balance Inquiry ---\n";
        long long number = getAccountNumber();
        Account* account = findAccount(number);

        if (!account) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Customer: " << account->getCustomerName() << '\n';
        cout << "Account No.: " << account->getAccountNumber() << '\n';
        cout << "Balance: Rs. " << fixed << setprecision(2)
             << account->getBalance() << '\n';
    }

    void displayAccounts() const {
        cout << "\n--- All Accounts ---\n";

        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }

        cout << left << setw(18) << "Account No."
             << setw(25) << "Customer Name"
             << "Balance\n";
        cout << string(58, '-') << '\n';

        for (const auto& account : accounts) {
            cout << left << setw(18) << account.getAccountNumber()
                 << setw(25) << account.getCustomerName()
                 << "Rs. " << fixed << setprecision(2)
                 << account.getBalance() << '\n';
        }
    }

    void run() {
        int choice;
        do {
            cout << "\n========== BANK MANAGEMENT APPLICATION ==========\n";
            cout << "1. Create Account\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Check Balance\n";
            cout << "5. Display All Accounts\n";
            cout << "6. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: createAccount(); break;
                case 2: depositMoney(); break;
                case 3: withdrawMoney(); break;
                case 4: checkBalance(); break;
                case 5: displayAccounts(); break;
                case 6: cout << "Thank you for using the Bank Management Application.\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 6);
    }
};

int main() {
    Bank bank;
    bank.run();
    return 0;
}
