#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <vector>
#include "Libraries/ReadInputs.h"
#include "Libraries/MyMathLib.h"
#include "Libraries/MyLib.h"
#include <fstream>
using namespace std;
const string FileName = "Files/Clients.txt";
const string LoginFileName = "Files/Login.txt";

enum enMainMenuOptions {
    eListClients = 1, eAddNewClient, eDeleteClient, eUpdateClient, eFindClient, eTransactions, eManageUsers, eLogout
};
enum enTransOptions {
    eDeposit = 1, eWithdraw, eTotalBalance, eExitTrans
};

struct sClientData {
    string accountNum;
    int pinCode = 0;
    string name;
    string phone;
    double accountBalance = 0;
};

struct sLoginData {
    string user = "";
    string password = "";
    string permission = "";
};

void GoBackToMainMenu();
void ShowMainMenu();
short ChooseNumFromMenuScreen();
void HandleMainMenuOptions(vector<sClientData>& vClientsData, enMainMenuOptions option);
int TotalClients();
void HeaderTable();
void TableBody(vector<sClientData>& vClientsData);
void PrintAllClients(vector<sClientData>& vClientsData);
void HandleTransMenuOptions(vector<sClientData>& vClientsData, enTransOptions option);
void MainMenu(vector<sClientData>& vClientsData);

// logout
void Logout();
// logout

void ClsSystem() {
    system("cls");
}

string ConvertRecordToLine(sClientData ClientData, string seperator = "#//#") {
    string line = "";
    line += ClientData.accountNum + seperator;
    line += to_string(ClientData.pinCode) + seperator;
    line += ClientData.name + seperator;
    line += ClientData.phone + seperator;
    line += to_string(ClientData.accountBalance);
    return line;
}

sClientData ConvertLineToData(string line) {
    vector<string> splitLine = Lib::SplitString(line, "#//#");
    sClientData ClientData;
    if (splitLine.size() >= 5) {
        ClientData.accountNum = splitLine[0];
        ClientData.pinCode = stoi(splitLine[1]);
        ClientData.name = splitLine[2];
        ClientData.phone = splitLine[3];
        ClientData.accountBalance = stod(splitLine[4]);
    }
    return ClientData;
}

void ClientDataInFile(string line) {
    fstream file(FileName, ios::app);
    if (file.is_open())
        file << line << endl;
    file.close();
}

vector<sClientData> GetDataFromFile() {
    vector<sClientData> vClientsData;
    sClientData* ClientData = new sClientData;
    fstream file(FileName, ios::in);
    string* line = new string;
    if (file.is_open()) {
        while (getline(file, *line)) {
            *ClientData = ConvertLineToData(*line);
            vClientsData.push_back(*ClientData);
        }
    }
    file.close();
    delete ClientData, line;
    return vClientsData;
}

void OverloadDataInFile(vector<sClientData>& vClientsData) {
    fstream newFile(FileName, ios::out);
    if (newFile.is_open()) {
        for (sClientData& ClientsData : vClientsData) {
            newFile << ConvertRecordToLine(ClientsData) << endl;
        }
    }
    newFile.close();
}

bool IsFoundClientByAccNum(string accountNum, vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    if (vClientsData.size() <= 0)
        return false;
    for (sClientData& ClientData : vClientsData) {
        if (ClientData.accountNum == accountNum)
            return true;
    }
    return false;
}

bool IsFoundClientByAccNum(string accountNum) {
    vector<sClientData>* vClientsData = new vector<sClientData>;
    *vClientsData = GetDataFromFile();
    if (vClientsData->size() <= 0) {
        delete vClientsData;
        return false;
    }
    for (sClientData& ClientData : *vClientsData) {
        if (ClientData.accountNum == accountNum) {
            delete vClientsData;
            return true;
        }
    }
    delete vClientsData;
    return false;
}

sClientData SetClientData() {
    sClientData ClientData;
    string* accountNumber = new string;
    *accountNumber = Read::ReadString("Enter Account Number: ");
    while (IsFoundClientByAccNum(*accountNumber)) {
        cout << "Client with [" << *accountNumber << "] already exists, ";
        *accountNumber = Read::ReadString("Enter Another Acount Number: ");
    }
    ClientData.accountNum = *accountNumber;
    ClientData.pinCode = Read::ReadN("Enter PinCode: ");
    ClientData.name = Read::ReadString("Enter Name: ");
    ClientData.phone = Read::ReadString("Enter Phone: ");
    ClientData.accountBalance = Read::ReadN("Enter Account Balance: ");
    delete accountNumber;
    return ClientData;
}

sClientData GetClientByAccountNum(string accountNum, vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    for (sClientData& ClientData : vClientsData) {
        if (ClientData.accountNum == accountNum)
            return ClientData;
    }
    return {};
}

