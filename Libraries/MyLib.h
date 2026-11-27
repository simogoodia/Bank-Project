#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum CaseLetters {
    CapitalLetters = 1, SmallLetters
};

namespace Lib {
    string UpperAllStr(string str) {
        for (int i = 0; i < str.length(); i++) {
            str[i] = toupper(str[i]);
        }
        return str;
    }
    string LowerAllStr(string str) {
        for (int i = 0; i < str.length(); i++) {
            str[i] = tolower(str[i]);
        }
        return str;
    }
    string* UpperFirstLetterInStr(string str) {
        string* st = new string;
        *st = "";
        for (int i = 0; i < str.length(); i++) {
            if (str[i] != ' ') {
                if ((*st).empty())
                    str[i] = toupper(str[i]);
                *st += str[i];
            }
            if (str[i] == ' ') {
                str[i + 1] = toupper(str[i + 1]);
                *st += " ";
                continue;
            }
        }
        return st;
    }
    string* LowerFirstLetterInStr(string str) {
        string* st = new string;
        *st = "";
        for (int i = 0; i < str.length(); i++) {
            if (str[i] != ' ') {
                if ((*st).empty())
                    str[i] = tolower(str[i]);
                *st += str[i];
            }
            if (str[i] == ' ') {
                str[i + 1] = tolower(str[i + 1]);
                *st += " ";
                continue;
            }
        }
        return st;
    }
    //void InvertLetter(char& letter) {
    //    isupper(letter) ? letter = tolower(letter) : letter = toupper(letter);
    //}
    char InvertLetter(char letter) {
        isupper(letter) ? letter = tolower(letter) : letter = toupper(letter);
        return letter;
    }
    string InvertAllLetters(string str) {
        for (char& letter : str) {
            letter = InvertLetter(letter);
        }
        return str;
    }
    short SmallLetters(string str) {
        short count = 0;
        for (char& letter : str) {
            if (islower(letter))
                count++;
        }
        return count;
    }
    short CapitalLetters(string str) {
        short count = 0;
        for (char& letter : str) {
            if (isupper(letter))
                count++;
        }
        return count;
    }
    short CountLettersBasedCase(CaseLetters Case, string str) {
        short count = 0;
        for (char& letter : str) {
            if (Case == CaseLetters::CapitalLetters && isupper(letter)) count++;
            if (Case == CaseLetters::SmallLetters && isupper(letter)) count++;
        }
        return count;
    }
    short CountLetterOneCase(string str, char letter) {
        short count = 0;
        for (char& ch : str) {
            if (ch == letter)
                count++;
        }
        return count;
    }
    short CountLetter(string str, char letter, bool matchCase = true) {
        short count = 0;
        for (char& ch : str) {
            if (matchCase) {
                if (ch == letter)
                    count++;
            }
            else {
                if (tolower(ch) == tolower(letter))
                    count++;
            }
        }
        return count;
    }
    bool IsVowel(char letter) {
        letter = tolower(letter);
        vector<char> vVowels{ 'a', 'i', 'e', 'u' };
        for (char& vowel : vVowels) {
            if (vowel == letter) return true;
        }
        return false;
    }
    short HowManyVowels(string text) {
        short count = 0;
        for (char& letter : text) {
            if (IsVowel(letter))
                count++;
        }
        return count;
    }
    vector<char> VowelsInStr(string text) {
        vector<char> vVowels;
        for (char& letter : text) {
            if (IsVowel(letter))
                vVowels.push_back(letter);
        }
        return vVowels;
    }
    void PrintWordFromText(string text) {
        string* word = new string;
        *word = "";
        string::iterator it;
        for (it = text.begin(); it != text.end(); it++) {
            if (*it != ' ')
                *word += *it;
            if (*it == ' ' || (next(it) == text.end())) {
                cout << *word << endl;
                *word = "";
                continue;
            }
        }
        delete word;
    }
    string TrimLeft(string text) {
        for (int i = 0; i < text.length(); i++) {
            if (text[i] != ' ')
                return text.substr(i, text.length());
        }
    }
    string TrimRight(string text) {
        for (int i = text.length() - 1; i >= 0; i--) {
            if (text[i] != ' ')
                return text.substr(0, i + 1);
        }
    }
    string Trim(string text) {
        return TrimLeft(TrimRight(text));
    }
    string JoinString(vector<string> vStrings, string delimiter) {
        string text = "";
        for (string& str : vStrings) {
            text += str + delimiter;
        }
        return text.substr(0, text.length() - delimiter.length());
    }
    string JoinString(string arrStrings[], short lengthArr, string delimiter) {
        string text = "";
        for (int i = 0; i < lengthArr; i++) {
            text += *(arrStrings + i);
            if (i + 1 != lengthArr)
                text += delimiter;
        }
        return text;
    }
    vector<string> SplitString(string text) {
        vector<string> v;
        string* str = new string;
        string::iterator it;
        for (it = text.begin(); it != text.end(); it++) {
            if (*it != ' ')
                *str += *it;
            if (*it == ' ' || (next(it) == text.end())) {
                v.push_back(*str);
                *str = "";
                continue;
            }
        }
        delete str;
        return v;
    }
    vector<string> SplitString(string text, string delimiter) {
        vector<string> v;
        string str = "";
        short pos;
        while ((pos = text.find(delimiter)) != string::npos) {
            str = text.substr(0, pos);
            if (!str.empty())
                v.push_back(str);
            text.erase(0, pos + delimiter.length());
        }
        if (!text.empty())
            v.push_back(text);
        return v;
    }
    string ReverseWord(string text) {
        vector<string> v = Lib::SplitString(text);
        string str = "";
        vector<string>::reverse_iterator it;
        for (it = v.rbegin(); it != v.rend(); it++) {
            str += *it;
            if (next(it) != v.rend())
                str += " ";
        }
        return str;
    }
    string ReplaceWord(string text, string currentWord, string replaceWord, bool DelimiterSpace) {
        vector<string> v = Lib::SplitString(text);
        for (string& item : v) {
            if (item == currentWord) {
                item = replaceWord;
            }
        }
        return (text = Lib::JoinString(v, " "));
    }
    string ReplaceWord(string text, string currentWord, string replaceWord) {
        short* pos = new short;
        while ((*pos = text.find(currentWord)) != string::npos) {
            text.replace(*pos, currentWord.length(), replaceWord);
            *pos = text.find(currentWord);
        }
        delete pos;
        return text;
    }
}