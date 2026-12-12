#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

struct stClient {
    string accountNumber;
    string pinCode;
    string clientName;
    string phone;
    double balance;
};

enum enMainMenuOption {
    eLogout = 1,
    eCheckBalance = 2,
    eDeposit = 3,
    eNormalWithdraw = 4,
    eQuickWithdraw = 5
};

vector<string> splitLine(string line, string delim = "#//#") {
    vector<string> parts;
    size_t pos = 0;
    string token;

    while ((pos = line.find(delim)) != string::npos) {
        token = line.substr(0, pos);
        parts.push_back(token);
        line.erase(0, pos + delim.length());
    }
    parts.push_back(line);

    return parts;
}

stClient convertLineToClient(const vector<string>& parts) {
    stClient client;
    client.accountNumber = parts[0];
    client.pinCode = parts[1];
    client.clientName = parts[2];
    client.phone = parts[3];
    client.balance = stod(parts[4]);
    return client;
}

string convertClientToLine(const stClient& client, const string& delim = "#//#") {
    return client.accountNumber + delim +
           client.pinCode + delim +
           client.clientName + delim +
           client.phone + delim +
           to_string(client.balance);
}

void saveClientBalanceToFile(const string& fileName, const stClient& updatedClient) {
    ifstream inFile(fileName);
    if (!inFile.is_open()) {
        cout << "Error: Could not open file to save changes!" << endl;
        return;
    }

    vector<string> lines;
    string line;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        vector<string> parts = splitLine(line);
        if (parts.size() >= 5 && parts[0] == updatedClient.accountNumber) {
            lines.push_back(convertClientToLine(updatedClient));
        } else {
            lines.push_back(line);
        }
    }
    inFile.close();

    ofstream outFile(fileName, ios::trunc);
    if (!outFile.is_open()) {
        cout << "Error: Could not write to file!" << endl;
        return;
    }

    for (const string& updatedLine : lines) {
        outFile << updatedLine << endl;
    }
    outFile.close();
}

bool login(const string& fileName, stClient& loggedInClient) {
    string inputAccount, inputPin;
    bool isFound = false;
    bool isFirstAttempt = true;

    do {
        if (!isFirstAttempt) {
            system("cls");
            cout << "Invalid Account Number or PIN Code! Please try again.\n";
        }
        isFirstAttempt = false;

        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "Error: Could not open file '" << fileName << "'!" << endl;
            return false;
        }

        cout << "\n=== Client Login ===" << endl;
        cout << "Enter Account Number: ";
        if (!(cin >> inputAccount)) return false;
        cout << "Enter PIN Code: ";
        cin >> inputPin;

        string line;
        isFound = false;

        while (getline(file, line)) {
            if (line.empty()) continue;

            vector<string> parts = splitLine(line);
            if (parts.size() >= 5) {
                stClient currentClient = convertLineToClient(parts);

                if (currentClient.accountNumber == inputAccount && currentClient.pinCode == inputPin) {
                    loggedInClient = currentClient;
                    isFound = true;
                    break;
                }
            }
        }

        file.close();

    } while (!isFound);

    return true;
}

void showMainMenuHeader(const stClient& client) {
    system("cls");
    cout << "==========================================" << endl;
    cout << "          ATM Main Menu Screen            " << endl;
    cout << "==========================================" << endl;
    cout << "Welcome, " << client.clientName
         << " | Balance: $" << client.balance << endl;
    cout << "------------------------------------------" << endl;
    cout << "\t[1] Logout" << endl;
    cout << "\t[2] Check Balance" << endl;
    cout << "\t[3] Deposit" << endl;
    cout << "\t[4] Normal Withdraw" << endl;
    cout << "\t[5] Quick Withdraw" << endl;
    cout << "==========================================" << endl;
}

int readMainMenuChoice() {
    int choice = 0;
    do {
        cout << "Choose what do you want to do? [1 to 5]: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        if (choice < 1 || choice > 5) {
            cout << "Invalid choice! Please enter a number between 1 and 5.\n";
        }
    } while (choice < 1 || choice > 5);

    return choice;
}

void checkBalance(const stClient& client) {
    system("cls");
    cout << "==========================================" << endl;
    cout << "           Check Balance Screen           " << endl;
    cout << "==========================================" << endl;
    cout << "Account Number : " << client.accountNumber << endl;
    cout << "Client Name    : " << client.clientName << endl;
    cout << "Current Balance: $" << client.balance << endl;
    cout << "==========================================" << endl;

    cout << "\nPress Enter to return to main menu...";
    cin.ignore(10000, '\n');
    cin.get();
}

void deposit(stClient& client) {
    double amount = 0.0;

    do {
        system("cls");
        cout << "==========================================" << endl;
        cout << "              Deposit Screen              " << endl;
        cout << "==========================================" << endl;
        cout << "Your Balance is: $" << client.balance << endl;
        cout << "Enter a positive deposit amount: $";
        cin >> amount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            amount = -1.0;
            cout << "Invalid input! Please enter a valid number." << endl;
            cout << "Press Enter to try again...";
            cin.get();
        } else if (amount <= 0) {
            cout << "Amount must be greater than zero! Try again." << endl;
            cout << "Press Enter to continue...";
            cin.ignore(10000, '\n');
            cin.get();
        } else {
            break;
        }

    } while (true);

    char confirm = 'n';
    cout << "\nAre you sure you want to deposit $" << amount << "? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        client.balance += amount;
        cout << "Deposited successfully! New balance is: $" << client.balance << endl;
    } else {
        cout << "Transaction cancelled." << endl;
    }

    cout << "Press Enter to return to menu...";
    cin.ignore(10000, '\n');
    cin.get();
}

