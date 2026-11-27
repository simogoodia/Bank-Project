#include <iostream>
#include <string>
using namespace std;

namespace Read {
	short ReadNFrom1To10(string msg) {
		short num;
		do {
			cout << msg;
			cin >> num;
			while (cin.fail()) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid Number, Enter a valid one: ";
				cin >> num;
			}
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		} while (num < 1 || num > 10);
		return num;
	}
	int ReadN(string msg) {
		int num;
		cout << msg;
		cin >> num;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid Number, Enter a valid one: ";
			cin >> num;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return num;
	}
	short ReadN(string msg, short from, short to) {
		short num;
		do {
			cout << msg;
			cin >> num;
			while (cin.fail()) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid Number, Enter a valid one: ";
				cin >> num;
			}
		} while (num < from || num > to);
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return num;
	}
	float ReadNf() {
		float num;
		cin >> num;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid Number, Enter a valid one: ";
			cin >> num;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return num;
	}
	char ReadCh(string msg) {
		char ch;
		cout << msg;
		cin >> ch;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid letter, Enter a valid one: ";
			cin >> ch;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return ch;
	}
	string ReadString(string msg) {
		cout << msg;
		string str;
		getline(cin, str);
		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid letter, Enter a valid one: ";
			getline(cin, str);
		}
		//cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return str;
	}
}