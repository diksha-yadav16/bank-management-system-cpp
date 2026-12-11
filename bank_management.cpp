// Bank Management System in C++
// Concepts used: OOP (classes), STL (map, vector), File Handling, Input Validation
//
// How to run:
//   g++ bank_management.cpp -o bank
//   ./bank          (on Windows: bank.exe)

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <limits>
using namespace std;

const string DATA_FILE = "accounts.txt";

// ---------- Helper functions for safe input ----------
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readAmount(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value > 0) return value;
            cout << "Amount must be greater than 0.\n";
        } else {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// ---------- Account class ----------
class Account {
private:
    int accNo;
    string name;
    int pin;
    double balance;
    vector<string> history;

public:
    Account() : accNo(0), pin(0), balance(0) {}
    Account(int a, const string& n, int p, double b)
        : accNo(a), name(n), pin(p), balance(b) {
        history.push_back("Account opened with balance " + to_string(b));
    }

    int getAccNo() const { return accNo; }
    string getName() const { return name; }
    double getBalance() const { return balance; }
    bool checkPin(int p) const { return pin == p; }

    void deposit(double amt, bool log = true) {
        balance += amt;
        if (log) history.push_back("Deposited " + to_string(amt));
    }

    bool withdraw(double amt, bool log = true) {
        if (amt > balance) return false;
        balance -= amt;
        if (log) history.push_back("Withdrew " + to_string(amt));
        return true;
    }

    void addHistory(const string& s) { history.push_back(s); }

    void showHistory() const {
        cout << "\n--- Transaction History ---\n";
        for (size_t i = 0; i < history.size(); i++)
            cout << i + 1 << ". " << history[i] << "\n";
    }

    void save(ofstream& out) const {
        out << accNo << "\n" << name << "\n" << pin << "\n"
            << balance << "\n" << history.size() << "\n";
        for (const string& h : history) out << h << "\n";
    }

    bool load(ifstream& in) {
        string line;
        if (!getline(in, line)) return false;
        accNo = stoi(line);
        getline(in, name);
        getline(in, line); pin = stoi(line);
        getline(in, line); balance = stod(line);
        getline(in, line);
        int n = stoi(line);
        history.clear();
        for (int i = 0; i < n; i++) {
            getline(in, line);
            history.push_back(line);
        }
        return true;
    }
};

// ---------- Bank class ----------
class Bank {
private:
    map<int, Account> accounts;
    int nextAccNo;

    void saveToFile() const {
        ofstream out(DATA_FILE);
        for (const auto& p : accounts) p.second.save(out);
    }

    void loadFromFile() {
        ifstream in(DATA_FILE);
        if (!in) return;  // no file yet, first run
        Account a;
        while (a.load(in)) {
            accounts[a.getAccNo()] = a;
            if (a.getAccNo() >= nextAccNo) nextAccNo = a.getAccNo() + 1;
        }
    }

public:
    Bank() : nextAccNo(1001) { loadFromFile(); }

    void createAccount() {
        cout << "\nEnter your name: ";
        string name;
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }
        int pin = readInt("Set a 4-digit PIN: ");
        if (pin < 1000 || pin > 9999) {
            cout << "PIN must be exactly 4 digits.\n";
            return;
        }
        double initial = readAmount("Initial deposit: ");
        Account acc(nextAccNo, name, pin, initial);
        accounts[nextAccNo] = acc;
        cout << "Account created! Your account number is " << nextAccNo << "\n";
        nextAccNo++;
        saveToFile();
    }

    Account* login() {
        int no = readInt("\nEnter account number: ");
        int pin = readInt("Enter PIN: ");
        auto it = accounts.find(no);
        if (it == accounts.end() || !it->second.checkPin(pin)) {
            cout << "Wrong account number or PIN.\n";
            return nullptr;
        }
        cout << "Welcome, " << it->second.getName() << "!\n";
        return &it->second;
    }

    void accountMenu(Account* acc) {
        while (true) {
            cout << "\n--- Account Menu ---\n"
                 << "1. Check balance\n2. Deposit\n3. Withdraw\n"
                 << "4. Transfer money\n5. Transaction history\n6. Logout\n";
            int ch = readInt("Choose: ");
            if (ch == 1) {
                cout << "Balance: " << acc->getBalance() << "\n";
            } else if (ch == 2) {
                acc->deposit(readAmount("Amount to deposit: "));
                cout << "Deposit successful.\n";
            } else if (ch == 3) {
                double amt = readAmount("Amount to withdraw: ");
                if (acc->withdraw(amt)) cout << "Withdrawal successful.\n";
                else cout << "Insufficient balance.\n";
            } else if (ch == 4) {
                transfer(acc);
            } else if (ch == 5) {
                acc->showHistory();
            } else if (ch == 6) {
                saveToFile();
                cout << "Logged out.\n";
                return;
            } else {
                cout << "Invalid choice.\n";
            }
            saveToFile();
        }
    }

    void transfer(Account* from) {
        int toNo = readInt("Receiver account number: ");
        auto it = accounts.find(toNo);
        if (it == accounts.end()) {
            cout << "Receiver account not found.\n";
            return;
        }
        if (toNo == from->getAccNo()) {
            cout << "You cannot transfer to your own account.\n";
            return;
        }
        double amt = readAmount("Amount to transfer: ");
        if (!from->withdraw(amt, false)) {
            cout << "Insufficient balance.\n";
            return;
        }
        it->second.deposit(amt, false);
        from->addHistory("Transferred " + to_string(amt) + " to account " + to_string(toNo));
        it->second.addHistory("Received " + to_string(amt) + " from account " + to_string(from->getAccNo()));
        cout << "Transfer successful.\n";
    }
};

// ---------- Main ----------
int main() {
    Bank bank;
    while (true) {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n"
             << "1. Create new account\n2. Login\n3. Exit\n";
        int ch = readInt("Choose: ");
        if (ch == 1) {
            bank.createAccount();
        } else if (ch == 2) {
            Account* acc = bank.login();
            if (acc) bank.accountMenu(acc);
        } else if (ch == 3) {
            cout << "Thank you for using the bank. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}