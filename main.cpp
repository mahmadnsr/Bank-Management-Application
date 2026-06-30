#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>

using namespace std;

const string FILE_NAME = "bank.txt";

class Customer {
public:
    int accountNo;
    string name;
    double balance;

    Customer() {}

    Customer(int acc, string n, double bal) {
        accountNo = acc;
        name = n;
        balance = bal;
    }

    string toFileString() {
        stringstream ss;
        ss << accountNo << "|" << name << "|" << fixed << setprecision(2) << balance;
        return ss.str();
    }
};

// Function Prototypes
void addCustomer();
void displayCustomers();
void depositMoney();
void withdrawMoney();
void checkBalance();

int main() {

    int choice;

    while (true) {

        cout << "\n=========================================\n";
        cout << "      BANK MANAGEMENT SYSTEM\n";
        cout << "=========================================\n";

        cout << "1. Add Customer\n";
        cout << "2. Display Customers\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Check Balance\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice : ";

        if(!(cin >> choice) || choice < 1 || choice > 6){
            cin.clear();
            cin.ignore(1000,'\n');
            cout << "\nInvalid Choice!\n";
            continue;
        }

        switch (choice) {

        case 1:
            addCustomer();
            break;

        case 2:
            displayCustomers();
            break;

        case 3:
            depositMoney();
            break;

        case 4:
            withdrawMoney();
            break;

        case 5:
            checkBalance();
            break;

        case 6:
            cout << "\nThank You!\n";
            return 0;

        default:
            cout << "\nInvalid Choice!\n";
        }
    }
}


void addCustomer() {

    ifstream checkFile(FILE_NAME);

    string line;

    int accountNo;
    string name;
    double balance;

    cout << "\nEnter Account Number : ";
    if(!(cin >> accountNo) || accountNo <= 0){
        cin.clear();
        cin.ignore(1000,'\n');
        cout << "\nInvalid Account Number!\n";
        return;
    }
    cin.ignore(1000, '\n');

    // Duplicate Account Check
    while (getline(checkFile, line)) {

        stringstream ss(line);

        string acc, n, bal;

        getline(ss, acc, '|');
        getline(ss, n, '|');
        getline(ss, bal);

        if (stoi(acc) == accountNo) {
            cout << "\nAccount Already Exists!\n";
            checkFile.close();
            return;
        }
    }

    checkFile.close();

    cout << "Enter Customer Name : ";
    getline(cin, name);

    cout << "Enter Initial Balance : ";
    if(!(cin >> balance) || balance < 0){
        cin.clear();
        cin.ignore(1000,'\n');
        cout << "\nInvalid Initial Balance!\n";
        return;
    }
    

    Customer c(accountNo, name, balance);

    ofstream file(FILE_NAME, ios::app);

    if (!file) {
        cout << "\nUnable to Open File!\n";
        return;
    }

    file << c.toFileString() << endl;

    file.close();

    cout << "\nCustomer Added Successfully!\n";
}



void displayCustomers() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    string line;

    cout << "\n============================================================\n";
    cout << left
         << setw(15) << "Account No"
         << setw(30) << "Customer Name"
         << setw(15) << "Balance" << endl;

    cout << "============================================================\n";

    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        cout << left
             << setw(15) << acc
             << setw(30) << name
             << setw(15) << balance
             << endl;
    }

    file.close();
}
void depositMoney() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    int accountNo;

    cout << "\nEnter Account Number : ";

    if (!(cin >> accountNo) || accountNo <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Account Number!\n";
        file.close();
        return;
    }

    string line;
    bool found = false;

    // First check whether account exists
    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        if (stoi(acc) == accountNo) {
            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nAccount Not Found!\n";
        return;
    }

    double amount;

    cout << "Enter Deposit Amount : ";

    if (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Amount!\n";
        return;
    }

    file.open(FILE_NAME);
    ofstream temp("temp.txt");

    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        double bal = stod(balance);

        if (stoi(acc) == accountNo) {

            bal += amount;

            temp << acc << "|"
                << name << "|"
                << fixed << setprecision(2)
                << bal << endl;

            cout << "\nAmount Deposited Successfully!\n";
        }
        else {

            temp << acc << "|"
                 << name << "|"
                 << balance << endl;
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());
}
void withdrawMoney() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    int accountNo;

    cout << "\nEnter Account Number : ";

    if (!(cin >> accountNo) || accountNo <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Account Number!\n";
        file.close();
        return;
    }

    string line;
    bool found = false;

    // First check whether account exists
    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        if (stoi(acc) == accountNo) {
            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nAccount Not Found!\n";
        return;
    }

    double amount;

    cout << "Enter Withdrawal Amount : ";

    if (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Amount!\n";
        return;
    }

    file.open(FILE_NAME);
    ofstream temp("temp.txt");

    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        double bal = stod(balance);

        if (stoi(acc) == accountNo) {

            if (amount > bal) {

                cout << "\nInsufficient Balance!\n";

                temp << acc << "|"
                    << name << "|"
                    << fixed << setprecision(2)
                    << bal << endl;
            }
            else {

                bal -= amount;

                temp << acc << "|"
                    << name << "|"
                    << fixed << setprecision(2)
                    << bal << endl;

                cout << "\nWithdrawal Successful!\n";
            }
        }
        else {

            temp << acc << "|"
                 << name << "|"
                 << balance << endl;
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());
}
void checkBalance() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    int accountNo;

    cout << "\nEnter Account Number : ";
    if(!(cin >> accountNo) || accountNo <= 0){
        cin.clear();
        cin.ignore(1000,'\n');
        cout << "\nInvalid Account Number!\n";
        file.close();
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        string acc, name, balance;

        getline(ss, acc, '|');
        getline(ss, name, '|');
        getline(ss, balance);

        if (stoi(acc) == accountNo) {

            cout << "\n========== ACCOUNT DETAILS ==========\n";
            cout << "Account Number : " << acc << endl;
            cout << "Customer Name  : " << name << endl;
            cout << "Current Balance: Rs. " << balance << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nAccount Not Found!\n";
    }
}