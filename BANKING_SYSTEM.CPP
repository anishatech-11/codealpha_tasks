#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ———————————————————— Transaction Class ————————————————————

class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) : type(t), amount(a) {}
};

// ———————————————————— Account Class ————————————————————

class Account {
private:
    int accountNumber;
    string holderName;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNum, string name) {
        accountNumber = accNum;
        holderName = name;
        balance = 0.0;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    string getHolderName() const {
        return holderName;
    }

    void deposit(double amt) {
        balance += amt;
        history.push_back(Transaction("Deposit", amt));
        cout << "✔️ Deposited: " << amt << "\n";
    }

    void withdraw(double amt) {
        if (amt <= balance) {
            balance -= amt;
            history.push_back(Transaction("Withdrawal", amt));
            cout << "✔️ Withdrawn: " << amt << "\n";
        } else {
            cout << "❌ Not enough balance!\n";
        }
    }

    void showTransactions() const {
        if (history.empty()) {
            cout << "No transactions yet.\n";
            return;
        }
        for (auto &t : history) {
            cout << " - " << t.type << ": " << t.amount << "\n";
        }
    }
};

// ———————————————————— Bank Class ————————————————————

class Bank {
private:
    vector<Account> accounts;

    Account* findAccount(int accNum) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNum)
                return &acc;
        }
        return nullptr;
    }

public:
    void createAccount() {
        int accNum;
        string name;
        cout << "Enter Account Number: ";
        cin >> accNum;
        cout << "Enter Holder Name: ";
        cin.ignore();
        getline(cin, name);

        if (findAccount(accNum) != nullptr) {
            cout << "❌ Account already exists!\n";
            return;
        }
        accounts.push_back(Account(accNum, name));
        cout << "✔️ Account created!\n";
    }

    void deposit() {
        int accNum;
        double amt;
        cout << "Account number: ";
        cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "❌ Account not found!\n";
            return;
        }
        cout << "Amount to deposit: ";
        cin >> amt;
        acc->deposit(amt);
    }

    void withdraw() {
        int accNum;
        double amt;
        cout << "Account number: ";
        cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "❌ Account not found!\n";
            return;
        }
        cout << "Amount to withdraw: ";
        cin >> amt;
        acc->withdraw(amt);
    }

    void transfer() {
        int from, to;
        double amt;
        cout << "From account #: ";
        cin >> from;
        cout << "To account #: ";
        cin >> to;
        Account* src = findAccount(from);
        Account* dst = findAccount(to);

        if (!src || !dst) {
            cout << "❌ One or both accounts not found!\n";
            return;
        }
        cout << "Amount to transfer: ";
        cin >> amt;
        if (amt > src->getBalance()) {
            cout << "❌ Not enough balance in source!\n";
            return;
        }

        src->withdraw(amt);
        dst->deposit(amt);
        cout << "✔️ Transfer complete!\n";
    }

    void showAccount() {
        int accNum;
        cout << "Account number: ";
        cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "❌ Account not found!\n";
            return;
        }
        cout << "\n— Account Details —\n";
        cout << "Account #: " << acc->getAccountNumber() << "\n";
        cout << "Name: " << acc->getHolderName() << "\n";
        cout << "Balance: " << acc->getBalance() << "\n";
        cout << "Transactions:\n";
        acc->showTransactions();
    }

    void listAll() {
        if (accounts.empty()) {
            cout << "No accounts yet.\n";
            return;
        }
        for (auto &acc : accounts) {
            cout << "Acct#: " << acc.getAccountNumber()
                 << " | Holder: " << acc.getHolderName()
                 << " | Balance: " << acc.getBalance() << "\n";
        }
    }
};

// ———————————————————— Main ————————————————————

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n—— Banking System Menu ————\n"
             << "1. Create Account\n"
             << "2. Deposit\n"
             << "3. Withdraw\n"
             << "4. Transfer\n"
             << "5. Show Account Info\n"
             << "6. List All Accounts\n"
             << "7. Exit\n"
             << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.deposit(); break;
            case 3: bank.withdraw(); break;
            case 4: bank.transfer(); break;
            case 5: bank.showAccount(); break;
            case 6: bank.listAll(); break;
            case 7: cout << "👋 Bye!\n"; break;
            default: cout << "❌ Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
