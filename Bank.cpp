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
enum enManageUsersOptions {
    eListUsers = 1, eAddNewUser, eDeleteUser, eUpdateUser, eFindUser, eMainMenue
};
enum enPermissions {
    ePermAll = -1, ePermClientsList = 1, ePermAddClient = 2, ePermDeleteClient = 4, ePermUpdateClient = 8, ePermFindClient = 16, ePermTransactions = 32, ePermManageUsers = 64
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
    enPermissions permission;
};
sLoginData userData;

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
sLoginData ConvertLineToLoginData(string line);
vector<sLoginData> GetDataFromLoginFile();
bool CheckAccessPermission(enPermissions UserPerm, enPermissions Perm);
void AccessDenied();
void GoToMainMenu();
void ManageUsers();
void GoBackToUserMenue();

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

// Manage Users
void ShowMenuUsers() {
    Screen("Manage Users Screen");
    cout << "\t[1] List Users." << endl;
    cout << "\t[2] Add New User." << endl;
    cout << "\t[3] Delete User." << endl;
    cout << "\t[4] Update User Info." << endl;
    cout << "\t[5] Find User." << endl;
    cout << "\t[6] Main Menue." << endl;
    cout << string(50, '=') << endl;
}

short ChooseNumFromMenuUsersScreen() {
    return Read::ReadN("Choose what do you want to do ? [1 to 6] : ", 1, 6);
}

int TotalUsers() {
    vector<sLoginData>* vLoginData = new vector<sLoginData>;
    int count = 0;
    string* line = new string;
    fstream file(LoginFileName, ios::in);
    if (file.is_open()) {
        while (getline(file, *line))
            count++;
    }
    file.close();
    delete vLoginData, line;
    return count;
}

//List Users
void HeaderUsersTable() {
    cout << "| " << left << setw(15) << "Username";
    cout << "| " << left << setw(15) << "Password";
    cout << "| " << left << setw(15) << "Permissions";
}
void UsersTableBody(vector<sLoginData>& vLoginData) {
    vLoginData = GetDataFromLoginFile();
    for (sLoginData& loginData : vLoginData) {
        cout << "| " << left << setw(15) << loginData.user;
        cout << "| " << left << setw(15) << loginData.password;
        cout << "| " << left << setw(15) << loginData.permission;
        cout << endl;
    }
}
void ListUsers(vector<sLoginData>& vLoginData) {
    if (TotalUsers() <= 0)
        cout << "\n\n\t\t\t\t\tThere is no User(s)" << endl;
    else {
        cout << "\n\n\t\t\t\t\t" << "Users list (" << TotalUsers() << ") user(s)." << endl;
        cout << string(94, '-') << endl;
        HeaderUsersTable();
        cout << endl << string(94, '-') << endl << endl;
        UsersTableBody(vLoginData);
        cout << endl << string(94, '-') << endl;
    }
}
//List Users

