#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

// هيكل بيانات العميل
struct stClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0.0;
    bool MarkForDelete = false;
};

// إعلان مسبق لشاشة القائمة الرئيسية
void ShowMainMenu();

// دالة لتقسيم السطر النصي القادم من الملف
vector<string> SplitString(string S1, string Delim) {
    vector<string> vString;
    size_t pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos) {
        sWord = S1.substr(0, pos);
        if (sWord != "") {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }
    if (S1 != "") {
        vString.push_back(S1);
    }
    return vString;
}

// تحويل السطر إلى بيانات عميل
stClient ConvertLineToRecord(string Line, string Seperator = "#//#") {
    stClient Client;
    vector<string> vClientData = SplitString(Line, Seperator);

    if (vClientData.size() >= 5) {
        Client.AccountNumber = vClientData[0];
        Client.PinCode = vClientData[1];
        Client.Name = vClientData[2];
        Client.Phone = vClientData[3];
        Client.AccountBalance = stod(vClientData[4]);
    }
    return Client;
}

// تحويل بيانات العميل إلى سطر نصي لحفظه بالملف
string ConvertRecordToLine(stClient Client, string Seperator = "#//#") {
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

// قراءة جميع العملاء من الملف
vector<stClient> LoadClientsDataFromFile(string FileName) {
    vector<stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open()) {
        string Line;
        while (getline(MyFile, Line)) {
            if (Line != "") {
                vClients.push_back(ConvertLineToRecord(Line));
            }
        }
        MyFile.close();
    }
    return vClients;
}

// حفظ جميع العملاء في الملف
void SaveClientsDataToFile(string FileName, vector<stClient> vClients) {
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    if (MyFile.is_open()) {
        for (stClient C : vClients) {
            if (!C.MarkForDelete) {
                MyFile << ConvertRecordToLine(C) << endl;
            }
        }
        MyFile.close();
    }
}

// التحقق من وجود رقم الحساب مسبقاً
bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {
    vector<stClient> vClients = LoadClientsDataFromFile(FileName);
    for (stClient C : vClients) {
        if (C.AccountNumber == AccountNumber) {
            return true;
        }
    }
    return false;
}

// طباعة سطر عميل واحد في الجدول
void PrintClientRecordLine(stClient Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(30) << left << Client.Name;
    cout << "| " << setw(15) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

// طباعة بطاقة تفاصيل عميل
void PrintClientCard(stClient Client) {
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccount Number  : " << Client.AccountNumber;
    cout << "\nPin Code        : " << Client.PinCode;
    cout << "\nName            : " << Client.Name;
    cout << "\nPhone           : " << Client.Phone;
    cout << "\nAccount Balance : " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";
}

// البحث عن عميل وإرجاع بياناته
bool FindClientByAccountNumber(string AccountNumber, vector<stClient> vClients, stClient& Client) {
    for (stClient C : vClients) {
        if (C.AccountNumber == AccountNumber) {
            Client = C;
            return true;
        }
    }
    return false;
}

// قراءة بيانات عميل جديد
stClient ReadNewClient() {
    stClient Client;
    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName)) {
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

    return Client;
}

// قراءة البيانات الجديدة للتحديث
stClient ChangeClientRecord(string AccountNumber) {
    stClient Client;
    Client.AccountNumber = AccountNumber;

    cout << "\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}

// 1. شاشة إظهار قائمة العملاء
void ShowAllClientsScreen() {
    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_____________________________________________________________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(30) << "Client Name";
    cout << "| " << left << setw(15) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_____________________________________________________________________________________________\n" << endl;

    if (vClients.size() == 0) {
        cout << "\t\t\tNo Clients Available In the System!";
    }
    else {
        for (stClient Client : vClients) {
            PrintClientRecordLine(Client);
            cout << endl;
        }
    }
    cout << "\n_____________________________________________________________________________________________\n" << endl;
}

// 2. شاشة إضافة عميل جديد
void ShowAddNewClientsScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------\n";

    char AddMore = 'Y';
    do {
        cout << "Adding New Client:\n\n";
        stClient Client = ReadNewClient();

        fstream MyFile;
        MyFile.open(ClientsFileName, ios::out | ios::app);
        if (MyFile.is_open()) {
            MyFile << ConvertRecordToLine(Client) << endl;
            MyFile.close();
        }

        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

// 3. شاشة حذف عميل
void ShowDeleteClientScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n-----------------------------------\n";

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;

        if (tolower(Answer) == 'y') {
            for (stClient& C : vClients) {
                if (C.AccountNumber == AccountNumber) {
                    C.MarkForDelete = true;
                    break;
                }
            }
            SaveClientsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Deleted Successfully.";
        }
    }
    else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
}

// 4. شاشة تحديث بيانات عميل
void ShowUpdateClientScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;

        if (tolower(Answer) == 'y') {
            for (stClient& C : vClients) {
                if (C.AccountNumber == AccountNumber) {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveClientsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Updated Successfully.";
        }
    }
    else {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
}

// 5. شاشة البحث عن عميل
void ShowFindClientScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    stClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);
    }
    else {
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
    }
}

// 6. شاشة الخروج
void ShowEndScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}

// دالة الرجوع للقائمة الرئيسية عند الضغط على أي زر
void GoBackToMainMenu() {
    cout << "\n\nPress any key to go back to Main Menu...";
    system("pause>0");
    ShowMainMenu();
}

// تنفيذ الخيار المختار من 1 إلى 6
void PerformMainMenuOption(short Option) {
    switch (Option) {
    case 1:
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenu();
        break;
    case 2:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenu();
        break;
    case 3:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenu();
        break;
    case 4:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        break;
    case 5:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenu();
        break;
    case 6:
        system("cls");
        ShowEndScreen();
        break;
    default:
        cout << "\nInvalid Choice! Please enter a number between 1 and 6.";
        GoBackToMainMenu();
        break;
    }
}

// القائمة الرئيسية
void ShowMainMenu() {
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Exit.\n";
    cout << "===========================================\n";

    short Choice = 0;
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> Choice;
    PerformMainMenuOption(Choice);
}

int main() {
    ShowMainMenu();
    return 0;
}
