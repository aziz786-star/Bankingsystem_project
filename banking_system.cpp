#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
using namespace std;

class Account {
private:
    int accountNumber;
    char name[100];
    double balance;

public:
    Account() {}

    Account(int accNum, const string& accName, double initialDeposit)
        : accountNumber(accNum), balance(initialDeposit) {
        strncpy(name, accName.c_str(), sizeof(name));
        name[sizeof(name) - 1] = '\0'; 
    }

    void deposit(double amount) {
        if (amount > 0)
            balance += amount;
        else
            cout << "Invalid deposit amount.\n";
    }

    void withdraw(double amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient balance.\n";
    }

    void display() const {
        cout << "Account Number: " << accountNumber << "\n"
             << "Name: " << name << "\n"
             << "Balance: $" << balance << "\n";
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
    string getName() const { return name; }

    // File I/O methods
    void writeToFile(fstream& out) {
        out.write(reinterpret_cast<char*>(this), sizeof(Account));
    }

    void readFromFile(fstream& in) {
        in.read(reinterpret_cast<char*>(this), sizeof(Account));
    }
};

class Bank {
private:
    vector<Account> accounts;
    const string filename = "accounts.dat";

    Account* findAccount(int accNum) {
        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum)
                return &acc;
        }
        return nullptr;
    }

    void loadAccountsFromFile() {
        fstream file(filename, ios::in | ios::binary);
        if (!file) return;

        Account acc;
        while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
            accounts.push_back(acc);
        }
        file.close();
    }

    void saveAccountsToFile() {
        fstream file(filename, ios::out | ios::binary | ios::trunc);
        for (auto& acc : accounts) {
            acc.writeToFile(file);
        }
        file.close();
    }

public:
    Bank() {
        loadAccountsFromFile();
    }

    ~Bank() {
        saveAccountsToFile();
    }

    void createAccount() {
        int accNum;
        string name;
        double deposit;

        cout << "Enter Account Number: ";
        cin >> accNum;

        if (findAccount(accNum)) {
            cout << "Account with this number already exists.\n";
            return;
        }

        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Initial Deposit: ";
        cin >> deposit;

        accounts.push_back(Account(accNum, name, deposit));
        saveAccountsToFile();
        cout << "Account created successfully.\n";
    }

    void depositMoney() {
        int accNum;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account* acc = findAccount(accNum);
        if (acc) {
            cout << "Enter amount to deposit: ";
            cin >> amount;
            acc->deposit(amount);
            saveAccountsToFile();
            cout << "Deposit successful.\n";
        } else {
            cout << "Account not found.\n";
        }
    }

    void withdrawMoney() {
        int accNum;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account* acc = findAccount(accNum);
        if (acc) {
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            acc->withdraw(amount);
            saveAccountsToFile();
        } else {
            cout << "Account not found.\n";
        }
    }

    void checkBalance() {
        int accNum;
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account* acc = findAccount(accNum);
        if (acc) {
            cout << "Current Balance: $" << acc->getBalance() << "\n";
        } else {
            cout << "Account not found.\n";
        }
    }

    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "No accounts to display.\n";
            return;
        }

        for (const auto& acc : accounts) {
            acc.display();
            cout << "------------------\n";
        }
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n====== Bank Management System ======\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.depositMoney(); break;
            case 3: bank.withdrawMoney(); break;
            case 4: bank.checkBalance(); break;
            case 5: bank.displayAllAccounts(); break;
            case 6: cout << "Thank you for using the system.\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    return 0;
}
