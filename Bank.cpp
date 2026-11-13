#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

// خيارات القائمة الرئيسية
enum enMainMenuOptions {
    eListClients = 1,
    eAddNewClient = 2,
    eDeleteClient = 3,
    eUpdateClient = 4,
    eFindClient = 5,
    eTransactions = 6,
    eExit = 7
};

// خيارات قائمة المعاملات (Transactions)
enum enTransactionsMenuOptions {
    eDeposit = 1,
    eWithdraw = 2,
    eShowTotalBalances = 3,
    eShowMainMenu = 4
};

struct stClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0.0;
};

// إعلان مسبق للدوال الرئيسية
void ShowMainMenu(unordered_map<string, stClient>& mapClients);
void ShowTransactionsMenu(unordered_map<string, stClient>& mapClients);

// تقسيم السطر النصي
vector<string> SplitString(string S1, string Delim) {
    vector<string> vString;
    size_t pos = 0;
    string sWord;
    while ((pos = S1.find(Delim)) != string::npos) {
        sWord = S1.substr(0, pos);
        if (sWord != "") vString.push_back(sWord);
        S1.erase(0, pos + Delim.length());
    }
    if (S1 != "") vString.push_back(S1);
    return vString;
}

// تحويل السطر إلى هيكل بيانات
stClient ConvertLineToRecord(string Line, string Seperator = "#//#") {
    stClient Client;
    vector<string> vData = SplitString(Line, Seperator);
    if (vData.size() >= 5) {
        Client.AccountNumber = vData[0];
        Client.PinCode = vData[1];
        Client.Name = vData[2];
        Client.Phone = vData[3];
        Client.AccountBalance = stod(vData[4]);
    }
    return Client;
}

// تحويل الهيكل إلى سطر نصي
string ConvertRecordToLine(const stClient& Client, string Seperator = "#//#") {
    return Client.AccountNumber + Seperator +
           Client.PinCode + Seperator +
           Client.Name + Seperator +
           Client.Phone + Seperator +
           to_string(Client.AccountBalance);
}

// تحميل البيانات إلى الذاكرة بتعقيد O(N) مرة واحدة عند التشغيل
unordered_map<string, stClient> LoadClientsDataFromFile(string FileName) {
    unordered_map<string, stClient> mapClients;
    ifstream MyFile(FileName);
    if (MyFile.is_open()) {
        string Line;
        while (getline(MyFile, Line)) {
            if (!Line.empty()) {
                stClient Client = ConvertLineToRecord(Line);
                mapClients[Client.AccountNumber] = Client;
            }
        }
        MyFile.close();
    }
    return mapClients;
}

// حفظ البيانات إلى الملف
void SaveClientsDataToFile(string FileName, const unordered_map<string, stClient>& mapClients) {
    ofstream MyFile(FileName, ios::out);
    if (MyFile.is_open()) {
        for (const auto& pair : mapClients) {
            MyFile << ConvertRecordToLine(pair.second) << "\n";
        }
        MyFile.close();
    }
}