void normalWithdraw(stClient& client) {
    int amount = 0;

    do {
        system("cls");
        cout << "==========================================" << endl;
        cout << "           Normal Withdraw Screen         " << endl;
        cout << "==========================================" << endl;
        cout << "Your Balance is: $" << client.balance << endl;
        cout << "Enter an amount multiple of 5's (0 to go back): $";
        cin >> amount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            amount = -1;
            cout << "Invalid input! Please enter a valid number." << endl;
            cout << "Press Enter to try again...";
            cin.get();
            continue;
        }

        if (amount == 0) {
            return;
        }

        if (amount < 0 || amount % 5 != 0) {
            cout << "Amount must be a positive multiple of 5! Try again." << endl;
            cout << "Press Enter to continue...";
            cin.ignore(10000, '\n');
            cin.get();
        } else if (amount > client.balance) {
            cout << "Amount exceeds your current balance ($" << client.balance << ")! Try again." << endl;
            cout << "Press Enter to continue...";
            cin.ignore(10000, '\n');
            cin.get();
        } else {
            break;
        }

    } while (true);

    char confirm = 'n';
    cout << "\nAre you sure you want to withdraw $" << amount << "? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        client.balance -= amount;
        cout << "Done successfully! New balance is: $" << client.balance << endl;
    } else {
        cout << "Transaction cancelled." << endl;
    }

    cout << "Press Enter to return to menu...";
    cin.ignore(10000, '\n');
    cin.get();
}

double getQuickWithdrawAmount(int option) {
    switch (option) {
        case 1: return 20.0;
        case 2: return 50.0;
        case 3: return 100.0;
        case 4: return 200.0;
        case 5: return 400.0;
        case 6: return 600.0;
        case 7: return 800.0;
        case 8: return 1000.0;
        default: return 0.0;
    }
}

void quickWithdraw(stClient& client) {
    int option = 0;

    do {
        system("cls");
        cout << "==========================================" << endl;
        cout << "            Quick Withdraw Screen         " << endl;
        cout << "==========================================" << endl;
        cout << "\t[1] 20\t\t[2] 50" << endl;
        cout << "\t[3] 100\t\t[4] 200" << endl;
        cout << "\t[5] 400\t\t[6] 600" << endl;
        cout << "\t[7] 800\t\t[8] 1000" << endl;
        cout << "\t[9] Exit to Menu" << endl;
        cout << "==========================================" << endl;
        cout << "Your Balance is: $" << client.balance << endl;
        cout << "Choose what to withdraw from [1 to 9]: ";
        cin >> option;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            option = 0;
        }

        if (option == 9) {
            return;
        }

        if (option < 1 || option > 9) {
            cout << "Invalid option! Press Enter to try again...";
            cin.ignore(10000, '\n');
            cin.get();
            continue;
        }

        double withdrawAmount = getQuickWithdrawAmount(option);

        if (withdrawAmount > client.balance) {
            cout << "\nAmount exceeds your current balance! Make another choice." << endl;
            cout << "Press Enter to continue...";
            cin.ignore(10000, '\n');
            cin.get();
        } else {
            char confirm = 'n';
            cout << "\nAre you sure you want to withdraw $" << withdrawAmount << "? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                client.balance -= withdrawAmount;
                cout << "Done successfully! New balance is: $" << client.balance << endl;
                cout << "Press Enter to return to menu...";
                cin.ignore(10000, '\n');
                cin.get();
                return;
            } else {
                cout << "Transaction cancelled. Press Enter to return...";
                cin.ignore(10000, '\n');
                cin.get();
                return;
            }
        }
    } while (true);
}

void logoutScreen(const string& fileName, const stClient& client) {
    saveClientBalanceToFile(fileName, client);
    system("cls");
    cout << "==========================================" << endl;
    cout << "          Logging out... Goodbye!         " << endl;
    cout << "==========================================" << endl;
    cout << "Session ended for: " << client.clientName << endl;
    cout << "Press Enter to return to Login screen...";
    cin.ignore(10000, '\n');
    cin.get();
}

void runMainMenu(const string& fileName, stClient& client) {
    int choice = 0;

    do {
        showMainMenuHeader(client);
        choice = readMainMenuChoice();

        switch (static_cast<enMainMenuOption>(choice)) {
            case eLogout:
                logoutScreen(fileName, client);
                break;

            case eCheckBalance:
                checkBalance(client);
                break;

            case eDeposit:
                deposit(client);
                saveClientBalanceToFile(fileName, client);
                break;

            case eNormalWithdraw:
                normalWithdraw(client);
                saveClientBalanceToFile(fileName, client);
                break;

            case eQuickWithdraw:
                quickWithdraw(client);
                saveClientBalanceToFile(fileName, client);
                break;
        }

    } while (choice != eLogout);
}

void startAtm(const string& fileName) {
    while (true) {
        stClient currentUser;
        if (login(fileName, currentUser)) {
            runMainMenu(fileName, currentUser);
        } else {
            break;
        }
    }
}

int main() {
    startAtm("Clients.txt");
    return 0;
}