void PrintDataClient(sClientData& ClientData) {
    cout << "\n\nThe following are the client details: " << endl << endl;
    cout << string(50, '-') << endl << endl;
    cout << setw(17) << left << "Account Number" << ": " << ClientData.accountNum << endl;
    cout << setw(17) << left << "Pin Code" << ": " << ClientData.pinCode << endl;
    cout << setw(17) << left << "Name" << ": " << ClientData.name << endl;
    cout << setw(17) << left << "Phone" << ": " << ClientData.phone << endl;
    cout << setw(17) << left << "Account Balance" << ": " << ClientData.accountBalance << endl << endl;
    cout << string(50, '-') << endl;
}

void NotFound(string accountNum) {
    cout << "Client with account number (" << accountNum << ") is not found.";
}

void FindClient(string accountNum, vector<sClientData>& vClientsData) {
    if (IsFoundClientByAccNum(accountNum, vClientsData)) {
        sClientData* ClientData = new sClientData;
        *ClientData = GetClientByAccountNum(accountNum, vClientsData);
        PrintDataClient(*ClientData);
        delete ClientData;
    }
    else
        NotFound(accountNum);
}

string SearchAccountNum() {
    return Read::ReadString("Please enter account number: ");
}

void DeleteClient(string accountNum, vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    vector<sClientData>::iterator it;
    for (it = vClientsData.begin(); it != vClientsData.end(); it++) {
        if (it->accountNum == accountNum) {
            vClientsData.erase(it);
            break;
        }
    }
    OverloadDataInFile(vClientsData);
}

void DeleteClientByAccountNum(vector<sClientData>& vClientsData) {
    string* accountNum = new string;
    char* YES = new char;
    *YES = 'Y';
    *accountNum = SearchAccountNum();
    FindClient(*accountNum, vClientsData);
    if (IsFoundClientByAccNum(*accountNum, vClientsData)) {
        *YES = Read::ReadCh("Are you sure do want to delete this client? y/n: ");
        cout << endl;
        if (toupper(*YES) == 'Y') {
            DeleteClient(*accountNum, vClientsData);
            cout << "Deleted Successfully." << endl << endl;
        }
    }
    delete accountNum, YES;
}

void UpdateClientData(sClientData& ClientData) {
    ClientData.pinCode = Read::ReadN("Enter PinCode: ");
    ClientData.name = Read::ReadString("Enter Name: ");
    ClientData.phone = Read::ReadString("Enter Phone: ");
    ClientData.accountBalance = Read::ReadN("Enter Account Balance: ");
}

void UpdateClient(string accountNum, vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    vector<sClientData>::iterator it;
    for (it = vClientsData.begin(); it != vClientsData.end(); it++) {
        if (it->accountNum == accountNum) {
            UpdateClientData(*it);
            break;
        }
    }
    OverloadDataInFile(vClientsData);
}

void UpdateClientByAccountNum(vector<sClientData>& vClientsData) {
    string* accountNum = new string;
    char* YES = new char;
    *accountNum = SearchAccountNum();
    FindClient(*accountNum, vClientsData);
    if (IsFoundClientByAccNum(*accountNum, vClientsData)) {
        *YES = Read::ReadCh("Are you sure do want to update this client? y/n: ");
        cout << endl;
        if (toupper(*YES) == 'Y') {
            UpdateClient(*accountNum, vClientsData);
            cout << "\nUpdate Successfully." << endl << endl;
        }
    }
    delete accountNum, YES;
}

void Screen(string text) {
    cout << string(50, '=') << endl;
    cout << "\t\t" << text << endl;
    cout << string(50, '=') << endl;
}

void ShowTransScreen() {
    Screen("Transactions Screen");
    cout << "\t[1] Deposit." << endl;
    cout << "\t[2] Withdraw." << endl;
    cout << "\t[3] Total Balance." << endl;
    cout << "\t[4] Back to Main Menu." << endl;
    cout << string(50, '=') << endl;
}

short ChooseNumFromMenuScreenTrans() {
    return Read::ReadN("Choose what do you want to do ? [1 to 4] : ", 1, 4);
}

void DepositAmount(vector<sClientData>& vClientsData, string& accountNum, double& deposit) {
    vClientsData = GetDataFromFile();
    vector<sClientData>::iterator it;
    for (it = vClientsData.begin(); it != vClientsData.end(); it++) {
        if (it->accountNum == accountNum) {
            it->accountBalance += deposit;
            break;
        }
    }
    OverloadDataInFile(vClientsData);
}