// Add New User
pair<string, string> ReadUserAndPW(string msgUser, string msgPW) {
    return { Read::ReadString(msgPW),
             Read::ReadString(msgUser) };
}
bool Ask(string msg) {
    return (toupper(Read::ReadCh(msg)) == 'Y');
}
short PermissionsToAccess() {
    short perms = -1;
    if (Ask("Do you want to give full access? y/n: "))
        return perms;
    perms = 0;
    if (Ask("Do you want to give access to clients list? y/n: "))
        perms += (short)enPermissions::ePermClientsList;
    if (Ask("Do you want to give access to add new client? y/n: "))
        perms += (short)enPermissions::ePermAddClient;
    if (Ask("Do you want to give access to delete client? y/n: "))
        perms += (short)enPermissions::ePermDeleteClient;
    if (Ask("Do you want to give access to update client? y/n: "))
        perms += (short)enPermissions::ePermUpdateClient;
    if (Ask("Do you want to give access to find client? y/n: "))
        perms += (short)enPermissions::ePermFindClient;
    if (Ask("Do you want to give access to transactions? y/n: "))
        perms += (short)enPermissions::ePermTransactions;
    if (Ask("Do you want to give access to manage users? y/n: "))
        perms += (short)enPermissions::ePermManageUsers;
    return perms;
}
bool IsFoundUsername(vector<sLoginData>& vLoginData, string username) {
    vLoginData = GetDataFromLoginFile();
    for (sLoginData& loginData : vLoginData) {
        if (loginData.user == username)
            return true;
    }
    return false;
}
sLoginData SetLoginDataUser(string msgUser, string msgPW) {
    sLoginData loginData;
    pair<string, string>* readUserAndPW = new pair<string, string>;
    *readUserAndPW = ReadUserAndPW(msgUser, msgPW);
    loginData.user = readUserAndPW->second;
    loginData.password = readUserAndPW->first;
    loginData.permission = (enPermissions)PermissionsToAccess();
    delete readUserAndPW;
    return loginData;
}
// Convert Login Data
string ConvertLoginDataToString(sLoginData loginData) {
    return (loginData.user + "#//#" + loginData.password + "#//#" + to_string(loginData.permission));
}
// Convert Login Data
void AddNewUser(vector<sLoginData>& vLoginData) {
    sLoginData* loginData = new sLoginData;
    pair<string, string>* readUserAndPW = new pair<string, string>;
    *readUserAndPW = ReadUserAndPW("Enter Username: ", "Enter Password: ");
    while (IsFoundUsername(vLoginData, readUserAndPW->second)) {
        cout << "Username [" << readUserAndPW->second << "] already exists." << endl;
        cout << "Please enter another one" << endl;
        *readUserAndPW = ReadUserAndPW("Enter Username: ", "Enter Password: ");
    }
    loginData->user = readUserAndPW->second;
    loginData->password = readUserAndPW->first;
    loginData->permission = (enPermissions)PermissionsToAccess();
    fstream file(LoginFileName, ios::app);
    if (file.is_open())
       file << endl << ConvertLoginDataToString(*loginData);
    file.close();
    delete loginData, readUserAndPW;
}
// Add New User
// Find LoginData by Username
sLoginData GetLoginDataByUsername(vector<sLoginData>& vLoginData, string username) {
    for (sLoginData& loginData : vLoginData) {
        if (loginData.user == username)
            return loginData;
    }
    return {};
}
void PrintLoginDataUser(sLoginData loginData) {
    cout << endl << endl;
    cout << left << setw(14) << "Username" << " : " << loginData.user << endl;
    cout << left << setw(14) << "Password" << " : " << loginData.password << endl;
    cout << left << setw(14) << "Permissions" << " : " << loginData.permission << endl;
    cout << endl << endl;
}
// Find LoginData by Username
string ReadUsername(string msg) {
    return Read::ReadString(msg);
}
// Find User
void FindUser(vector<sLoginData>& vLoginData, sLoginData& loginData, string& username) {
    username = ReadUsername("Enter username: ");
    while (!IsFoundUsername(vLoginData, username)) {
        cout << " There is no User named '" << username << "'." << endl;
        username = ReadUsername("Please enter another username: ");
    }
    loginData = GetLoginDataByUsername(vLoginData, username);
    PrintLoginDataUser(loginData);
}
void FindUser(vector<sLoginData>& vLoginData) {
    string* username = new string;
    *username = ReadUsername("Enter username: ");
    while (!IsFoundUsername(vLoginData, *username)) {
        cout << " There is no User named '" << *username << "'." << endl;
        *username = ReadUsername("Please enter another username: ");
    }
    PrintLoginDataUser(GetLoginDataByUsername(vLoginData, *username));
    delete username;
}
// Find User
// Delete User

void SaveLoginFileFromBegining(vector<sLoginData>& vLoginData) {
    fstream file(LoginFileName, ios::out);
    if (file.is_open()) {
        for (sLoginData& data : vLoginData)
            file << ConvertLoginDataToString(data) << endl;
    }
    file.close();
}
void DeleteUserByUsername(vector<sLoginData>& vLoginData, sLoginData& loginData) {
    vector<sLoginData>::iterator it;
    for (it = vLoginData.begin(); it != vLoginData.end(); it++) {
        if (it->user == loginData.user) {
            vLoginData.erase(it);
            break;
        }
    }
    SaveLoginFileFromBegining(vLoginData);
}
void DeleteUser(vector<sLoginData>& vLoginData) {
    string* username = new string;
    sLoginData* loginData = new sLoginData;
    vLoginData = GetDataFromLoginFile();
    if (vLoginData.size() <= 0)
        cout << "\t\t\t\t\tThere is no User(s)." << endl;
    else {
        FindUser(vLoginData, *loginData, *username);
        if (*username != "Admin") {
            if (Ask("Are you sure do you want to delete this user? y/n: ")) {
                DeleteUserByUsername(vLoginData, *loginData);
                cout << "\nDeleted Successfully." << endl;
            }
        }
            else cout << "You can't delete 'Admin'." << endl;
    }
    delete username, loginData;
}
// Delete User
// Update User
void UpdateUserByUsername(vector<sLoginData>& vLoginData, sLoginData loginData) {
    vector<sLoginData>::iterator it;
    for (it = vLoginData.begin(); it != vLoginData.end(); it++) {
        if (it->user == loginData.user) {
            if (it->user == "Admin") {
                cout<<"You can change only Admin Password." << endl;
                it->password = Read::ReadString("Enter New Password: ");
            }
            else
                *it = SetLoginDataUser("Enter New Username: ", "Enter New Password: ");
            break;
        }
    }
    SaveLoginFileFromBegining(vLoginData);
}
void UpdateUser(vector<sLoginData>& vLoginData) {
    string* username = new string;
    *username = "";
    sLoginData* loginData = new sLoginData;
    vLoginData = GetDataFromLoginFile();
    if (vLoginData.size() <= 0)
        cout << "\t\t\t\t\tThere is no User(s)." << endl;
    else {
        FindUser(vLoginData, *loginData, *username);
        if (Ask("Are you sure do you want to update this user? y/n: ")) {
            UpdateUserByUsername(vLoginData, *loginData);
            cout << "\nUpdated Successfully." << endl;
        }
    }
    delete username, loginData;
}
// Update User
void HandleUsersMenuOptions(vector<sLoginData>& vLoginData, enManageUsersOptions option) {
    switch (option) {
        case enManageUsersOptions::eListUsers:
            ClsSystem();
            Screen("Users List.");
            ListUsers(vLoginData);
            GoBackToUserMenue();
            break;
        case enManageUsersOptions::eAddNewUser:
            ClsSystem();
            Screen("Add New User Screen.");
            AddNewUser(vLoginData);
            GoBackToUserMenue();
            break;
        case enManageUsersOptions::eDeleteUser:
            ClsSystem();
            Screen("Delete User Screen.");
            DeleteUser(vLoginData);
            GoBackToUserMenue();
            break;
        case enManageUsersOptions::eUpdateUser:
            ClsSystem();
            Screen("Update User Screen.");
            UpdateUser(vLoginData);
            GoBackToUserMenue();
            break;
        case enManageUsersOptions::eFindUser:
            ClsSystem();
            Screen("Find User Screen.");
            FindUser(vLoginData);
            GoBackToUserMenue();
            break;
        case enManageUsersOptions::eMainMenue:
            ClsSystem();
            GoToMainMenu();
            break;
    }
}
void ManageUsers() {
    vector<sLoginData>* vLoginData = new vector<sLoginData>;
    *vLoginData = GetDataFromLoginFile();
    ClsSystem();
    ShowMenuUsers();
    HandleUsersMenuOptions(*vLoginData, (enManageUsersOptions)ChooseNumFromMenuUsersScreen());
    delete vLoginData;
}

