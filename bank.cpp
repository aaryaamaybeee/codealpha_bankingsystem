#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
};

class Account {
private:
    double balance;
    vector<Transaction> history;

public:
    Account() {
        balance = 0;
    }

    void deposit(double amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
        cout << "Deposit Successful!\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient Balance!\n";
            return;
        }

        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount));
        cout << "Withdrawal Successful!\n";
    }

    void transfer(Account &receiver, double amount) {
        if (amount > balance) {
            cout << "Insufficient Balance!\n";
            return;
        }

        balance -= amount;
        receiver.balance += amount;

        history.push_back(Transaction("Transferred", amount));
        receiver.history.push_back(Transaction("Received", amount));

        cout << "Transfer Successful!\n";
    }

    void showBalance() {
        cout << "Current Balance: ₹" << balance << endl;
    }

    void showHistory() {
        cout << "\nTransaction History\n";

        if (history.empty()) {
            cout << "No Transactions Yet.\n";
            return;
        }

        for (int i = 0; i < history.size(); i++) {
            cout << history[i].type << " : ₹" << history[i].amount << endl;
        }
    }
};

class Customer {
public:
    string name;
    int accountNumber;
    Account account;

    Customer(string n, int accNo) {
        name = n;
        accountNumber = accNo;
    }

    void displayDetails() {
        cout << "\nCustomer Name : " << name << endl;
        cout << "Account Number : " << accountNumber << endl;
        account.showBalance();
    }
};

int main() {

    Customer customer1("Aarya",1001);
    Customer customer2("Rahul",1002);

    int choice;
    double amount;

    do {

        cout << "\n====== BANKING SYSTEM ======\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer Money\n";
        cout << "4. View Balance\n";
        cout << "5. Transaction History\n";
        cout << "6. Customer Details\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice){

        case 1:
            cout<<"Enter Amount: ";
            cin>>amount;
            customer1.account.deposit(amount);
            break;

        case 2:
            cout<<"Enter Amount: ";
            cin>>amount;
            customer1.account.withdraw(amount);
            break;

        case 3:
            cout<<"Enter Amount: ";
            cin>>amount;
            customer1.account.transfer(customer2.account,amount);
            break;

        case 4:
            customer1.account.showBalance();
            break;

        case 5:
            customer1.account.showHistory();
            break;

        case 6:
            customer1.displayDetails();
            break;

        case 7:
            cout<<"Thank You!\n";
            break;

        default:
            cout<<"Invalid Choice!\n";
        }

    }while(choice!=7);

    return 0;
}
