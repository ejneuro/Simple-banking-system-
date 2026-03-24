#include <fstream>
#include <string>
#include <limits>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <algorithm>

using namespace std;


struct comma_formatter : std::numpunct<char> {
    char do_thousands_sep() const override {
        return ',';    // Use comma as separator
    }
    std::string do_grouping() const override {
        return "\3";    // Group by 3 digits
    }
};

float balance = 0;
float depo;
float wid;
float newbal;
const string FILE_PATH = "/storage/emulated/0/Download/CodingC++/transactions.txt";

void loadBalanceFromFile() {
    ifstream fin(FILE_PATH);
    string line;
    float lastBalance = 1000;

    if (fin.is_open()) {
        while (getline(fin, line)) {
            string searchKey = " | New Balance(Ksh): ";
            size_t pos = line.find(searchKey);
            if (pos != string::npos) {
                // Get the part of the string that contains the number
                string balanceStr = line.substr(pos + searchKey.length());

                // Remove all commas from that string
                balanceStr.erase(remove(balanceStr.begin(), balanceStr.end(), ','), balanceStr.end());

                
                lastBalance = stof(balanceStr);
            }
        }
        fin.close();
        balance = lastBalance;
    } else {
        balance = 1000;
    }

}


void recordTransaction(string type, float amount) {
    ofstream fout(FILE_PATH, ios::app);
    if (fout.is_open()) {
        // Enable commas and 2 decimal places for the file
        fout.imbue(locale(fout.getloc(), new comma_formatter));
        fout << fixed << setprecision(2);

        time_t now = time(0);
        char* dt = ctime(&now);
        string timestamp(dt);
        if (!timestamp.empty() && timestamp.back() == '\n') timestamp.pop_back();

        fout << "[" << timestamp << "] "
             << "Type: " << type << " | Amount(Ksh): " << amount
             << " | New Balance(Ksh): " << balance << "\n";
        fout.close();
    }
}


void deposit() {
    do {
        cout << "Enter the Amount(Minimum Ksh 100): ";
        while (!(cin >> depo)) {
            cout << "Invalid input. Please enter numbers: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while(depo < 100);

    balance += depo;

    recordTransaction("Deposit", depo);
    cout << "\nProcessing..." << endl;
    cout << "Transaction Successful" << endl;
    cout << "New Account Balance: Ksh " << balance << endl;
}

void widthraw() {
    
    loadBalanceFromFile();

    do {
        cout << "\nEnter Amount to Withdraw. Max: " << balance << ": ";
        while (!(cin >> wid)) {
            cout << "Invalid input. Please enter numbers: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (wid < 100) cout << "Minimum Withdrawal is Ksh 100" << endl;
        if (wid > balance) cout << "Insufficient funds!" << endl;
    } while(wid < 100 || wid > balance);

    balance -= wid;

    recordTransaction("Withdrawal", wid);
    cout << "\nProcessing..." << endl;
    cout << "Transaction Successful" << endl;
    cout << "New Account Balance: Ksh " << balance << endl;
}

void viewTransactionHistory() {
    ifstream fin(FILE_PATH);
    string line;


    if (fin.is_open()) {
        bool empty = true;
        while (getline(fin, line)) {
            cout << line << endl;
            empty = false;
        }
        if (empty) cout << "No transactions recorded yet." << endl;
        fin.close();
    } else {
        cout << "No history file found. Start a transaction to create one." << endl;
    }
    cout << "---------------------------\n" << endl;
}

void resetSystem() {
    char confirm;
    cout << "\nWARNING: Delete ALL history and reset balance? (y/n): ";
    cin >> confirm;

    if (toupper(confirm) == 'Y') {
        ofstream fout(FILE_PATH, ios::trunc);
        if (fout.is_open()) {
            balance = 1000;

            fout << "\n  ------MPESA STATEMENTS------"
                 << "\n[SYSTEM RESET] Type: Reset | Amount(Ksh): 0 | New Balance(Ksh): " << balance << "\n";
            fout.close();
            cout << "\n System reset successful." << endl;
        }
    } else {
        cout << "Reset cancelled." << endl;
    }
}

void displayBalance() {
    loadBalanceFromFile(); 
    cout << fixed << setprecision(2);
    cout << "\n-----------------------------" << endl;
    cout << "\n Account Balance: Ksh " << balance << endl;
    cout << "\n-----------------------------" << endl;
}


int main() {

    // Imbue cout with custom comma formatter
    cout.imbue(locale(cout.getloc(), new comma_formatter));
    
    loadBalanceFromFile();

    char option;
    cout << "\n WELCOME TO MPESA 💸💰 "<< endl;

    do {
        cout << "\n--- MENU ---" << endl;
        cout << "B - Check Balance\nD - Deposit\nW - Withdraw\nH - History\nR - Reset\nQ - Quit" << endl;
        cout << "Select: ";
        cin >> option;
        option = toupper(option);

        switch(option) {
        case 'B':
            displayBalance();
            break;
        case 'D':
            deposit();
            break;
        case 'W':
            widthraw();
            break;
        case 'H':
            viewTransactionHistory();
            break;
        case 'R':
            resetSystem();
            break;
        case 'Q':
            cout << "\n Thank you for using MPESA." << endl;
            break;
        default:
            cout << "\n Invalid option." << endl;
        }
    } while (option != 'Q');

    return 0;
}