void GoBackToUserMenue() {
    while (true) {
        GoBackToMainMenu();
        ManageUsers();
    }
}
// Manage Users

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
        if (CheckAccessPermission(userData.permission, enPermissions::ePermClientsList)) {
            Screen("Show All Clients Screen");
            PrintAllClients(vClientsData);
        }
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eAddNewClient:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermAddClient)) {
            Screen("Add New Client Screen");
            AddClients();
        }
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eDeleteClient:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermDeleteClient)) {
            Screen("Delete Client Screen");
            DeleteClientByAccountNum(vClientsData);
        }
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eUpdateClient:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermUpdateClient)) {
            Screen("Update Client Screen");
            UpdateClientByAccountNum(vClientsData);
        }
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eFindClient:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermFindClient)) {
            Screen("Find Client Screen");
            FindClient(SearchAccountNum(), vClientsData);
        }
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eTransactions:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermTransactions))
            Transactions(vClientsData);
        else AccessDenied();
        GoBackToMainMenu();
        break;
    case enMainMenuOptions::eManageUsers:
        ClsSystem();
        if (CheckAccessPermission(userData.permission, enPermissions::ePermManageUsers))
            ManageUsers();
        else AccessDenied();
        GoBackToMainMenu();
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
        sloginData.permission = static_cast<enPermissions>(stoi(splitLine[2]));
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

bool IsUserAndPwValid(string username, string password) {
    vector<sLoginData>* vLogin = new vector<sLoginData>;
    *vLogin = GetDataFromLoginFile();
    for (sLoginData& login : *vLogin) {
        if (username == login.user && password == login.password) {
            userData = login;
            return true;
        }
    }
    delete vLogin;
    return false;
}

bool CheckAccessPermission(enPermissions UserPerm, enPermissions Perm) {
    return (UserPerm == enPermissions::ePermAll) || ((Perm & UserPerm) == Perm);
}

void AccessDenied() {
    cout << string(72, '=') << endl;
    cout << "\t\t" << "Access Denied. Please Contact Your Admin." << endl;
    cout << string(72, '=') << endl;
}

void LoginScreen() {
    Screen("Login Screen");
    pair<string, string>* userAndPw = new pair<string, string>;
    *userAndPw = ReadUserAndPW("Enter Username: ", "Enter Password: ");
    while (!IsUserAndPwValid(userAndPw->second, userAndPw->first)) {
        cout << "Invalid Username/Password." << endl;
        *userAndPw = ReadUserAndPW("Enter Username: ", "Enter Password: ");
    }
    delete userAndPw;
    GoToMainMenu();
}
// login Screen
// logout
void Logout() {
    ClsSystem();
    LoginScreen();
    userData = sLoginData();
}
// logout
int main() {
    LoginScreen();
    system("pause>0");
    return 0;
}
