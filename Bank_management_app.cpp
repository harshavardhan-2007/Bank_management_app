#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() const {
        return accNo;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient Balance!\n";
    }

    float getBalance() const {
        return balance;
    }
};

void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);
    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));
    outFile.close();
    cout << "Account Created Successfully!\n";
}

void displayAll() {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        acc.showAccount();
    }
    inFile.close();
}

void modifyAccount(int accNo, int type) {
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    bool found = false;

    while (!file.eof() && !found) {
        streampos pos = file.tellg();
        file.read(reinterpret_cast<char*>(&acc), sizeof(acc));

        if (acc.getAccNo() == accNo) {
            float amt;
            if (type == 1) {
                cout << "Enter deposit amount: ";
                cin >> amt;
                acc.deposit(amt);
            } else {
                cout << "Enter withdrawal amount: ";
                cin >> amt;
                acc.withdraw(amt);
            }

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&acc), sizeof(acc));
            cout << "Transaction Successful!\n";
            found = true;
        }
    }

    file.close();
    if (!found)
        cout << "Account Not Found!\n";
}

void checkBalance(int accNo) {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() == accNo) {
            acc.showAccount();
            found = true;
        }
    }

    inFile.close();
    if (!found)
        cout << "Account Not Found!\n";
}

int main() {
    int choice, accNo;

    do {
        cout << "\n--- BANK MANAGEMENT SYSTEM ---\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Check Balance\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;
        case 2:
            displayAll();
            break;
        case 3:
            cout << "Enter Account No: ";
            cin >> accNo;
            modifyAccount(accNo, 1);
            break;
        case 4:
            cout << "Enter Account No: ";
            cin >> accNo;
            modifyAccount(accNo, 2);
            break;
        case 5:
            cout << "Enter Account No: ";
            cin >> accNo;
            checkBalance(accNo);
            break;
        case 6:
            cout << "Thank you!\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