void Deposit(vector<sClientData>& vClientsData) {
    string* accountNum = new string;
    char* YES = new char;
    double* deposit = new double;
    *YES = 'Y';
    *accountNum = SearchAccountNum();
    FindClient(*accountNum, vClientsData);
    if (IsFoundClientByAccNum(*accountNum, vClientsData)) {
        *YES = Read::ReadCh("Are you sure do want to deposit? y/n: ");
        cout << endl;
        if (toupper(*YES) == 'Y') {
            *deposit = Read::ReadN("Please enter deposit amount: ");
            DepositAmount(vClientsData, *accountNum, *deposit);
            cout << "Deposit Successfully." << endl << endl;
        }
    }
    delete accountNum, YES, deposit;
}

void WithdrawAmount(vector<sClientData>& vClientsData, string& accountNum, double& withdraw) {
    vClientsData = GetDataFromFile();
    vector<sClientData>::iterator it;
    for (it = vClientsData.begin(); it != vClientsData.end(); it++) {
        if (it->accountNum == accountNum) {
            it->accountBalance -= withdraw;
            break;
        }
    }
    OverloadDataInFile(vClientsData);
}

void Withdraw(vector<sClientData>& vClientsData) {
    string* accountNum = new string;
    char* YES = new char;
    double* withdraw = new double;
    *YES = 'Y';
    *accountNum = SearchAccountNum();
    FindClient(*accountNum, vClientsData);
    if (IsFoundClientByAccNum(*accountNum, vClientsData)) {
        *YES = Read::ReadCh("Are you sure do want to deposit? y/n: ");
        cout << endl;
        if (toupper(*YES) == 'Y') {
            *withdraw = Read::ReadN("Please enter withdraw amount: ");
            WithdrawAmount(vClientsData, *accountNum, *withdraw);
            cout << "Deposit Successfully." << endl << endl;
        }
    }
    delete accountNum, YES, withdraw;
}

double TotalBalance(vector<sClientData>& vClientsData) {
    double total = 0;
    for (sClientData& ClientData : vClientsData)
        total += ClientData.accountBalance;
    return total;
}

void TotalBalanceScreen(vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    PrintAllClients(vClientsData);
    double* total = new double;
    *total = TotalBalance(vClientsData);
    cout << "\n\t\t\t\t Total: " << *total << endl;
    delete total;
}

void GoBackToTransMenu() {
    vector<sClientData>* vClientsData = new vector<sClientData>;
    *vClientsData = GetDataFromFile();
    GoBackToMainMenu();
    while (true) {
        ClsSystem();
        ShowTransScreen();
        HandleTransMenuOptions(*vClientsData, (enTransOptions)ChooseNumFromMenuScreenTrans());
    }
    delete vClientsData;
}

void HandleTransMenuOptions(vector<sClientData>& vClientsData, enTransOptions option) {
    switch (option) {
    case enTransOptions::eDeposit:
        ClsSystem();
        Screen("Deposit Screen");
        Deposit(vClientsData);
        GoBackToTransMenu();
        break;
    case enTransOptions::eWithdraw:
        ClsSystem();
        Screen("Withdraw Screen");
        Withdraw(vClientsData);
        GoBackToTransMenu();
        break;
    case enTransOptions::eTotalBalance:
        ClsSystem();
        Screen("Total Balance Screen");
        TotalBalanceScreen(vClientsData);
        GoBackToTransMenu();
        break;
    case enTransOptions::eExitTrans:
        MainMenu(vClientsData);
        break;
    }
}

void Transactions(vector<sClientData>& vClientsData) {
    ShowTransScreen();
    HandleTransMenuOptions(vClientsData, (enTransOptions)ChooseNumFromMenuScreenTrans());
}

int TotalClients() {
    fstream file(FileName, ios::in);
    string getLine;
    int count = 0;
    if (file.is_open()) {
        while (getline(file, getLine))
            count++;
    }
    file.close();
    return count;
}

void HeaderTable() {
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(10) << "Balance";
}

void TableBody(vector<sClientData>& vClientsData) {
    vClientsData = GetDataFromFile();
    for (sClientData& ClientData : vClientsData) {
        cout << "| " << left << setw(15) << ClientData.accountNum;
        cout << "| " << left << setw(10) << ClientData.pinCode;
        cout << "| " << left << setw(40) << ClientData.name;
        cout << "| " << left << setw(12) << ClientData.phone;
        cout << "| " << left << setw(10) << ClientData.accountBalance;
        cout << endl;
    }
}

void PrintAllClients(vector<sClientData>& vClientsData) {
    if (TotalClients() <= 0)
        cout << "\n\n\t\t\t\t\tThere is no Client(s)" << endl;
    else {
        cout << "\n\n\t\t\t\t\t" << "Client list (" << TotalClients() << ") client(s)." << endl;
        cout << string(94, '-') << endl;
        HeaderTable();
        cout << endl << string(94, '-') << endl << endl;
        TableBody(vClientsData);
        cout << endl << string(94, '-') << endl;
    }
}

