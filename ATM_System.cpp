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

enum enATMMenue {
    eQuickWithdraw = 1, eNormalWithdraw, eDeposit, eCheckBalance, eLogout
};

struct sClientData {
    string accountNum;
    int pinCode = 0;
    string name;
    string phone;
    double accountBalance = 0;
};
sClientData ClientData;
void GoBackToATMMenue();
void Login();

void ClsSystem() {
    system("cls");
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

pair<int, string> ReadAccNumAndPinCode(string msgUser, string msgPW) {
    return { Read::ReadN(msgPW),
             Read::ReadString(msgUser) };
}

bool IsClientAccNumAndPinCodeValid(string accountNumber, int pinCode) {
    vector<sClientData>* vClientData = new vector<sClientData>;
    *vClientData = GetDataFromFile();
    for (sClientData& clientData : *vClientData) {
        if ((clientData.accountNum == accountNumber) && (clientData.pinCode == pinCode)) {
            ClientData = clientData;
            return true;
        }
    }
    return false;
}

void Screen(string text) {
    cout << string(50, '=') << endl;
    cout << "\t\t" << text << endl;
    cout << string(50, '=') << endl;
}

void ShowATMSystemScreen() {
    Screen("ATM System Screen.");
    cout << "\t[1] Quick Withdraw." << endl;
    cout << "\t[2] Normal Withdraw." << endl;
    cout << "\t[3] Deposit." << endl;
    cout << "\t[4] Check Balance." << endl;
    cout << "\t[5] Logout." << endl;
    cout << string(50, '=') << endl;
}

short ReadATMOptions(string msg, short from, short to) {
    return (short)Read::ReadN(msg, from, to);
}

double GetAccountBalance() {
    return ClientData.accountBalance;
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
void OverloadDataInFile(vector<sClientData>& vClientsData) {
    fstream newFile(FileName, ios::out);
    if (newFile.is_open()) {
        for (sClientData& clientData : vClientsData) {
            newFile << ConvertRecordToLine(clientData) << endl;
        }
    }
    newFile.close();
}

void UpdateClientAccBalance(double accountBalance) {
    vector<sClientData>* vClientsData = new vector<sClientData>;
    *vClientsData = GetDataFromFile();
    vector<sClientData>::iterator it;
    for (it = vClientsData->begin(); it != vClientsData->end(); it++) {
        if (it->accountNum == ClientData.accountNum) {
            it->accountBalance = accountBalance;
            break;
        }
    }
    OverloadDataInFile(*vClientsData);
}

void ShowQuickWithdrawScreen(short withdrawFromTo[], short MAX_SIZE) {
    cout << "\t\t" << left << "[1] " << withdrawFromTo[0];
    cout << "\t\t" << left << "[2] " << withdrawFromTo[1] << endl;
    cout << "\t\t" << left << "[3] " << withdrawFromTo[2];
    cout << "\t\t" << left << "[4] " << withdrawFromTo[3] << endl;
    cout << "\t\t" << left << "[5] " << withdrawFromTo[4];
    cout << "\t\t" << left << "[6] " << withdrawFromTo[5] << endl;
    cout << "\t\t" << left << "[7] " << withdrawFromTo[6];
    cout << "\t\t" << left << "[8] " << withdrawFromTo[7] << endl;
    cout << "\t\t" << left << "[9] Exit" << endl;
    cout << string(50, '=') << endl;
}

bool AreYouSure(string msg) {
    return (toupper(Read::ReadCh(msg)) == 'Y');
}

void DoneSuccessfully() {
    cout << "\nDone Successfully. New Balance is: " << GetAccountBalance() << endl << endl;
}

void HandleQuickWithdrawOptions(short withdrawFromTo[], short MAX_SIZE, short choose) {
    cout << endl;
    if (choose >= 9) {
        GoBackToATMMenue;
        return;
    }
    if (AreYouSure("Are you sure do you want perform this transaction? y/n: ")) {
        ClientData.accountBalance -= withdrawFromTo[choose - 1];
        UpdateClientAccBalance(ClientData.accountBalance);
        DoneSuccessfully();
    }
}

void QuickWithdraw() {
    const short MAX_SIZE = 8;
    short withdrawFromTo[8] = { 20, 50, 100, 200, 400, 600, 800, 1000 };
    ShowQuickWithdrawScreen(withdrawFromTo, MAX_SIZE);
    cout << "Your Balance is: " << GetAccountBalance() << endl << endl;
    HandleQuickWithdrawOptions(withdrawFromTo, MAX_SIZE, ReadATMOptions("Choose what to withdraw from [1] to [8]?: ", 1, 9));
}

void NormalWithdraw() {
    int* withdraw = new int;
    do {
        ClsSystem();
        Screen("Withdraw Screen.");
        *withdraw = Read::ReadN("Enter an amount multiple of 5's: ");
        while (*withdraw >= ClientData.accountBalance) {
            cout << "\nThe amount exceeds your balance. make another choise." << endl;
            *withdraw = Read::ReadN("Please enter an amount multiple of 5's: ");
        }
    } while (*withdraw % 5 != 0);
    ClientData.accountBalance -= *withdraw;
    DoneSuccessfully();
    UpdateClientAccBalance(ClientData.accountBalance);
    delete withdraw;
}

void Deposit() {
    ClientData.accountBalance += Read::ReadN("Enter a positive deposit amount: ");
    DoneSuccessfully();
    UpdateClientAccBalance(ClientData.accountBalance);
}

void CheckBalance() {
    cout << "Your balance is: " << GetAccountBalance() << endl << endl;
}

void Logout() {
    ClientData = sClientData();
    Login();
}

void HandleATMMenueOptions(short option) {
    switch (option) {
        case enATMMenue::eQuickWithdraw:
            ClsSystem();
            Screen("Quick Withdraw Screen.");
            QuickWithdraw();
            GoBackToATMMenue();
            break;
        case enATMMenue::eNormalWithdraw:
            NormalWithdraw();
            GoBackToATMMenue();
            break;
        case enATMMenue::eDeposit:
            ClsSystem();
            Screen("Deposit Screen.");
            Deposit();
            GoBackToATMMenue();
            break;
        case enATMMenue::eCheckBalance:
            ClsSystem();
            Screen("Check Balance Screen.");
            CheckBalance();
            GoBackToATMMenue();
            break;
        case enATMMenue::eLogout:
            Logout();
            GoBackToATMMenue();
            break;
    }
}

void ATMSystem() {
        ClsSystem();
        ShowATMSystemScreen();
        HandleATMMenueOptions((enATMMenue)ReadATMOptions("Please choose what do you want? [1, 5]: ", 1, 5));
}

void GoBackToATMMenue() {
    cout << "Press any key to go back..." << endl;
    system("pause > nul");
    ATMSystem();
}

void Login() {
    pair<int, string> ClientAccNumAndPinCode;
    
    do {
        ClsSystem();
        Screen("Login Screen.");
        ClientAccNumAndPinCode = ReadAccNumAndPinCode("Enter Your Account Number: ", "Enter Your Pin Code: ");
    } while (!IsClientAccNumAndPinCodeValid(ClientAccNumAndPinCode.second, ClientAccNumAndPinCode.first));
    ATMSystem();
}

int main() {
    Login();
	system("pause>0");
	return 0;
}