void PrintClientRecordLine(const stClient& Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber
         << "| " << setw(10) << left << Client.PinCode
         << "| " << setw(30) << left << Client.Name
         << "| " << setw(15) << left << Client.Phone
         << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintClientCard(const stClient& Client) {
    cout << "\n-----------------------------------\n";
    cout << "Account Number  : " << Client.AccountNumber << "\n";
    cout << "Pin Code        : " << Client.PinCode << "\n";
    cout << "Name            : " << Client.Name << "\n";
    cout << "Phone           : " << Client.Phone << "\n";
    cout << "Account Balance : " << Client.AccountBalance << "\n";
    cout << "-----------------------------------\n";
}

// 1. إظهار القائمة
void ShowAllClientsScreen(const unordered_map<string, stClient>& mapClients) {
    cout << "\n\t\t\t\tClient List (" << mapClients.size() << ") Client(s).";
    cout << "\n_____________________________________________________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number"
         << "| " << left << setw(10) << "Pin Code"
         << "| " << left << setw(30) << "Client Name"
         << "| " << left << setw(15) << "Phone"
         << "| " << left << setw(12) << "Balance";
    cout << "\n_____________________________________________________________________________________________\n\n";

    if (mapClients.empty()) {
        cout << "\t\t\tNo Clients Available In the System!\n";
    } else {
        for (const auto& pair : mapClients) {
            PrintClientRecordLine(pair.second);
            cout << "\n";
        }
    }
    cout << "_____________________________________________________________________________________________\n";
}

// 2. إضافة عميل جديد
void ShowAddNewClientsScreen(unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen\n";
    cout << "-----------------------------------\n";

    char AddMore = 'Y';
    do {
        stClient Client;
        cout << "Enter Account Number? ";
        getline(cin >> ws, Client.AccountNumber);

        while (mapClients.find(Client.AccountNumber) != mapClients.end()) {
            cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
            getline(cin >> ws, Client.AccountNumber);
        }

        cout << "Enter PinCode? ";
        getline(cin, Client.PinCode);
        cout << "Enter Name? ";
        getline(cin, Client.Name);
        cout << "Enter Phone? ";
        getline(cin, Client.Phone);
        cout << "Enter AccountBalance? ";
        cin >> Client.AccountBalance;

        mapClients[Client.AccountNumber] = Client;
        SaveClientsDataToFile(ClientsFileName, mapClients);

        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

// 3. حذف عميل
void ShowDeleteClientScreen(unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen\n";
    cout << "-----------------------------------\n";

    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    auto it = mapClients.find(AccountNumber);
    if (it != mapClients.end()) {
        PrintClientCard(it->second);
        char Answer = 'n';
        cout << "\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;

        if (tolower(Answer) == 'y') {
            mapClients.erase(it);
            SaveClientsDataToFile(ClientsFileName, mapClients);
            cout << "\nClient Deleted Successfully.\n";
        }
    } else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!\n";
    }
}

// 4. تحديث بيانات عميل
void ShowUpdateClientScreen(unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen\n";
    cout << "-----------------------------------\n";

    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    auto it = mapClients.find(AccountNumber);
    if (it != mapClients.end()) {
        PrintClientCard(it->second);
        char Answer = 'n';
        cout << "\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;

        if (tolower(Answer) == 'y') {
            stClient& Client = it->second;
            cout << "\nEnter PinCode? ";
            getline(cin >> ws, Client.PinCode);
            cout << "Enter Name? ";
            getline(cin, Client.Name);
            cout << "Enter Phone? ";
            getline(cin, Client.Phone);
            cout << "Enter AccountBalance? ";
            cin >> Client.AccountBalance;

            SaveClientsDataToFile(ClientsFileName, mapClients);
            cout << "\nClient Updated Successfully.\n";
        }
    } else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!\n";
    }
}

// 5. البحث عن عميل
void ShowFindClientScreen(const unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen\n";
    cout << "-----------------------------------\n";

    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    auto it = mapClients.find(AccountNumber);
    if (it != mapClients.end()) {
        PrintClientCard(it->second);
    } else {
        cout << "\nClient with Account Number [" << AccountNumber << "] is not found!\n";
    }
}

// =================== دوال قسم المعاملات (Transactions) ===================

// 1. شاشة الإيداع (Deposit)
void ShowDepositScreen(unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tDeposit Screen\n";
    cout << "-----------------------------------\n";

    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    auto it = mapClients.find(AccountNumber);
    while (it == mapClients.end()) {
        cout << "\nClient with Account Number [" << AccountNumber << "] does not exist!\n";
        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        it = mapClients.find(AccountNumber);
    }

    PrintClientCard(it->second);

    double Amount = 0.0;
    cout << "\nPlease enter deposit amount? ";
    cin >> Amount;

    char Answer = 'n';
    cout << "\nAre you sure you want perform this transaction? y/n? ";
    cin >> Answer;

    if (tolower(Answer) == 'y') {
        it->second.AccountBalance += Amount;
        SaveClientsDataToFile(ClientsFileName, mapClients);
        cout << "\nAmount Deposited Successfully. New Balance is: " << it->second.AccountBalance << "\n";
    }
}

// 2. شاشة السحب (Withdraw)
void ShowWithdrawScreen(unordered_map<string, stClient>& mapClients) {
    cout << "\n-----------------------------------\n";
    cout << "\tWithdraw Screen\n";
    cout << "-----------------------------------\n";

    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    auto it = mapClients.find(AccountNumber);
    while (it == mapClients.end()) {
        cout << "\nClient with Account Number [" << AccountNumber << "] does not exist!\n";
        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        it = mapClients.find(AccountNumber);
    }

    PrintClientCard(it->second);

    double Amount = 0.0;
    cout << "\nPlease enter withdraw amount? ";
    cin >> Amount;

    while (Amount > it->second.AccountBalance) {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << it->second.AccountBalance << "\n";
        cout << "Please enter another amount? ";
        cin >> Amount;
    }

    char Answer = 'n';
    cout << "\nAre you sure you want perform this transaction? y/n? ";
    cin >> Answer;

    if (tolower(Answer) == 'y') {
        it->second.AccountBalance -= Amount;
        SaveClientsDataToFile(ClientsFileName, mapClients);
        cout << "\nAmount Withdrawn Successfully. New Balance is: " << it->second.AccountBalance << "\n";
    }
}

// 3. شاشة إجمالي الأرصدة (Total Balances)
void ShowTotalBalancesScreen(const unordered_map<string, stClient>& mapClients) {
    cout << "\n\t\t\t\tBalances List (" << mapClients.size() << ") Client(s).";
    cout << "\n_____________________________________________________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number"
         << "| " << left << setw(30) << "Client Name"
         << "| " << left << setw(15) << "Balance";
    cout << "\n_____________________________________________________________________________________________\n\n";

    double TotalBalances = 0;

    if (mapClients.empty()) {
        cout << "\t\t\tNo Clients Available In the System!\n";
    } else {
        for (const auto& pair : mapClients) {
            cout << "| " << setw(15) << left << pair.second.AccountNumber
                 << "| " << setw(30) << left << pair.second.Name
                 << "| " << setw(15) << left << pair.second.AccountBalance << "\n";
            TotalBalances += pair.second.AccountBalance;
        }
    }
    cout << "_____________________________________________________________________________________________\n";
    cout << "\t\t\t\t Total Balances = " << TotalBalances << "\n";
}

// دالة الرجوع لقائمة المعاملات
void GoBackToTransactionsMenu(unordered_map<string, stClient>& mapClients) {
    cout << "\n\nPress any key to go back to Transactions Menu...";
    system("pause>0");
    ShowTransactionsMenu(mapClients);
}

// معالجة خيارات قائمة المعاملات
void PerformTransactionsMenuOption(enTransactionsMenuOptions TransactionOption, unordered_map<string, stClient>& mapClients) {
    switch (TransactionOption) {
    case enTransactionsMenuOptions::eDeposit:
        system("cls");
        ShowDepositScreen(mapClients);
        GoBackToTransactionsMenu(mapClients);
        break;
    case enTransactionsMenuOptions::eWithdraw:
        system("cls");
        ShowWithdrawScreen(mapClients);
        GoBackToTransactionsMenu(mapClients);
        break;
    case enTransactionsMenuOptions::eShowTotalBalances:
        system("cls");
        ShowTotalBalancesScreen(mapClients);
        GoBackToTransactionsMenu(mapClients);
        break;
    case enTransactionsMenuOptions::eShowMainMenu:
        ShowMainMenu(mapClients);
        break;
    }
}

// قراءة خيار المعاملات
enTransactionsMenuOptions ReadTransactionsMenuOption() {
    short Choice = 0;
    cout << "Choose what do you want to do? [1 to 4]? ";
    cin >> Choice;
    return (enTransactionsMenuOptions)Choice;
}

// عرض قائمة المعاملات
void ShowTransactionsMenu(unordered_map<string, stClient>& mapClients) {
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tTransactions Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menu.\n";
    cout << "===========================================\n";
    
    PerformTransactionsMenuOption(ReadTransactionsMenuOption(), mapClients);
}

// =================== القائمة الرئيسية ===================

void ShowEndScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)\n";
    cout << "\n-----------------------------------\n";
}