void AddNewClient() {
    cout << "Add New Client:" << endl << endl;
    string* line = new string;
    *line = ConvertRecordToLine(SetClientData());
    ClientDataInFile(*line);
    delete line;
}

void AddClients() {
    cout << endl << endl;
    char add = 'Y';
    do {
        ClsSystem();
        AddNewClient();
        add = Read::ReadCh("Client added successfully, do you want to add more clients? y/n: ");
    } while (toupper(add) == 'Y');

}

void ShowMainMenu() {
    Screen("Main Menu Screen");
    cout << "\t[1] Show Client List." << endl;
    cout << "\t[2] Add New Client." << endl;
    cout << "\t[3] Delete Client." << endl;
    cout << "\t[4] Update Client Info." << endl;
    cout << "\t[5] Find Client." << endl;
    cout << "\t[6] Transactions." << endl;
    cout << "\t[7] Manage Users." << endl;
    cout << "\t[8] logout." << endl;
    cout << string(50, '=') << endl;
}

short ChooseNumFromMenuScreen() {
    return Read::ReadN("Choose what do you want to do ? [1 to 8] : ", 1, 8);
}

void GoBackToMainMenu() {
    cout << "\nPress any key to go back...";
    system("pause > nul");
}

void HandleMainMenuOptions(vector<sClientData>& vClientsData, enMainMenuOptions option) {
    switch (option) {
    case enMainMenuOptions::eListClients:
        ClsSystem();
        Screen("Show All Clients Screen");
        PrintAllClients(vClientsData);
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eAddNewClient:
        ClsSystem();
        Screen("Add New Client Screen");
        AddClients();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eDeleteClient:
        ClsSystem();
        Screen("Delete Client Screen");
        DeleteClientByAccountNum(vClientsData);
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eUpdateClient:
        ClsSystem();
        Screen("Update Client Screen");
        UpdateClientByAccountNum(vClientsData);
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eFindClient:
        ClsSystem();
        Screen("Find Client Screen");
        FindClient(SearchAccountNum(), vClientsData);
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eTransactions:
        ClsSystem();
        Transactions(vClientsData);
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eManageUsers:
        ClsSystem();
        break;
    case enMainMenuOptions::eLogout:
        Logout();
    }
}

void MainMenu(vector<sClientData>& vClientsData) {
    while (true) {
        ClsSystem();
        ShowMainMenu();
        HandleMainMenuOptions(vClientsData, (enMainMenuOptions)ChooseNumFromMenuScreen());
    }
}

void GoToMainMenu() {
    vector<sClientData>* vClientsData = new vector<sClientData>;
    *vClientsData = GetDataFromFile();
    MainMenu(*vClientsData);
    delete vClientsData;
}
// login Screen
sLoginData ConvertLineToLoginData(string line) {
    vector<string> splitLine = Lib::SplitString(line, "#//#");
    sLoginData sloginData;
    if (splitLine.size() >= 3) {
        sloginData.user = splitLine[0];
        sloginData.password = splitLine[1];
        sloginData.permission = splitLine[2];
    }
    return sloginData;
}

vector<sLoginData> GetDataFromLoginFile() {
    vector<sLoginData> vLogin;
    sLoginData* sloginData = new sLoginData;
    string* line = new string;
    fstream file(LoginFileName, ios::in);
    if (file.is_open()) {
        while (getline(file, *line)) {
            *sloginData = ConvertLineToLoginData(*line);
            vLogin.push_back(*sloginData);
        }
    }
    file.close();
    delete line, sloginData;
    return vLogin;
}

pair<string, string> ReadUserAndPW() {
    return { Read::ReadString("Enter password: "), 
             Read::ReadString("Enter username: ") };
}

bool IsUserAndPwValid(string username, string password) {
    vector<sLoginData>* vLogin = new vector<sLoginData>;
    *vLogin = GetDataFromLoginFile();
    for (sLoginData& login : *vLogin) {
        if (username == login.user && password == login.password)
            return true;
    }
    delete vLogin;
    return false;
}

void LoginScreen() {
    Screen("Login Screen");
    pair<string, string>* userAndPw = new pair<string, string>;
    *userAndPw = ReadUserAndPW();
    while (!IsUserAndPwValid(userAndPw->second, userAndPw->first)) {
        cout << "Invalid Username/Password." << endl;
        *userAndPw = ReadUserAndPW();
    }
    delete userAndPw;
    GoToMainMenu();
}
// login Screen
// logout
void Logout() {
    ClsSystem();
    LoginScreen();
}
// logout
int main() {
    LoginScreen();
    system("pause>0");
    return 0;
}