void GoBackToMainMenu(unordered_map<string, stClient>& mapClients) {
    cout << "\n\nPress any key to go back to Main Menu...";
    system("pause>0");
    ShowMainMenu(mapClients);
}

// معالجة خيارات القائمة الرئيسية
void PerformMainMenuOption(enMainMenuOptions MainMenuOption, unordered_map<string, stClient>& mapClients) {
    switch (MainMenuOption) {
    case enMainMenuOptions::eListClients:
        system("cls");
        ShowAllClientsScreen(mapClients);
        GoBackToMainMenu(mapClients);
        break;
    case enMainMenuOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen(mapClients);
        GoBackToMainMenu(mapClients);
        break;
    case enMainMenuOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen(mapClients);
        GoBackToMainMenu(mapClients);
        break;
    case enMainMenuOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen(mapClients);
        GoBackToMainMenu(mapClients);
        break;
    case enMainMenuOptions::eFindClient:
        system("cls");
        ShowFindClientScreen(mapClients);
        GoBackToMainMenu(mapClients);
        break;
    case enMainMenuOptions::eTransactions:
        system("cls");
        ShowTransactionsMenu(mapClients);
        break;
    case enMainMenuOptions::eExit:
        system("cls");
        ShowEndScreen();
        break;
    default:
        cout << "\nInvalid Choice! Please enter a number between 1 and 7.\n";
        GoBackToMainMenu(mapClients);
        break;
    }
}

enMainMenuOptions ReadMainMenuOption() {
    short Choice = 0;
    cout << "Choose what do you want to do? [1 to 7]? ";
    cin >> Choice;
    return (enMainMenuOptions)Choice;
}

void ShowMainMenu(unordered_map<string, stClient>& mapClients) {
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Exit.\n";
    cout << "===========================================\n";
    
    PerformMainMenuOption(ReadMainMenuOption(), mapClients);
}

int main() {
    unordered_map<string, stClient> mapClients = LoadClientsDataFromFile(ClientsFileName);
    ShowMainMenu(mapClients);
    return 0;
}
