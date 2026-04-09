#ifndef _HAS_STD_BYTE
#define _HAS_STD_BYTE 0
#endif

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <limits>
#include <iomanip>
#include <cstring>
using namespace std;

// Undefine Windows macros that cause conflicts
#ifdef _WIN32
#undef max
#undef min
#undef byte
#endif


int safeStoi(const string& str) {
    if (str.empty()) {
        return 0;
    }


    bool hasDigits = false;
    size_t start = 0;

    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }

    for (size_t i = start; i < str.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) {
            return 0;
        }
        hasDigits = true;
    }

    if (!hasDigits) {
        return 0;
    }


    try {
        return stoi(str);
    }
    catch (...) {
        return 0;
    }
}

double safeStod(const string& str) {
    if (str.empty()) {
        return 0.0;
    }


    bool hasDigits = false;
    bool hasDecimal = false;
    size_t start = 0;


    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }

    for (size_t i = start; i < str.length(); i++) {
        if (str[i] == '.') {
            if (hasDecimal) {
                return 0.0;
            }
            hasDecimal = true;
        }
        else if (!isdigit(static_cast<unsigned char>(str[i]))) {
            return 0.0;
        }
        else {
            hasDigits = true;
        }
    }

    if (!hasDigits) {
        return 0.0;
    }


    try {
        return stod(str);
    }
    catch (...) {
        return 0.0;
    }
}

long long safeStoll(const string& str) {
    if (str.empty()) {
        return 0;
    }

    bool hasDigits = false;
    size_t start = 0;

    if (str[0] == '-' || str[0] == '+') {
        start = 1;
    }

    for (size_t i = start; i < str.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) {
            return 0;
        }
        hasDigits = true;
    }

    if (!hasDigits) {
        return 0;
    }

    try {
        return stoll(str);
    }
    catch (...) {
        return 0;
    }
}

struct Date {
    int day, month, year;
};

struct Address {
    string house_no, street, area, city, state, country;
    int postalcode;
};

struct Customer {
    int cst_ID, linked_acc[5], acc_count;
    string age, ph_no, cnic_no;
    string name, gender, e_mail, KYC_status;
    Address address;
    Date reg_date;
};

struct Account {
    string acc_no, acc_type, status;
    int cst_ID, tenure;
    double balance, int_rate;
    Date open_date;
};


const int MAX_CUSTOMERS = 1000;
const int MAX_ACCOUNTS = 5000;
const int MAX_USERS = 1000;
const int MAX_TRANSACTIONS = 1000;

Customer cst[MAX_CUSTOMERS];
int cst_count = 0;
int lastCustomerID = 0;

Account acc[MAX_ACCOUNTS];
int acc_count = 0;
int last_accNo = 10000;

struct UserSetting {
    int userID;
    string username;
    string password;
    string email;
    string phone;
    string securityQuestion;
    string securityAnswer;
    string userType;
};

UserSetting users[MAX_USERS];
int user_count = 0;
string settingsFile = "user_data.txt";

const string ADMIN_PASSWORD = "admin123";
const int MAX_LOGIN_ATTEMPTS = 3;


void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


string toLowerCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return tolower(c); });
    return result;
}

string trimSpaces(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";

    size_t end = str.find_last_not_of(" \t\n\r\f\v");

    string result;
    bool lastWasSpace = false;
    for (size_t i = start; i <= end; i++) {
        if (isspace(static_cast<unsigned char>(str[i]))) {
            if (!lastWasSpace) {
                result += ' ';
                lastWasSpace = true;
            }
        }
        else {
            result += str[i];
            lastWasSpace = false;
        }
    }
    return result;
}

bool isAlpha(const string& str) {
    if (str.empty()) return false;
    for (unsigned char c : str) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

bool isValidCNIC(const string& cnic) {
    if (cnic.length() != 15) return false;
    if (cnic[5] != '-' || cnic[13] != '-') return false;

    for (int i = 0; i < 15; i++) {
        if (i != 5 && i != 13) {
            if (!isdigit(static_cast<unsigned char>(cnic[i]))) return false;
        }
    }
    return true;
}

bool isValidPhoneNumber(const string& phone) {
    if (phone.length() != 11) return false;
    for (char c : phone) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool isValidPostalCode(int postalcode) {
    return postalcode > 0 && postalcode <= 999999;
}

bool isValidDate(int day, int month, int year) {
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;

    if (day < 1) return false;

    if (month == 2) {
        bool leapYear = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        if (leapYear) return day <= 29;
        else return day <= 28;
    }

    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return day <= 30;
    }

    return day <= 31;
}

bool isNumberOnly(const string& str) {
    if (str.empty()) return false;
    for (unsigned char ch : str) {
        if (!isdigit(ch)) {
            return false;
        }
    }
    return true;
}

bool isValidName(const string& name) {
    string trimmed = trimSpaces(name);
    if (trimmed.empty()) return false;
    if (trimmed.length() < 2) return false;

    for (unsigned char c : trimmed) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

bool isValidEmail(const string& email) {
    string trimmed = trimSpaces(email);
    if (trimmed.empty()) return false;

    size_t atPos = trimmed.find('@');
    if (atPos == string::npos || atPos == 0 || atPos == trimmed.length() - 1) return false;

    size_t dotPos = trimmed.find('.', atPos);
    if (dotPos == string::npos || dotPos <= atPos + 1 || dotPos == trimmed.length() - 1) return false;

    // Check for invalid characters
    for (char c : trimmed) {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '@' && c != '.' && c != '_' && c != '-') {
            return false;
        }
    }

    return true;
}

bool isValidPassword(const string& password) {
    return password.length() >= 6;
}

bool isAllDigits(const string& str) {
    string trimmed = trimSpaces(str);
    if (trimmed.empty()) return false;
    for (unsigned char c : trimmed) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool isValidGender(const string& gender) {
    string lowerGender = toLowerCase(trimSpaces(gender));
    return (lowerGender == "male" || lowerGender == "female" || lowerGender == "other");
}

bool isValidKYCStatus(const string& kyc) {
    string lowerKYC = toLowerCase(trimSpaces(kyc));
    return (lowerKYC == "pending" || lowerKYC == "verified" || lowerKYC == "rejected" ||
        lowerKYC == "under review" || lowerKYC == "completed" || lowerKYC == "expired");
}


int getValidInt() {
    int value;
    while (true) {
        if (cin >> value) {
            clearInputBuffer();
            return value;
        }
        else {
            cout << "Invalid input! Enter a valid integer: ";
            cin.clear();
            clearInputBuffer();
        }
    }
}

double getValidDouble() {
    double value;
    while (true) {
        if (cin >> value) {
            clearInputBuffer();
            return value;
        }
        else {
            cout << "Invalid input! Enter a valid number: ";
            cin.clear();
            clearInputBuffer();
        }
    }
}

string getValidString() {
    string value;
    getline(cin, value);
    return value;
}

#ifdef _WIN32
#include <windows.h>
string getHiddenPassword() {
    string password = "";
    char ch;

    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hStdin, &mode);
    SetConsoleMode(hStdin, mode & (~ENABLE_ECHO_INPUT));

    while (true) {
        ch = cin.get();
        if (ch == '\n' || ch == '\r') {
            cout << endl;
            break;
        }
        else if (ch == '\b' || ch == 127) {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else if (ch == 27) {
            cout << "\n(Cancelled)";
            SetConsoleMode(hStdin, mode);
            return "";
        }
        else {
            cout << '*';
            password += ch;
        }
    }

    SetConsoleMode(hStdin, mode);
    return password;
}
#else
#include <termios.h>
#include <unistd.h>
string getHiddenPassword() {
    string password = "";
    char ch;

    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (true) {
        ch = cin.get();
        if (ch == '\n' || ch == '\r') {
            cout << endl;
            break;
        }
        else if (ch == '\b' || ch == 127) {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else if (ch == 27) {
            cout << "\n(Cancelled)";
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            return "";
        }
        else {
                     cout << '*';
            password += ch;
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return password;
}
#endif

// CUSTOMER MANAGEMENT FUNCTIONS

void saveToFile() {
    ofstream outFile("customers.txt");
    if (!outFile) {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    for (int i = 0; i < cst_count; ++i) {
        outFile << cst[i].cst_ID << "|"
            << cst[i].name << "|"
            << cst[i].age << "|"
            << cst[i].gender << "|"
            << cst[i].ph_no << "|"
            << cst[i].cnic_no << "|"
            << cst[i].e_mail << "|"
            << cst[i].KYC_status << "|"
            << cst[i].acc_count << "|"
            << cst[i].address.house_no << "|"
            << cst[i].address.street << "|"
            << cst[i].address.area << "|"
            << cst[i].address.city << "|"
            << cst[i].address.state << "|"
            << cst[i].address.country << "|"
            << cst[i].address.postalcode << "|"
            << cst[i].reg_date.day << "|"
            << cst[i].reg_date.month << "|"
            << cst[i].reg_date.year << endl;
    }

    outFile.close();
}

void loadFromFile() {
    ifstream inFile("customers.txt");
    if (!inFile) {
        return;
    }

    cst_count = 0;
    lastCustomerID = 0;

    string line;
    while (getline(inFile, line) && cst_count < MAX_CUSTOMERS) {
        if (line.empty()) continue;

        Customer new_cst;
        stringstream ss(line);
        string temp;

        try {
            getline(ss, temp, '|'); new_cst.cst_ID = safeStoi(temp);
            getline(ss, new_cst.name, '|');
            getline(ss, new_cst.age, '|');
            getline(ss, new_cst.gender, '|');
            getline(ss, new_cst.ph_no, '|');
            getline(ss, new_cst.cnic_no, '|');
            getline(ss, new_cst.e_mail, '|');
            getline(ss, new_cst.KYC_status, '|');
            getline(ss, temp, '|'); new_cst.acc_count = safeStoi(temp);
            getline(ss, new_cst.address.house_no, '|');
            getline(ss, new_cst.address.street, '|');
            getline(ss, new_cst.address.area, '|');
            getline(ss, new_cst.address.city, '|');
            getline(ss, new_cst.address.state, '|');
            getline(ss, new_cst.address.country, '|');
            getline(ss, temp, '|'); new_cst.address.postalcode = safeStoi(temp);
            getline(ss, temp, '|'); new_cst.reg_date.day = safeStoi(temp);
            getline(ss, temp, '|'); new_cst.reg_date.month = safeStoi(temp);
            getline(ss, temp, '|'); new_cst.reg_date.year = safeStoi(temp);

            cst[cst_count++] = new_cst;
            if (new_cst.cst_ID > lastCustomerID) {
                lastCustomerID = new_cst.cst_ID;
            }
        }
        catch (...) {
            continue;
        }
    }

    inFile.close();
}

void saveAccountsToFile() {
    ofstream outFile("bank_accounts.txt");
    if (!outFile) {
        cout << "Error opening accounts file for writing!" << endl;
        return;
    }

    for (int i = 0; i < acc_count; ++i) {
        outFile << acc[i].acc_no << "|"
            << acc[i].cst_ID << "|"
            << acc[i].acc_type << "|"
            << acc[i].balance << "|"
            << acc[i].status << "|"
            << acc[i].int_rate << "|"
            << acc[i].tenure << "|"
            << acc[i].open_date.day << "|"
            << acc[i].open_date.month << "|"
            << acc[i].open_date.year << endl;
    }
    outFile.close();
}

void loadAccountsFromFile() {
    ifstream inFile("bank_accounts.txt");
    if (!inFile) {
        return;
    }

    acc_count = 0;
    last_accNo = 10000;

    string line;
    while (getline(inFile, line) && acc_count < MAX_ACCOUNTS) {
        if (line.empty()) continue;

        Account new_acc;
        stringstream ss(line);
        string temp;

        try {
            getline(ss, new_acc.acc_no, '|');
            getline(ss, temp, '|'); new_acc.cst_ID = safeStoi(temp);
            getline(ss, new_acc.acc_type, '|');
            getline(ss, temp, '|'); new_acc.balance = safeStod(temp);
            getline(ss, new_acc.status, '|');
            getline(ss, temp, '|'); new_acc.int_rate = safeStod(temp);
            getline(ss, temp, '|'); new_acc.tenure = safeStoi(temp);
            getline(ss, temp, '|'); new_acc.open_date.day = safeStoi(temp);
            getline(ss, temp, '|'); new_acc.open_date.month = safeStoi(temp);
            getline(ss, temp, '|'); new_acc.open_date.year = safeStoi(temp);

            acc[acc_count++] = new_acc;
            int accNo = safeStoi(new_acc.acc_no);
            if (accNo > last_accNo) {
                last_accNo = accNo;
            }
        }
        catch (...) {
            continue;
        }
    }
    inFile.close();
}

void saveUsersToFile() {
    ofstream file(settingsFile);
    if (!file) {
        cout << "ERROR: Cannot save user data!" << endl;
        return;
    }
    for (int i = 0; i < user_count && i < MAX_USERS; i++) {
        file << users[i].userID << "|"
            << users[i].username << "|"
            << users[i].password << "|"
            << users[i].email << "|"
            << users[i].phone << "|"
            << users[i].securityQuestion << "|"
            << users[i].securityAnswer << "|"
            << users[i].userType << endl;
    }
    file.close();
}

void loadUsersFromFile() {
    ifstream file(settingsFile);
    if (!file) {
        users[0].userID = 1;
        users[0].username = "admin";
        users[0].password = ADMIN_PASSWORD;
        users[0].email = "admin@gmail.com";
        users[0].phone = "12345678901";
        users[0].securityQuestion = "What is your mother's maiden name?";
        users[0].securityAnswer = "admin";
        users[0].userType = "admin";
        user_count = 1;
        saveUsersToFile();
        return;
    }

    string line;
    user_count = 0;
    while (getline(file, line) && user_count < MAX_USERS) {
        if (line.empty()) continue;
        stringstream ss(line);
        string temp;

        getline(ss, temp, '|'); users[user_count].userID = safeStoi(temp);
        getline(ss, users[user_count].username, '|');
        getline(ss, users[user_count].password, '|');
        getline(ss, users[user_count].email, '|');
        getline(ss, users[user_count].phone, '|');
        getline(ss, users[user_count].securityQuestion, '|');
        getline(ss, users[user_count].securityAnswer, '|');
        getline(ss, users[user_count].userType, '|');
        user_count++;
    }
    file.close();
}

bool authenticateAdmin() {
    cout << "\n--- ADMIN AUTHENTICATION REQUIRED ---\n";

    int attempts = 0;
    while (attempts < MAX_LOGIN_ATTEMPTS) {
        cout << "Enter Admin Password (Press ESC to cancel): ";
        string password = getHiddenPassword();

        if (password.empty()) {
            cout << "Authentication cancelled.\n";
            return false;
        }

        if (password == ADMIN_PASSWORD) {
            cout << "\nAuthentication successful! Access granted.\n";
            return true;
        }

        attempts++;
        if (attempts < MAX_LOGIN_ATTEMPTS) {
            cout << "\nIncorrect password! Attempt " << attempts << " of " << MAX_LOGIN_ATTEMPTS << "\n";
        }
    }

    cout << "\nToo many failed attempts! Returning to main menu.\n";
    return false;
}

void add_newcst() {
    if (cst_count >= MAX_CUSTOMERS) {
        cout << "Error! Maximum Capacity Is Reached. Thank you!" << endl;
        return;
    }

    Customer& new_cst = cst[cst_count];
    new_cst.cst_ID = ++lastCustomerID;

    clearInputBuffer();

    cout << "\nEnter Name: ";
    string nameInput;
    getline(cin, nameInput);
    while (!isValidName(nameInput)) {
        cout << "Invalid name! Please enter a valid name: ";
        getline(cin, nameInput);
    }
    new_cst.name = toLowerCase(trimSpaces(nameInput));

    cout << "Enter Age: ";
    while (true) {
        string ageInput;
        getline(cin, ageInput);
        if (isNumberOnly(ageInput)) {
            int Age = safeStoi(ageInput);
            if (Age > 0 && Age <= 120) {
                new_cst.age = ageInput;
                break;
            }
            else {
                cout << "Enter valid Age (1-120): ";
            }
        }
        else {
            cout << "Age must be a number. Enter Again: ";
        }
    }

    cout << "Enter Valid Phone No(11 digits): ";
    while (true) {
        getline(cin, new_cst.ph_no);
        if (isValidPhoneNumber(new_cst.ph_no)) {
            break;
        }
        cout << "Invalid phone number! Must be 11 digits: ";
    }

    cout << "Enter Valid CNIC No (xxxxx-xxxxxxx-x): ";
    while (true) {
        getline(cin, new_cst.cnic_no);
        if (isValidCNIC(new_cst.cnic_no)) {
            break;
        }
        cout << "Invalid CNIC! Must be in the form xxxxx-xxxxxxx-x: ";
    }

    cout << "Enter Gender (Male/Female/Other): ";
    while (true) {
        getline(cin, new_cst.gender);
        if (isValidGender(new_cst.gender)) {
            new_cst.gender = toLowerCase(trimSpaces(new_cst.gender));
            break;
        }
        cout << "Invalid gender! Enter only Male, Female or Other: ";
    }

    cout << "Enter E-Mail: ";
    while (true) {
        getline(cin, new_cst.e_mail);
        if (isValidEmail(new_cst.e_mail)) {
            new_cst.e_mail = toLowerCase(trimSpaces(new_cst.e_mail));
            break;
        }
        cout << "Invalid Email, Enter Again: ";
    }

    cout << "Enter KYC Status (Pending/Verified/Rejected/Under Review/Completed/Expired): ";
    while (true) {
        getline(cin, new_cst.KYC_status);
        if (isValidKYCStatus(new_cst.KYC_status)) {
            new_cst.KYC_status = toLowerCase(trimSpaces(new_cst.KYC_status));
            break;
        }
        cout << "Invalid KYC status! Enter valid status: ";
    }

    cout << "\n---Enter Address Details---" << endl;
    cout << "Enter House No: ";
    getline(cin, new_cst.address.house_no);
    new_cst.address.house_no = trimSpaces(new_cst.address.house_no);

    cout << "Enter Street: ";
    getline(cin, new_cst.address.street);
    new_cst.address.street = trimSpaces(new_cst.address.street);

    cout << "Enter Area: ";
    getline(cin, new_cst.address.area);
    new_cst.address.area = trimSpaces(new_cst.address.area);

    cout << "Enter City: ";
    getline(cin, new_cst.address.city);
    new_cst.address.city = trimSpaces(new_cst.address.city);

    cout << "Enter State: ";
    getline(cin, new_cst.address.state);
    new_cst.address.state = trimSpaces(new_cst.address.state);

    cout << "Enter Country: ";
    getline(cin, new_cst.address.country);
    new_cst.address.country = trimSpaces(new_cst.address.country);

    cout << "Enter Postal or Zip Code: ";
    while (true) {
        string postalInput;
        getline(cin, postalInput);
        if (isNumberOnly(postalInput)) {
            int postalCode = safeStoi(postalInput);
            if (isValidPostalCode(postalCode)) {
                new_cst.address.postalcode = postalCode;
                break;
            }
        }
        cout << "Invalid postal code! Please enter a valid postal code (1-999999): ";
    }

    cout << "\n---Registration Details---" << endl;
    while (true) {
        cout << "Enter Day (1-31): ";
        int day = getValidInt();

        cout << "Enter Month (1-12): ";
        int month = getValidInt();

        cout << "Enter Year (1900-2100): ";
        int year = getValidInt();

        if (isValidDate(day, month, year)) {
            new_cst.reg_date.day = day;
            new_cst.reg_date.month = month;
            new_cst.reg_date.year = year;
            break;
        }
        else {
            cout << "Invalid date! Please enter a valid date.\n";
        }
    }

    new_cst.acc_count = 0;
    for (int i = 0; i < 5; i++) {
        new_cst.linked_acc[i] = -1;
    }

    cst_count++;
    saveToFile();

    cout << "\nCustomer Added Successfully!" << endl;
    cout << "Customer ID: " << new_cst.cst_ID << endl;
}

void view_cstDetail() {
    if (cst_count == 0) {
        cout << "No Customers To Display!" << endl;
        return;
    }
    cout << "Enter Customer ID To View Details: ";
    int id = getValidInt();

    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == id) {
            cout << "\n===== Customer Details =====" << endl;
            cout << "Customer ID: " << cst[i].cst_ID << endl;
            cout << "Name: " << cst[i].name << endl;
            cout << "Age: " << cst[i].age << endl;
            cout << "Gender: " << cst[i].gender << endl;
            cout << "Phone: " << cst[i].ph_no << endl;
            cout << "CNIC: " << cst[i].cnic_no << endl;
            cout << "Email: " << cst[i].e_mail << endl;
            cout << "KYC Status: " << cst[i].KYC_status << endl;
            cout << "Linked Accounts: " << cst[i].acc_count << endl;
            cout << "\nAddress:" << endl;
            cout << "House No: " << cst[i].address.house_no << endl;
            cout << "Street: " << cst[i].address.street << endl;
            cout << "Area: " << cst[i].address.area << endl;
            cout << "City: " << cst[i].address.city << endl;
            cout << "State: " << cst[i].address.state << endl;
            cout << "Country: " << cst[i].address.country << endl;
            cout << "Postal Code: " << cst[i].address.postalcode << endl;
            cout << "\nRegistration Date: "
                << cst[i].reg_date.day << "/"
                << cst[i].reg_date.month << "/"
                << cst[i].reg_date.year << endl;
            return;
        }
    }
    cout << "\nNo Customer Found!" << endl;
}

void update_cstInfo() {
    if (cst_count == 0) {
        cout << "No Customers To Update!" << endl;
        return;
    }

    cout << "\nEnter Customer ID to update: ";
    int id = getValidInt();
    clearInputBuffer();

    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == id) {
            cout << "\n=====Update Customer Details=====" << endl;

            cout << "\nEnter New Name (Press Enter To Keep Current: " << cst[i].name << "): ";
            string new_name;
            getline(cin, new_name);
            if (!new_name.empty()) {
                if (isValidName(new_name)) {
                    new_name = toLowerCase(trimSpaces(new_name));
                    cst[i].name = new_name;
                }
                else {
                    cout << "Invalid name! Keeping current.\n";
                }
            }

            cout << "Enter New Age (Press Enter To Keep Current: " << cst[i].age << "): ";
            string new_age_str;
            getline(cin, new_age_str);
            if (!new_age_str.empty() && isNumberOnly(new_age_str)) {
                int Age = safeStoi(new_age_str);
                if (Age > 0 && Age <= 120) {
                    cst[i].age = new_age_str;
                }
                else {
                    cout << "Invalid age! Keeping current.\n";
                }
            }
            else if (!new_age_str.empty()) {
                cout << "Invalid age format! Keeping current.\n";
            }

            cout << "Enter New Phone No (Press Enter To Keep Current: " << cst[i].ph_no << "): ";
            string new_phoneNo;
            getline(cin, new_phoneNo);
            if (!new_phoneNo.empty() && isValidPhoneNumber(new_phoneNo)) {
                cst[i].ph_no = new_phoneNo;
            }
            else if (!new_phoneNo.empty()) {
                cout << "Invalid phone number! Keeping current.\n";
            }

            cout << "Enter New CNIC No (Press Enter To Keep Current: " << cst[i].cnic_no << "): ";
            string new_cnic_str;
            getline(cin, new_cnic_str);
            if (!new_cnic_str.empty() && isValidCNIC(new_cnic_str)) {
                cst[i].cnic_no = new_cnic_str;
            }
            else if (!new_cnic_str.empty()) {
                cout << "Invalid CNIC! Keeping current.\n";
            }

            cout << "Enter New Gender (Press Enter To Keep Current: " << cst[i].gender << "): ";
            string new_gender;
            getline(cin, new_gender);
            if (!new_gender.empty()) {
                if (isValidGender(new_gender)) {
                    cst[i].gender = toLowerCase(trimSpaces(new_gender));
                }
                else {
                    cout << "Invalid gender! Keeping current.\n";
                }
            }

            cout << "\nEnter New E-Mail (Press Enter To Keep Current: " << cst[i].e_mail << "): ";
            string new_email;
            getline(cin, new_email);
            if (!new_email.empty()) {
                if (isValidEmail(new_email)) {
                    cst[i].e_mail = toLowerCase(trimSpaces(new_email));
                }
                else {
                    cout << "Invalid Email! Keeping current.\n";
                }
            }

            cout << "\nEnter New KYC Status (Press Enter To Keep Current: " << cst[i].KYC_status << "): ";
            string new_kyc;
            getline(cin, new_kyc);
            if (!new_kyc.empty()) {
                if (isValidKYCStatus(new_kyc)) {
                    cst[i].KYC_status = toLowerCase(trimSpaces(new_kyc));
                }
                else {
                    cout << "Invalid KYC status! Keeping current.\n";
                }
            }

            cout << "\n-----Update Customer Address-----" << endl;
            cout << "\nEnter New House No (Press Enter To Keep Current: " << cst[i].address.house_no << "): ";
            string new_houseNo;
            getline(cin, new_houseNo);
            if (!new_houseNo.empty()) {
                cst[i].address.house_no = trimSpaces(new_houseNo);
            }

            cout << "Enter New Street (Press Enter To Keep Current: " << cst[i].address.street << "): ";
            string new_street;
            getline(cin, new_street);
            if (!new_street.empty()) {
                cst[i].address.street = trimSpaces(new_street);
            }

            cout << "Enter New Area (Press Enter To Keep Current: " << cst[i].address.area << "): ";
            string new_area;
            getline(cin, new_area);
            if (!new_area.empty()) {
                cst[i].address.area = trimSpaces(new_area);
            }

            cout << "Enter New City (Press Enter To Keep Current: " << cst[i].address.city << "): ";
            string new_city;
            getline(cin, new_city);
            if (!new_city.empty()) {
                cst[i].address.city = trimSpaces(new_city);
            }

            cout << "Enter New State (Press Enter To Keep Current: " << cst[i].address.state << "): ";
            string new_state;
            getline(cin, new_state);
            if (!new_state.empty()) {
                cst[i].address.state = trimSpaces(new_state);
            }

            cout << "Enter New Country (Press Enter To Keep Current: " << cst[i].address.country << "): ";
            string new_country;
            getline(cin, new_country);
            if (!new_country.empty()) {
                cst[i].address.country = trimSpaces(new_country);
            }

            cout << "Enter New Postal / Zip Code (Press 0 To Keep Current: " << cst[i].address.postalcode << "): ";
            string postalInput;
            getline(cin, postalInput);
            if (!postalInput.empty() && isNumberOnly(postalInput)) {
                int new_postalcode = safeStoi(postalInput);
                if (new_postalcode != 0 && isValidPostalCode(new_postalcode)) {
                    cst[i].address.postalcode = new_postalcode;
                }
            }

            saveToFile();
            cout << "\nCustomer information updated successfully!" << endl;
            return;
        }
    }
    cout << "\nCustomer not found!" << endl;
}

void delete_cst() {
    if (cst_count == 0) {
        cout << "No Customer To Delete!" << endl;
        return;
    }

    cout << "\nEnter Customer ID to delete: ";
    int id = getValidInt();
    clearInputBuffer();

    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == id) {
            cout << "\nAre you sure you want to delete customer: " << cst[i].name << "? (y/n): ";
            char confirm;
            cin >> confirm;
            clearInputBuffer();
            if (confirm == 'y' || confirm == 'Y') {
                for (int j = 0; j < acc_count; j++) {
                    if (acc[j].cst_ID == id) {
                        acc[j].status = "Closed";
                    }
                }

                for (int j = i; j < cst_count - 1; j++) {
                    cst[j] = cst[j + 1];
                }
                cst_count--;
                saveToFile();
                saveAccountsToFile();
                cout << "\nDeletion Completed successfully!" << endl;
            }
            else {
                cout << "\nDeletion Cancelled!" << endl;
            }
            return;
        }
    }
    cout << "\nCustomer not found!" << endl;
}

void search_cst() {
    if (cst_count == 0) {
        cout << "\nNo customers to search!" << endl;
        return;
    }

    cout << "\n=====Search Customer=====" << endl;
    cout << "\n1. Customer ID." << endl;
    cout << "2. Name." << endl;
    cout << "3. Phone No." << endl;
    cout << "4. CNIC No." << endl;
    cout << "Enter choice: ";
    int choice = getValidInt();
    clearInputBuffer();

    switch (choice) {
    case 1: {
        cout << "\nEnter Customer ID: ";
        int id = getValidInt();
        clearInputBuffer();

        bool found = false;
        for (int i = 0; i < cst_count; i++) {
            if (cst[i].cst_ID == id) {
                found = true;
                cout << "\n====== PERSONAL INFORMATION ======" << endl;
                cout << "\nCustomer ID   : " << cst[i].cst_ID << endl;
                cout << "Name            : " << cst[i].name << endl;
                cout << "Age             : " << cst[i].age << endl;
                cout << "Gender          : " << cst[i].gender << endl;
                cout << "Phone Number    : " << cst[i].ph_no << endl;
                cout << "CNIC NO         : " << cst[i].cnic_no << endl;
                cout << "Email           : " << cst[i].e_mail << endl;
                cout << "KYC Status      : " << cst[i].KYC_status << endl;
                cout << "Linked Accounts : " << cst[i].acc_count << endl;
                cout << "\n====== ADDRESS INFORMATION ======" << endl;
                cout << "\nHouse No      : " << cst[i].address.house_no << endl;
                cout << "Street          : " << cst[i].address.street << endl;
                cout << "Area            : " << cst[i].address.area << endl;
                cout << "City            : " << cst[i].address.city << endl;
                cout << "State           : " << cst[i].address.state << endl;
                cout << "Country         : " << cst[i].address.country << endl;
                cout << "Postal Code     : " << cst[i].address.postalcode << endl;
                cout << "\n====== REGISTRATION DETAILS ======" << endl;
                cout << "\nRegistration Date: " << cst[i].reg_date.day << "/"
                    << cst[i].reg_date.month << "/"
                    << cst[i].reg_date.year << endl;
                break;
            }
        }
        if (!found) {
            cout << "\nNo Customer Found With That ID!" << endl;
        }
        break;
    }
    case 2: {
        cout << "\nEnter Name: ";
        string name;
        getline(cin, name);
        name = toLowerCase(trimSpaces(name));

        bool found = false;
        int customerCount = 0;
        for (int i = 0; i < cst_count; i++) {
            string storedName = toLowerCase(cst[i].name);
            if (storedName.find(name) != string::npos) {
                customerCount++;
                found = true;
                cout << "\n====== CUSTOMER " << customerCount << " ======" << endl;
                cout << "\n====== PERSONAL INFORMATION ======" << endl;
                cout << "\nCustomer ID   : " << cst[i].cst_ID << endl;
                cout << "Name            : " << cst[i].name << endl;
                cout << "Age             : " << cst[i].age << endl;
                cout << "Gender          : " << cst[i].gender << endl;
                cout << "Phone Number    : " << cst[i].ph_no << endl;
                cout << "CNIC NO         : " << cst[i].cnic_no << endl;
                cout << "Email           : " << cst[i].e_mail << endl;
                cout << "KYC Status      : " << cst[i].KYC_status << endl;
                cout << "Linked Accounts : " << cst[i].acc_count << endl;
                cout << "\n====== ADDRESS INFORMATION ======" << endl;
                cout << "\nHouse No      : " << cst[i].address.house_no << endl;
                cout << "Street          : " << cst[i].address.street << endl;
                cout << "Area            : " << cst[i].address.area << endl;
                cout << "City            : " << cst[i].address.city << endl;
                cout << "State           : " << cst[i].address.state << endl;
                cout << "Country         : " << cst[i].address.country << endl;
                cout << "Postal Code     : " << cst[i].address.postalcode << endl;
                cout << "\n====== REGISTRATION DETAILS ======" << endl;
                cout << "\nRegistration Date: " << cst[i].reg_date.day << "/"
                    << cst[i].reg_date.month << "/"
                    << cst[i].reg_date.year << endl;
                cout << "=========================================\n";
            }
        }
        if (!found) {
            cout << "\nNo Customer Found With That Name!" << endl;
        }
        else if (customerCount > 1) {
            cout << "\nTotal " << customerCount << " customers found with similar names." << endl;
        }
        break;
    }
    case 3: {
        cout << "\nEnter Phone Number: ";
        string phone;
        getline(cin, phone);

        bool found = false;
        for (int i = 0; i < cst_count; i++) {
            if (cst[i].ph_no == phone) {
                found = true;
                cout << "\n====== PERSONAL INFORMATION ======" << endl;
                cout << "\nCustomer ID   : " << cst[i].cst_ID << endl;
                cout << "Name            : " << cst[i].name << endl;
                cout << "Age             : " << cst[i].age << endl;
                cout << "Gender          : " << cst[i].gender << endl;
                cout << "Phone Number    : " << cst[i].ph_no << endl;
                cout << "CNIC NO         : " << cst[i].cnic_no << endl;
                cout << "Email           : " << cst[i].e_mail << endl;
                cout << "KYC Status      : " << cst[i].KYC_status << endl;
                cout << "Linked Accounts : " << cst[i].acc_count << endl;
                cout << "\n====== ADDRESS INFORMATION ======" << endl;
                cout << "\nHouse No       : " << cst[i].address.house_no << endl;
                cout << "Street           : " << cst[i].address.street << endl;
                cout << "Area             : " << cst[i].address.area << endl;
                cout << "City             : " << cst[i].address.city << endl;
                cout << "State            : " << cst[i].address.state << endl;
                cout << "Country          : " << cst[i].address.country << endl;
                cout << "Postal Code      : " << cst[i].address.postalcode << endl;
                cout << "\n====== REGISTRATION DETAILS ======" << endl;
                cout << "\nRegistration Date: " << cst[i].reg_date.day << "/"
                    << cst[i].reg_date.month << "/"
                    << cst[i].reg_date.year << endl;
                break;
            }
        }
        if (!found) {
            cout << "\nNo Customer Found With That Phone No!" << endl;
        }
        break;
    }
    case 4: {
        cout << "\nEnter CNIC Number: ";
        string cnic;
        getline(cin, cnic);

        bool found = false;
        for (int i = 0; i < cst_count; i++) {
            if (cst[i].cnic_no == cnic) {
                found = true;
                cout << "\n====== PERSONAL INFORMATION ======" << endl;
                cout << "Customer ID     : " << cst[i].cst_ID << endl;
                cout << "Name            : " << cst[i].name << endl;
                cout << "Age             : " << cst[i].age << endl;
                cout << "Gender          : " << cst[i].gender << endl;
                cout << "Phone Number    : " << cst[i].ph_no << endl;
                cout << "CNIC NO         : " << cst[i].cnic_no << endl;
                cout << "Email           : " << cst[i].e_mail << endl;
                cout << "KYC Status      : " << cst[i].KYC_status << endl;
                cout << "Linked Accounts : " << cst[i].acc_count << endl;
                cout << "\n====== ADDRESS INFORMATION ======" << endl;
                cout << "House No        : " << cst[i].address.house_no << endl;
                cout << "Street          : " << cst[i].address.street << endl;
                cout << "Area            : " << cst[i].address.area << endl;
                cout << "City            : " << cst[i].address.city << endl;
                cout << "State           : " << cst[i].address.state << endl;
                cout << "Country         : " << cst[i].address.country << endl;
                cout << "Postal Code     : " << cst[i].address.postalcode << endl;
                cout << "\n====== REGISTRATION DETAILS ======" << endl;
                cout << "Registration Date: " << cst[i].reg_date.day << "/"
                    << cst[i].reg_date.month << "/"
                    << cst[i].reg_date.year << endl;
                break;
            }
        }
        if (!found) {
            cout << "\nNo Customer Found With That CNIC No!" << endl;
        }
        break;
    }
    default:
        cout << "\nInvalid Choice!" << endl;
    }
}

void displayAllCustomers() {
    if (cst_count == 0) {
        cout << "\nNo customers to display!" << endl;
        return;
    }
    cout << "\n========== ALL CUSTOMERS LIST ==========" << endl;
    cout << "\nTotal Customers: " << cst_count << endl;
    cout << "\n========================================" << endl;
    for (int i = 0; i < cst_count; i++) {
        cout << "\nCustomer #" << (i + 1) << ":" << endl;
        cout << "\nID      : " << cst[i].cst_ID << endl;
        cout << "Name     : " << cst[i].name << endl;
        cout << "Age      : " << cst[i].age << endl;
        cout << "Gender   : " << cst[i].gender << endl;
        cout << "Phone    : " << cst[i].ph_no << endl;
        cout << "CNIC     : " << cst[i].cnic_no << endl;
        cout << "City     : " << cst[i].address.city << endl;
        cout << "KYC      : " << cst[i].KYC_status << endl;
        cout << "Accounts : " << cst[i].acc_count << endl;
        cout << "---------------------------------------" << endl;
    }
    cout << "\nEnd of customer list." << endl;
}

void customerMenu() {
    int choice;
    do {
        cout << "\n========== CUSTOMER MANAGEMENT SYSTEM ==========" << endl;
        cout << "\n1: Add New Customer.";
        cout << "\n2: View Customer Details.";
        cout << "\n3: Update Customer Information.";
        cout << "\n4: Delete Customer.";
        cout << "\n5: Search Customer.";
        cout << "\n6: Display All Customers.";
        cout << "\n7: Back To Main Menu." << endl << endl;

        cout << "\nEnter Your Choice: ";
        choice = getValidInt();

        switch (choice) {
        case 1: add_newcst(); break;
        case 2: view_cstDetail(); break;
        case 3: update_cstInfo(); break;
        case 4: delete_cst(); break;
        case 5: search_cst(); break;
        case 6: displayAllCustomers(); break;
        case 7: cout << "\nReturning to Main Menu.....\n"; break;
        default: cout << "Invalid Input!"; break;
        }
    } while (choice != 7);
}

// ACCOUNT MANAGEMENT FUNCTIONS

void open_newAcc() {
    if (acc_count >= MAX_ACCOUNTS) {
        cout << "Error! Maximum Capacity Is Reached." << endl;
        return;
    }

    cout << "\n=====Open New Account=====" << endl;
    cout << "\n-----Account Types-----" << endl;
    cout << "\n1. Savings Account." << endl;
    cout << "2. Current Account." << endl;
    cout << "3. Fixed Deposit (FD)." << endl;
    cout << "4. Recurring Deposit (RD)." << endl;

    int type;
    cout << "Enter Account Type (1-4): ";
    type = getValidInt();

    string acc_type;
    switch (type) {
    case 1: acc_type = "Savings Account"; break;
    case 2: acc_type = "Current Account"; break;
    case 3: acc_type = "Fixed Deposit"; break;
    case 4: acc_type = "Recurring Deposit"; break;
    default: cout << "Invalid Input!" << endl; return;
    }

    cout << "Enter Customer ID: ";
    int cst_id = getValidInt();

    bool customer_found = false;
    int customer_index = -1;
    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == cst_id) {
            customer_found = true;
            customer_index = i;
            break;
        }
    }

    if (!customer_found) {
        cout << "Error! Customer Not Found!" << endl;
        return;
    }

    if (cst[customer_index].acc_count >= 5) {
        cout << "Error! Customer Already Has Maximum 5 Accounts!" << endl;
        return;
    }

    for (int i = 0; i < acc_count; i++) {
        if (acc[i].cst_ID == cst_id && acc[i].acc_type == acc_type && acc[i].status != "Closed") {
            cout << "Error! Customer Already Has This Type Of Account!" << endl;
            return;
        }
    }

    Account& new_acc = acc[acc_count];
    new_acc.acc_no = to_string(++last_accNo);
    new_acc.cst_ID = cst_id;
    new_acc.acc_type = acc_type;
    new_acc.status = "Active";

    cout << "Enter Initial Deposit: $";
    new_acc.balance = getValidDouble();
    while (new_acc.balance < 0) {
        cout << "Invalid amount! Enter positive number: $";
        new_acc.balance = getValidDouble();
    }

    cout << "\n--- Account Opening Date ---" << endl;
    while (true) {
        cout << "Enter Day: ";
        int day = getValidInt();
        cout << "Enter Month: ";
        int month = getValidInt();
        cout << "Enter Year: ";
        int year = getValidInt();

        if (isValidDate(day, month, year)) {
            new_acc.open_date.day = day;
            new_acc.open_date.month = month;
            new_acc.open_date.year = year;
            break;
        }
        else {
            cout << "Invalid date! Please enter a valid date.\n";
        }
    }

    if (acc_type == "Fixed Deposit" || acc_type == "Recurring Deposit") {
        cout << "Enter Interest Rate (%): ";
        new_acc.int_rate = getValidDouble();
        cout << "Enter Tenure (Months): ";
        new_acc.tenure = getValidInt();
    }
    else {
        new_acc.int_rate = 0.0;
        new_acc.tenure = 0;
    }

    if (cst[customer_index].acc_count < 5) {
        cst[customer_index].linked_acc[cst[customer_index].acc_count] = acc_count;
        cst[customer_index].acc_count++;
    }

    acc_count++;

    saveAccountsToFile();
    saveToFile();

    cout << "\n========================================" << endl;
    cout << "Account Created Successfully!" << endl;
    cout << "Account Number : " << new_acc.acc_no << endl;
    cout << "Customer Name  : " << cst[customer_index].name << endl;
    cout << "Account Type   : " << new_acc.acc_type << endl;
    cout << "Opening Date   : " << new_acc.open_date.day << "/"
        << new_acc.open_date.month << "/" << new_acc.open_date.year << endl;
    cout << "Initial Amount : $" << new_acc.balance << endl;
    cout << "========================================" << endl;
}

void view_accDetails() {
    if (acc_count == 0) {
        cout << "No Accounts To Display!" << endl;
        return;
    }

    cout << "\n===== View Account Details =====" << endl;
    cout << "\n1. By Account Number." << endl;
    cout << "2. By Customer ID." << endl;
    cout << "Enter choice: ";
    int choice = getValidInt();
    clearInputBuffer();

    if (choice == 1) {
        cout << "Enter Account Number: ";
        string acc_no;
        getline(cin, acc_no);

        bool found = false;
        for (int i = 0; i < acc_count; i++) {
            if (acc[i].acc_no == acc_no) {
                found = true;
                cout << "\n====== ACCOUNT INFORMATION ======" << endl;
                cout << "Account Number     : " << acc[i].acc_no << endl;
                cout << "Customer ID        : " << acc[i].cst_ID << endl;

                for (int j = 0; j < cst_count; j++) {
                    if (cst[j].cst_ID == acc[i].cst_ID) {
                        cout << "Customer Name : " << cst[j].name << endl;
                        break;
                    }
                }

                cout << "Account Type       : " << acc[i].acc_type << endl;
                cout << "Balance            : $" << acc[i].balance << endl;
                cout << "Status             : " << acc[i].status << endl;
                cout << "Opening Date       : " << acc[i].open_date.day << "/"
                    << acc[i].open_date.month << "/" << acc[i].open_date.year << endl;

                if (acc[i].acc_type == "Fixed Deposit" || acc[i].acc_type == "Recurring Deposit") {
                    cout << "Interest Rate      : " << acc[i].int_rate << "%" << endl;
                    cout << "Tenure             : " << acc[i].tenure << " months" << endl;
                }
                cout << "========================================" << endl;
                break;
            }
        }
        if (!found) {
            cout << "Account Not Found!" << endl;
        }
    }
    else if (choice == 2) {
        cout << "Enter Customer ID: ";
        int cst_id = getValidInt();
        clearInputBuffer();

        bool found = false;
        int accountCount = 0;
        for (int i = 0; i < acc_count; i++) {
            if (acc[i].cst_ID == cst_id) {
                accountCount++;
                found = true;
                cout << "\n====== ACCOUNT " << accountCount << " ======" << endl;
                cout << "Account Number     : " << acc[i].acc_no << endl;
                cout << "Customer ID        : " << acc[i].cst_ID << endl;

                for (int j = 0; j < cst_count; j++) {
                    if (cst[j].cst_ID == cst_id) {
                        cout << "Customer Name: " << cst[j].name << endl;
                        break;
                    }
                }

                cout << "Account Type       : " << acc[i].acc_type << endl;
                cout << "Balance            : $" << acc[i].balance << endl;
                cout << "Status             : " << acc[i].status << endl;
                cout << "Opening Date       : " << acc[i].open_date.day << "/"
                    << acc[i].open_date.month << "/" << acc[i].open_date.year << endl;

                if (acc[i].acc_type == "Fixed Deposit" || acc[i].acc_type == "Recurring Deposit") {
                    cout << "Interest Rate      : " << acc[i].int_rate << "%" << endl;
                    cout << "Tenure             : " << acc[i].tenure << " months" << endl;
                }
                cout << "========================================" << endl;
            }
        }
        if (!found) {
            cout << "No Accounts Found For This Customer!" << endl;
        }
        else if (accountCount > 1) {
            cout << "Total " << accountCount << " accounts found for this customer." << endl;
        }
    }
    else {
        cout << "Invalid Choice!" << endl;
    }
}

void update_accInfo() {
    if (acc_count == 0) {
        cout << "No Accounts To Update!" << endl;
        return;
    }

    cout << "Enter Account Number To Update: ";
    string acc_no;
    cin >> acc_no;
    clearInputBuffer();

    bool found = false;
    for (int i = 0; i < acc_count; i++) {
        if (acc[i].acc_no == acc_no && acc[i].status != "Closed") {
            found = true;
            cout << "\n===== Update Account Information =====" << endl;

            if (acc[i].acc_type == "Fixed Deposit" || acc[i].acc_type == "Recurring Deposit") {
                double new_rate;
                cout << "Current Interest Rate: " << acc[i].int_rate << "%" << endl;
                cout << "Enter New Interest Rate (Press 0 To Keep Current): ";
                new_rate = getValidDouble();
                clearInputBuffer();
                if (new_rate > 0) {
                    acc[i].int_rate = new_rate;
                }

                int new_tenure;
                cout << "Current Tenure: " << acc[i].tenure << " months" << endl;
                cout << "Enter New Tenure (Press 0 To Keep Current): ";
                new_tenure = getValidInt();
                clearInputBuffer();
                if (new_tenure > 0) {
                    acc[i].tenure = new_tenure;
                }
            }

            string new_status;
            cout << "Current Status: " << acc[i].status << endl;
            cout << "Enter New Status (Press Enter To Keep Current): ";
            getline(cin, new_status);
            if (!new_status.empty()) {
                new_status = toLowerCase(trimSpaces(new_status));
                if (new_status == "active" || new_status == "inactive" || new_status == "closed") {
                    acc[i].status = new_status;
                }
                else {
                    cout << "Invalid status! Keeping current.\n";
                }
            }

            saveAccountsToFile();
            cout << "Account Information Updated Successfully!" << endl;
            break;
        }
    }

    if (!found) {
        cout << "Account Not Found Or Is Closed!" << endl;
    }
}

void close_acc() {
    if (acc_count == 0) {
        cout << "No Accounts To Close!" << endl;
        return;
    }

    cout << "Enter Account Number To Close: ";
    string acc_no;
    cin >> acc_no;
    clearInputBuffer();

    bool found = false;
    int acc_index = -1;
    for (int i = 0; i < acc_count; i++) {
        if (acc[i].acc_no == acc_no && acc[i].status != "Closed") {
            found = true;
            acc_index = i;
            break;
        }
    }

    if (!found) {
        cout << "Account Not Found Or Already Closed!" << endl;
        return;
    }

    string customer_name = "Unknown";
    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == acc[acc_index].cst_ID) {
            customer_name = cst[i].name;
            break;
        }
    }

    cout << "\n===== Account Closure Details =====" << endl;
    cout << "Account Holder : " << customer_name << endl;
    cout << "Account Type   : " << acc[acc_index].acc_type << endl;
    cout << "Account Number : " << acc[acc_index].acc_no << endl;
    cout << "Account Balance : $" << acc[acc_index].balance << endl;

    if (acc[acc_index].balance > 0) {
        cout << "Warning! Account Has Balance. Withdraw Funds Before Closing." << endl;
        return;
    }

    cout << "Are You Sure You Want To Close This Account? (y/n): ";
    char confirm;
    cin >> confirm;
    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        acc[acc_index].status = "Closed";

        for (int i = 0; i < cst_count; i++) {
            if (cst[i].cst_ID == acc[acc_index].cst_ID) {
                for (int j = 0; j < cst[i].acc_count; j++) {
                    if (cst[i].linked_acc[j] == acc_index) {
                        for (int k = j; k < cst[i].acc_count - 1; k++) {
                            cst[i].linked_acc[k] = cst[i].linked_acc[k + 1];
                        }
                        cst[i].acc_count--;
                        break;
                    }
                }
                break;
            }
        }

        saveAccountsToFile();
        saveToFile();
        cout << "Account Closed Successfully!" << endl;
    }
    else {
        cout << "Account Closure Cancelled!" << endl;
    }
}

void search_acc() {
    if (acc_count == 0) {
        cout << "No Accounts To Search!" << endl;
        return;
    }

    cout << "\n===== Search Account =====" << endl;
    cout << "\n1. By Account Number." << endl;
    cout << "2. By Customer ID." << endl;
    cout << "Enter choice: ";
    int choice = getValidInt();
    clearInputBuffer();

    switch (choice) {
    case 1: {
        cout << "Enter Account Number: ";
        string acc_no;
        getline(cin, acc_no);
        acc_no = trimSpaces(acc_no);

        bool found = false;
        for (int i = 0; i < acc_count; i++) {
            if (acc[i].acc_no == acc_no) {
                found = true;
                cout << "\n====== ACCOUNT INFORMATION ======" << endl;
                cout << "Account Number     : " << acc[i].acc_no << endl;
                cout << "Customer ID        : " << acc[i].cst_ID << endl;

                for (int j = 0; j < cst_count; j++) {
                    if (cst[j].cst_ID == acc[i].cst_ID) {
                        cout << "Customer Name: " << cst[j].name << endl;
                        break;
                    }
                }

                cout << "Account Type       : " << acc[i].acc_type << endl;
                cout << "Balance            : $" << acc[i].balance << endl;
                cout << "Status             : " << acc[i].status << endl;
                cout << "Opening Date       : " << acc[i].open_date.day << "/"
                    << acc[i].open_date.month << "/" << acc[i].open_date.year << endl;

                if (acc[i].acc_type == "Fixed Deposit" || acc[i].acc_type == "Recurring Deposit") {
                    cout << "Interest Rate      : " << acc[i].int_rate << "%" << endl;
                    cout << "Tenure             : " << acc[i].tenure << " months" << endl;
                }
                cout << "========================================" << endl;
                break;
            }
        }
        if (!found) {
            cout << "Account Not Found!" << endl;
        }
        break;
    }
    case 2: {
        cout << "Enter Customer ID: ";
        int cst_id = getValidInt();
        clearInputBuffer();

        bool found = false;
        int accountCount = 0;
        for (int i = 0; i < acc_count; i++) {
            if (acc[i].cst_ID == cst_id) {
                accountCount++;
                found = true;
                cout << "\n====== ACCOUNT " << accountCount << " ======" << endl;
                cout << "Account Number     : " << acc[i].acc_no << endl;
                cout << "Customer ID        : " << acc[i].cst_ID << endl;

                for (int j = 0; j < cst_count; j++) {
                    if (cst[j].cst_ID == cst_id) {
                        cout << "Customer Name: " << cst[j].name << endl;
                        break;
                    }
                }

                cout << "Account Type       : " << acc[i].acc_type << endl;
                cout << "Balance            : $" << acc[i].balance << endl;
                cout << "Status             : " << acc[i].status << endl;
                cout << "Opening Date       : " << acc[i].open_date.day << "/"
                    << acc[i].open_date.month << "/" << acc[i].open_date.year << endl;

                if (acc[i].acc_type == "Fixed Deposit" || acc[i].acc_type == "Recurring Deposit") {
                    cout << "Interest Rate      : " << acc[i].int_rate << "%" << endl;
                    cout << "Tenure             : " << acc[i].tenure << " months" << endl;
                }
                cout << "========================================" << endl;
            }
        }
        if (!found) {
            cout << "No Accounts Found For This Customer!" << endl;
        }
        else if (accountCount > 1) {
            cout << "Total " << accountCount << " accounts found for this customer." << endl;
        }
        break;
    }
    default:
        cout << "Invalid Choice!" << endl;
    }
}

void displayAllAccounts() {
    if (acc_count == 0) {
        cout << "No Accounts To Display!" << endl;
        return;
    }

    cout << "\n========== ALL ACCOUNTS LIST ==========" << endl;
    cout << "Total Accounts: " << acc_count << endl;

    int active_count = 0;
    for (int i = 0; i < acc_count; i++) {
        if (acc[i].status == "Active")
            active_count++;
    }
    cout << "Active Accounts: " << active_count << endl;
    cout << "Closed Accounts: " << (acc_count - active_count) << endl;

    cout << "========================================" << endl;

    for (int i = 0; i < acc_count; i++) {
        cout << "\nAccount #" << (i + 1) << ":" << endl;
        cout << "Account No   : " << acc[i].acc_no << endl;
        cout << "Customer ID  : " << acc[i].cst_ID << endl;

        for (int j = 0; j < cst_count; j++) {
            if (cst[j].cst_ID == acc[i].cst_ID) {
                cout << "Customer Name: " << cst[j].name << endl;
                break;
            }
        }

        cout << "Type         : " << acc[i].acc_type << endl;
        cout << "Balance      : $" << acc[i].balance << endl;
        cout << "Status       : " << acc[i].status << endl;
        cout << "---------------------------------------" << endl;
    }

    cout << "End Of Account List." << endl;
}

void accountMenu() {
    int choice;
    do {
        cout << "\n========== ACCOUNT MANAGEMENT SYSTEM ==========" << endl;
        cout << "\n1: Open New Account.";
        cout << "\n2: View Account Details.";
        cout << "\n3: Update Account Information.";
        cout << "\n4: Close an Account.";
        cout << "\n5: Search Account.";
        cout << "\n6: List All Accounts.";
        cout << "\n7: Back To Main Menu." << endl << endl;
        cout << "Enter Your choice: ";
        choice = getValidInt();
        switch (choice) {
        case 1: open_newAcc(); break;
        case 2: view_accDetails(); break;
        case 3: update_accInfo(); break;
        case 4: close_acc(); break;
        case 5: search_acc(); break;
        case 6: displayAllAccounts(); break;
        case 7: cout << "\nReturning to Main Menu.....\n"; break;
        default: cout << "Invalid Input!"; break;
        }
    } while (choice != 7);
}

// TRANSACTION FUNCTIONS

struct Transaction {
    long long txn_id;
    string acc_no;
    string type;
    double amount;
    string datetime;
    string remarks;
    double balance_after;
};

Transaction txnArray[MAX_TRANSACTIONS];
int txn_count = 0;
long long last_txn_id = 100000;

string currentDateTime() {
    time_t now = time(0);
    tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    char buf[80];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", &localTime);
    return string(buf);
}

void saveTransactions() {
    ofstream out("transactions.txt");
    for (int i = 0; i < txn_count && i < MAX_TRANSACTIONS; i++) {
        out << txnArray[i].txn_id << "|"
            << txnArray[i].acc_no << "|"
            << txnArray[i].type << "|"
            << txnArray[i].amount << "|"
            << txnArray[i].datetime << "|"
            << txnArray[i].remarks << "|"
            << txnArray[i].balance_after << endl;
    }
    out.close();
}

void loadTransactions() {
    ifstream in("transactions.txt");
    if (!in) return;

    txn_count = 0;
    string line, temp;
    while (getline(in, line) && txn_count < MAX_TRANSACTIONS) {
        if (line.empty()) continue;

        stringstream ss(line);
        getline(ss, temp, '|'); txnArray[txn_count].txn_id = safeStoll(temp);
        getline(ss, txnArray[txn_count].acc_no, '|');
        getline(ss, txnArray[txn_count].type, '|');
        getline(ss, temp, '|'); txnArray[txn_count].amount = safeStod(temp);
        getline(ss, txnArray[txn_count].datetime, '|');
        getline(ss, txnArray[txn_count].remarks, '|');
        getline(ss, temp, '|'); txnArray[txn_count].balance_after = safeStod(temp);
        txn_count++;
    }
    in.close();
}

int findAccountIndex(const string& acc_no) {
    for (int i = 0; i < acc_count; i++) {
        if (acc[i].acc_no == acc_no)
            return i;
    }
    return -1;
}

void depositMoney() {
    cout << "Enter Account Number: ";
    string acc_no;
    getline(cin, acc_no);

    int idx = findAccountIndex(acc_no);
    if (idx == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter Amount: $";
    double amount = getValidDouble();

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    acc[idx].balance += amount;

    if (txn_count >= MAX_TRANSACTIONS) {
        cout << "Transaction limit reached!\n";
        return;
    }

    Transaction& t = txnArray[txn_count++];
    t.txn_id = ++last_txn_id;
    t.acc_no = acc_no;
    t.type = "Deposit";
    t.amount = amount;
    t.datetime = currentDateTime();
    t.remarks = "Cash Deposit";
    t.balance_after = acc[idx].balance;

    saveAccountsToFile();
    saveTransactions();
    cout << "Deposit Successful. New Balance: $" << acc[idx].balance << endl;
}

void withdrawMoney() {
    cout << "Enter Account Number: ";
    string acc_no;
    getline(cin, acc_no);

    int idx = findAccountIndex(acc_no);
    if (idx == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter Amount: $";
    double amount = getValidDouble();

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    if (amount > acc[idx].balance) {
        cout << "Insufficient balance!\n";
        return;
    }

    acc[idx].balance -= amount;

    if (txn_count >= MAX_TRANSACTIONS) {
        cout << "Transaction limit reached!\n";
        return;
    }

    Transaction& t = txnArray[txn_count++];
    t.txn_id = ++last_txn_id;
    t.acc_no = acc_no;
    t.type = "Withdraw";
    t.amount = amount;
    t.datetime = currentDateTime();
    t.remarks = "Cash Withdrawal";
    t.balance_after = acc[idx].balance;

    saveAccountsToFile();
    saveTransactions();
    cout << "Withdrawal Successful. New Balance: $" << acc[idx].balance << endl;
}

void balanceInquiry() {
    cout << "Enter Account Number: ";
    string acc_no;
    getline(cin, acc_no);

    int idx = findAccountIndex(acc_no);
    if (idx == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Current Balance: $" << acc[idx].balance << endl;
}

void moneyTransfer() {
    string from, to;
    double amount;

    cout << "From Account: ";
    getline(cin, from);
    cout << "To Account: ";
    getline(cin, to);
    cout << "Amount: $";
    amount = getValidDouble();

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    int f = findAccountIndex(from);
    int t_idx = findAccountIndex(to);

    if (f == -1 || t_idx == -1) {
        cout << "One or both accounts not found!\n";
        return;
    }

    if (acc[f].balance < amount) {
        cout << "Insufficient balance in source account!\n";
        return;
    }

    acc[f].balance -= amount;
    acc[t_idx].balance += amount;

    if (txn_count + 2 >= MAX_TRANSACTIONS) {
        cout << "Transaction limit reached!\n";
        return;
    }

    Transaction& out = txnArray[txn_count++];
    out.txn_id = ++last_txn_id;
    out.acc_no = from;
    out.type = "Transfer Out";
    out.amount = amount;
    out.datetime = currentDateTime();
    out.remarks = "To " + to;
    out.balance_after = acc[f].balance;

    Transaction& in = txnArray[txn_count++];
    in.txn_id = ++last_txn_id;
    in.acc_no = to;
    in.type = "Transfer In";
    in.amount = amount;
    in.datetime = currentDateTime();
    in.remarks = "From " + from;
    in.balance_after = acc[t_idx].balance;

    saveAccountsToFile();
    saveTransactions();
    cout << "Transfer Successful!\n";
    cout << "From Account New Balance: $" << acc[f].balance << endl;
    cout << "To Account New Balance: $" << acc[t_idx].balance << endl;
}

void miniStatement() {
    cout << "Enter Account Number: ";
    string acc_no;
    getline(cin, acc_no);

    cout << "Enter number of transactions (5 or 10): ";
    int limit = getValidInt();

    if (limit != 5 && limit != 10) {
        cout << "Invalid limit! Enter 5 or 10.\n";
        return;
    }

    cout << "\n--- MINI STATEMENT ---\n";
    int count = 0;

    for (int i = txn_count - 1; i >= 0 && count < limit; i--) {
        if (txnArray[i].acc_no == acc_no) {
            cout << txnArray[i].datetime << " | "
                << txnArray[i].type << " | $"
                << txnArray[i].amount << " | Balance: $"
                << txnArray[i].balance_after << endl;
            count++;
        }
    }

    if (count == 0)
        cout << "No transactions found.\n";
}

void fullStatement() {
    cout << "Enter Account Number: ";
    string acc_no;
    getline(cin, acc_no);

    cout << "\n--- FULL STATEMENT ---\n";
    bool found = false;
    for (int i = 0; i < txn_count; i++) {
        if (txnArray[i].acc_no == acc_no) {
            found = true;
            cout << txnArray[i].txn_id << " | "
                << txnArray[i].datetime << " | "
                << txnArray[i].type << " | $"
                << txnArray[i].amount << " | Balance: $"
                << txnArray[i].balance_after << endl;
        }
    }
    if (!found) {
        cout << "No transactions found for this account.\n";
    }
}

struct Atmaccount {
    int accNo;
    int pin;
    double balance;
};

Atmaccount atm_acc[100];
int atm_accCount = 0;

void loadATMAccounts() {
    ifstream file("atm_accounts.txt");
    if (!file) return;

    atm_accCount = 0;
    string line, temp;

    while (getline(file, line) && atm_accCount < 100) {
        if (line.empty()) continue;

        stringstream ss(line);
        Atmaccount a;

        getline(ss, temp, '|'); a.accNo = safeStoi(temp);
        getline(ss, temp, '|'); a.pin = safeStoi(temp);
        getline(ss, temp, '|'); a.balance = safeStod(temp);

        atm_acc[atm_accCount++] = a;
    }
    file.close();
}

void saveATMAccounts() {
    ofstream file("atm_accounts.txt");
    for (int i = 0; i < atm_accCount; i++) {
        file << atm_acc[i].accNo << "|"
            << atm_acc[i].pin << "|"
            << atm_acc[i].balance << endl;
    }
    file.close();
}

void atmMenu(int index) {
    int choice;
    double amount;

    do {
        cout << "\n--- ATM MENU ---\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        choice = getValidInt();

        switch (choice) {
        case 1:
            cout << "Current Balance: $" << atm_acc[index].balance << endl;
            break;

        case 2:
            cout << "Enter deposit amount: $";
            amount = getValidDouble();
            if (amount > 0) {
                atm_acc[index].balance += amount;
                saveATMAccounts();
                cout << "Deposit successful. New Balance: $" << atm_acc[index].balance << endl;
            }
            else {
                cout << "Invalid amount!\n";
            }
            break;

        case 3:
            cout << "Enter withdrawal amount: $";
            amount = getValidDouble();
            if (amount <= atm_acc[index].balance && amount > 0) {
                atm_acc[index].balance -= amount;
                saveATMAccounts();
                cout << "Please collect your cash. New Balance: $" << atm_acc[index].balance << endl;
            }
            else {
                cout << "Invalid amount or insufficient balance!\n";
            }
            break;

        case 4:
            cout << "Thank you for using ATM.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);
}

void createAtmaccount() {
    if (atm_accCount >= 100) {
        cout << "Maximum ATM accounts reached!\n";
        return;
    }

    Atmaccount newAcc;
    int pin1, pin2;

    cout << "\n--- CREATE NEW ATM ACCOUNT ---\n";
    cout << "Enter Account Number: ";
    newAcc.accNo = getValidInt();

    for (int i = 0; i < atm_accCount; i++) {
        if (atm_acc[i].accNo == newAcc.accNo) {
            cout << "Account number already exists!\n";
            return;
        }
    }

    do {
        cout << "Create 4-digit PIN: ";
        pin1 = getValidInt();
        cout << "Confirm PIN: ";
        pin2 = getValidInt();

        if (pin1 != pin2 || pin1 < 1000 || pin1 > 9999) {
            cout << "PIN mismatch or invalid! Try again.\n";
        }
    } while (pin1 != pin2 || pin1 < 1000 || pin1 > 9999);

    newAcc.pin = pin1;

    cout << "Enter initial balance: $";
    newAcc.balance = getValidDouble();

    atm_acc[atm_accCount++] = newAcc;
    saveATMAccounts();
    cout << "ATM Account created successfully!\n";
}

void atmSimulation() {
    int choice;
    loadATMAccounts();

    do {
        cout << "\n--- ATM SIMULATION MENU ---\n";
        cout << "1. Create New ATM Account\n";
        cout << "2. Login to Existing ATM Account\n";
        cout << "3. Back to Transaction Menu\n";
        cout << "Enter choice: ";
        choice = getValidInt();

        switch (choice) {
        case 1: {
            createAtmaccount();
            break;
        }
        case 2: {
            if (atm_accCount == 0) {
                cout << "No ATM accounts exist. Please create one first.\n";
                break;
            }

            cout << "\n--- ATM LOGIN ---\n";
            cout << "Enter Account Number: ";
            int accNo = getValidInt();
            cout << "Enter PIN: ";
            int pin = getValidInt();

            bool found = false;
            for (int i = 0; i < atm_accCount; i++) {
                if (atm_acc[i].accNo == accNo && atm_acc[i].pin == pin) {
                    atmMenu(i);
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Invalid Account Number or PIN!\n";
            }
            break;
        }
        case 3:
            cout << "Returning to Transaction Menu...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 3);
}

void transactionMenu() {
    int choice;
    do {
        cout << "\n==================== TRANSACTIONS ====================\n";
        cout << "1. Deposit Money\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Balance Inquiry\n";
        cout << "4. Money Transfer\n";
        cout << "5. Mini Statement\n";
        cout << "6. Full Statement\n";
        cout << "7. ATM Simulation\n";
        cout << "8. Back to Main Menu\n";
        cout << "------------------------------------------------------\n";
        cout << "Enter your choice: ";
        choice = getValidInt();
        clearInputBuffer();

        switch (choice) {
        case 1: depositMoney(); break;
        case 2: withdrawMoney(); break;
        case 3: balanceInquiry(); break;
        case 4: moneyTransfer(); break;
        case 5: miniStatement(); break;
        case 6: fullStatement(); break;
        case 7: atmSimulation(); break;
        case 8: break;
        default: cout << "Invalid choice!\n";
        }
    } while (choice != 8);
}

// LOAN FUNCTIONS

struct Loan {
    int loanID;
    int customerID;
    string loanType;
    double amount;
    double interestRate;
    int tenure;
    double emi;
    string status;
};

Loan loans[100];
int loanCount = 0;
int lastLoanID = 0;
double maxEmi = 0.0;

double calculateEMI(double amount, double rate, int months) {
    double r = rate / (12 * 100);
    if (r == 0) return amount / months;
    return (amount * r * pow(1 + r, months)) / (pow(1 + r, months) - 1);
}

void loadLoans() {
    ifstream file("loans.txt");
    if (!file) return;

    loanCount = 0;
    lastLoanID = 0;
    string line, temp;

    while (getline(file, line) && loanCount < 100) {
        if (line.empty()) continue;

        stringstream ss(line);
        Loan l;

        getline(ss, temp, '|'); l.loanID = safeStoi(temp);
        getline(ss, temp, '|'); l.customerID = safeStoi(temp);
        getline(ss, l.loanType, '|');
        getline(ss, temp, '|'); l.amount = safeStod(temp);
        getline(ss, temp, '|'); l.interestRate = safeStod(temp);
        getline(ss, temp, '|'); l.tenure = safeStoi(temp);
        getline(ss, temp, '|'); l.emi = safeStod(temp);
        getline(ss, l.status, '|');

        loans[loanCount++] = l;
        if (l.loanID > lastLoanID)
            lastLoanID = l.loanID;
    }
    file.close();
}

void saveLoans() {
    ofstream file("loans.txt");
    for (int i = 0; i < loanCount; i++) {
        file << loans[i].loanID << "|"
            << loans[i].customerID << "|"
            << loans[i].loanType << "|"
            << loans[i].amount << "|"
            << loans[i].interestRate << "|"
            << loans[i].tenure << "|"
            << loans[i].emi << "|"
            << loans[i].status << endl;
    }
    file.close();
}

void applyLoan() {
    if (loanCount >= 100) {
        cout << "Maximum loans reached!\n";
        return;
    }

    double monthlyIncome, loanAmount, interestRate;
    int tenure, customerID;
    string loanType;

    cout << "\n--- LOAN ELIGIBILITY CHECK ---\n";
    cout << "Enter Customer ID: ";
    customerID = getValidInt();

    bool customerExists = false;
    for (int i = 0; i < cst_count; i++) {
        if (cst[i].cst_ID == customerID) {
            customerExists = true;
            break;
        }
    }

    if (!customerExists) {
        cout << "Customer not found!\n";
        return;
    }

    cout << "Enter Monthly Income: $";
    monthlyIncome = getValidDouble();

    if (monthlyIncome < 15000) {
        cout << "Not eligible: Income too low (minimum $15,000).\n";
        return;
    }

    cout << "Loan Types:\n";
    cout << "1. Personal\n2. Home\n3. Vehicle\n4. Student\n5. Business\n";
    int ch;
    cout << "Enter choice (1-5): ";
    ch = getValidInt();

    switch (ch) {
    case 1: loanType = "Personal"; break;
    case 2: loanType = "Home"; break;
    case 3: loanType = "Vehicle"; break;
    case 4: loanType = "Student"; break;
    case 5: loanType = "Business"; break;
    default:
        cout << "Invalid choice! Defaulting to Personal.\n";
        loanType = "Personal";
    }

    cout << "Enter Loan Amount: $";
    loanAmount = getValidDouble();

    if (loanAmount > monthlyIncome * 20) {
        cout << "Not eligible: Loan amount exceeds limit (20x monthly income).\n";
        return;
    }

    cout << "Enter Interest Rate (%): ";
    interestRate = getValidDouble();

    cout << "Enter Tenure (Months, 6-360): ";
    tenure = getValidInt();

    if (tenure < 6 || tenure > 360) {
        cout << "Not eligible: Invalid tenure (must be 6-360 months).\n";
        return;
    }

    double emi = calculateEMI(loanAmount, interestRate, tenure);

    double maxEmi;
    if (loanType == "Personal")
        maxEmi = monthlyIncome * 0.40;
    else if (loanType == "Home")
        maxEmi = monthlyIncome * 0.50;
    else if (loanType == "Vehicle")
        maxEmi = monthlyIncome * 0.45;
    else if (loanType == "Student")
        maxEmi = monthlyIncome * 0.30;
    else if (loanType == "Business")
        maxEmi = monthlyIncome * 0.50;

    if (emi > maxEmi) {
        cout << "Not eligible: EMI exceeds repayment capacity.\n";
        cout << "Calculated EMI: $" << emi << endl;
        cout << "Maximum allowed EMI: $" << maxEmi << endl;
        return;
    }

    cout << "\nEligibility Check Passed!\n";
    cout << "Calculated EMI: $" << emi << endl;

    Loan l;
    l.loanID = ++lastLoanID;
    l.customerID = customerID;
    l.loanType = loanType;
    l.amount = loanAmount;
    l.interestRate = interestRate;
    l.tenure = tenure;
    l.emi = emi;
    l.status = "Pending";

    loans[loanCount++] = l;
    saveLoans();
    cout << "Loan Applied Successfully! Loan ID: " << l.loanID << endl;
    cout << "Monthly EMI: $" << l.emi << endl;
}

void viewLoan() {
    loadLoans();
    cout << "Enter Loan ID: ";
    int id = getValidInt();

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].loanID == id) {
            cout << "\nLoan ID: " << loans[i].loanID;
            cout << "\nCustomer ID: " << loans[i].customerID;
            cout << "\nType: " << loans[i].loanType;
            cout << "\nAmount: $" << loans[i].amount;
            cout << "\nInterest Rate: " << loans[i].interestRate << "%";
            cout << "\nTenure: " << loans[i].tenure << " months";
            cout << "\nEMI: $" << loans[i].emi;
            cout << "\nStatus: " << loans[i].status << endl;
            return;
        }
    }
    cout << "Loan not found!\n";
}

void approveLoan() {
    loadLoans();
    cout << "Enter Loan ID: ";
    int id = getValidInt();

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].loanID == id) {
            cout << "1. Approve\n2. Reject\nChoice: ";
            int c = getValidInt();
            loans[i].status = (c == 1) ? "Approved" : "Rejected";
            saveLoans();
            cout << "Loan status updated!\n";
            return;
        }
    }
    cout << "Loan not found!\n";
}

void payEMI() {
    loadLoans();
    cout << "Enter Loan ID: ";
    int id = getValidInt();

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].loanID == id && loans[i].status == "Approved") {
            cout << "EMI Amount: $" << loans[i].emi << endl;
            cout << "Remaining Tenure: " << loans[i].tenure << " months\n";

            loans[i].tenure--;
            if (loans[i].tenure <= 0) {
                loans[i].status = "Closed";
                cout << "Congratulations! Loan fully paid!\n";
            }
            saveLoans();
            cout << "EMI Paid Successfully!\n";
            return;
        }
    }
    cout << "Loan not eligible for EMI payment!\n";
}

void eligibilityCheck() {
    cout << "\n==================== Loan Eligibility Rules ==================\n";
    cout << "1. Monthly income must be at least 15,000\n";
    cout << "2. Loan amount must not exceed 20 times monthly income\n";
    cout << "3. EMI must be within allowed percentage of income:\n";
    cout << "   - Personal Loan: 40%\n";
    cout << "   - Home Loan: 50%\n";
    cout << "   - Vehicle Loan: 45%\n";
    cout << "   - Student Loan: 30%\n";
    cout << "   - Business Loan: 50%\n";
    cout << "4. Loan tenure must be between 6 and 360 months\n";
    cout << "===============================================================\n\n";

    double monthlyIncome, loanAmount, interestRate;
    int tenure;
    string loanType;

    cout << "\n--- LOAN ELIGIBILITY CHECK ---\n";

    cout << "Enter Monthly Income: $";
    monthlyIncome = getValidDouble();

    if (monthlyIncome < 15000) {
        cout << "Not eligible: Income too low.\n";
        return;
    }

    cout << "Loan Types:\n";
    cout << "1. Personal\n2. Home\n3. Vehicle\n4. Student\n5. Business\n";
    int ch;
    cout << "Enter choice (1-5): ";
    ch = getValidInt();

    switch (ch) {
    case 1: loanType = "Personal"; break;
    case 2: loanType = "Home"; break;
    case 3: loanType = "Vehicle"; break;
    case 4: loanType = "Student"; break;
    case 5: loanType = "Business"; break;
    default:
        cout << "Invalid choice!\n";
        return;
    }

    cout << "Enter Loan Amount: $";
    loanAmount = getValidDouble();

    if (loanAmount > monthlyIncome * 20) {
        cout << "Not eligible: Loan amount exceeds limit.\n";
        return;
    }

    cout << "Enter Interest Rate (%): ";
    interestRate = getValidDouble();

    cout << "Enter Tenure (Months): ";
    tenure = getValidInt();

    if (tenure < 6 || tenure > 360) {
        cout << "Not eligible: Invalid tenure.\n";
        return;
    }

    double emi = calculateEMI(loanAmount, interestRate, tenure);

    double maxEmi;
    if (loanType == "Personal")
        maxEmi = monthlyIncome * 0.40;
    else if (loanType == "Home")
        maxEmi = monthlyIncome * 0.50;
    else if (loanType == "Vehicle")
        maxEmi = monthlyIncome * 0.45;
    else if (loanType == "Student")
        maxEmi = monthlyIncome * 0.30;
    else if (loanType == "Business")
        maxEmi = monthlyIncome * 0.50;

    cout << "Calculated EMI: $" << emi << endl;
    if (emi <= maxEmi)
        cout << "Eligible for loan.\n";
    else
        cout << "Not eligible: EMI exceeds repayment capacity.\n";
}

void listLoans() {
    loadLoans();
    if (loanCount == 0) {
        cout << "No loans found!\n";
        return;
    }

    cout << "\n===== ALL LOANS =====\n";
    for (int i = 0; i < loanCount; i++) {
        cout << loans[i].loanID << " | "
            << loans[i].customerID << " | "
            << loans[i].loanType << " | $"
            << loans[i].amount << " | "
            << loans[i].status << endl;
    }
}

void loanMenu() {
    int choice;
    do {
        cout << "\n===== LOAN & CREDIT SERVICES =====\n";
        cout << "1. Apply for Loan\n";
        cout << "2. View Loan Details\n";
        cout << "3. Approve/Reject Loan (Admin Only)\n";
        cout << "4. Pay EMI\n";
        cout << "5. Loan Eligibility Check\n";
        cout << "6. List All Loans\n";
        cout << "7. Back to Main Menu\n";
        cout << "Enter choice: ";
        choice = getValidInt();
        clearInputBuffer();

        switch (choice) {
        case 1: applyLoan(); break;
        case 2: viewLoan(); break;
        case 3:
            if (!authenticateAdmin()) {
                cout << "Access denied! Admin privileges required.\n";
                break;
            }
            approveLoan();
            break;
        case 4: payEMI(); break;
        case 5: eligibilityCheck(); break;
        case 6:
            if (!authenticateAdmin()) {
                cout << "Access denied! Admin privileges required.\n";
                break;
            }
            listLoans();
            break;
        case 7: break;
        default: cout << "Invalid choice!\n";
        }
    } while (choice != 7);
}

// USER SETTINGS FUNCTIONS

void viewAllProfiles() {
    if (user_count == 0) {
        cout << "\n No users registered yet!" << endl;
        return;
    }
    cout << "\n ===== ALL USER PROFILES =====" << endl;
    cout << " Total Users: " << user_count << endl;
    cout << " ==============================\n" << endl;
    for (int i = 0; i < user_count; i++) {
        cout << " USER #" << (i + 1) << endl;
        cout << " ---------" << endl;
        cout << " ID: " << users[i].userID << endl;
        cout << " Name: " << users[i].username << endl;
        cout << " Email: " << users[i].email << endl;
        cout << " Phone: " << users[i].phone << endl;
        cout << " Security Question: " << users[i].securityQuestion << endl;
        cout << " User Type: " << users[i].userType << endl;
        cout << " ---------\n" << endl;
    }
}

void updateProfile() {
    clearInputBuffer();
    string username;
    cout << "\n ===== UPDATE PROFILE =====" << endl;
    cout << " Enter your username: ";
    getline(cin, username);
    username = trimSpaces(toLowerCase(username));
    bool found = false;
    for (int i = 0; i < user_count; i++) {
        if (toLowerCase(users[i].username) == username) {
            found = true;
            cout << " Enter your password to verify: ";
            string verifyPass = getHiddenPassword();
            if (verifyPass.empty()) {
                cout << " Update cancelled." << endl;
                return;
            }
            if (verifyPass == users[i].password) {
                cout << "\n What would you like to update?" << endl;
                cout << " 1. Email Address" << endl;
                cout << " 2. Phone Number" << endl;
                cout << " 0. Cancel" << endl;
                cout << " Enter choice: ";
                int choice = getValidInt();
                clearInputBuffer();
                if (choice == 0) {
                    cout << " Update cancelled." << endl;
                    return;
                }
                else if (choice == 1) {
                    cout << " Current Email: " << users[i].email << endl;
                    string newEmail;
                    int attempts = 0;
                    while (attempts < 3) {
                        cout << " Enter new Email (or 'cancel' to stop): ";
                        getline(cin, newEmail);
                        newEmail = trimSpaces(newEmail);
                        if (toLowerCase(newEmail) == "cancel") {
                            cout << " Update cancelled." << endl;
                            return;
                        }
                        if (!isValidEmail(newEmail)) {
                            cout << " Invalid email!" << endl;
                            attempts++;
                            continue;
                        }
                        if (toLowerCase(newEmail) == toLowerCase(users[i].email)) {
                            cout << " New email cannot be same as old email!" << endl;
                            attempts++;
                            continue;
                        }
                        users[i].email = toLowerCase(newEmail);
                        cout << "\n Email updated successfully!" << endl;
                        saveUsersToFile();
                        break;
                    }
                    if (attempts >= 3) {
                        cout << " Too many attempts. Returning to menu." << endl;
                    }
                }
                else if (choice == 2) {
                    cout << " Current Phone: " << users[i].phone << endl;
                    string newPhone;
                    int attempts = 0;
                    while (attempts < 3) {
                        cout << " Enter new Phone (11 digits or 'cancel'): ";
                        getline(cin, newPhone);
                        newPhone = trimSpaces(newPhone);
                        if (toLowerCase(newPhone) == "cancel") {
                            cout << " Update cancelled." << endl;
                            return;
                        }
                        if (!isValidPhoneNumber(newPhone)) {
                            cout << " Invalid phone! Must be exactly 11 digits." << endl;
                            attempts++;
                            continue;
                        }
                        if (newPhone == users[i].phone) {
                            cout << " New phone cannot be same as old phone!" << endl;
                            attempts++;
                            continue;
                        }
                        users[i].phone = newPhone;
                        cout << "\n Phone number updated successfully!" << endl;
                        saveUsersToFile();
                        break;
                    }
                    if (attempts >= 3) {
                        cout << " Too many attempts. Returning to menu." << endl;
                    }
                }
                else {
                    cout << " Invalid choice!" << endl;
                }
            }
            else {
                cout << "\n Incorrect password! Access denied." << endl;
            }
            break;
        }
    }
    if (!found) {
        cout << "\n User not found!" << endl;
    }
}

void changePassword() {
    clearInputBuffer();
    string username;
    cout << "\n ===== CHANGE PASSWORD =====" << endl;
    cout << " Enter your username: ";
    getline(cin, username);
    username = trimSpaces(toLowerCase(username));
    bool found = false;
    for (int i = 0; i < user_count; i++) {
        if (toLowerCase(users[i].username) == username) {
            found = true;
            cout << " Enter old password: ";
            string oldPass = getHiddenPassword();
            if (oldPass.empty()) {
                cout << " Password change cancelled." << endl;
                return;
            }
            if (oldPass == users[i].password) {
                string newPass, confirmPass;
                int attempts = 0;
                while (attempts < 3) {
                    cout << " Enter new password (min 6 characters): ";
                    newPass = getHiddenPassword();
                    if (newPass.empty()) {
                        cout << " Password change cancelled." << endl;
                        return;
                    }
                    if (!isValidPassword(newPass)) {
                        cout << " Password must be at least 6 characters!" << endl;
                        attempts++;
                        continue;
                    }
                    if (newPass == users[i].password) {
                        cout << " New password cannot be same as old password!" << endl;
                        attempts++;
                        continue;
                    }
                    cout << " Confirm new password: ";
                    confirmPass = getHiddenPassword();
                    if (confirmPass.empty()) {
                        cout << " Password change cancelled." << endl;
                        return;
                    }
                    if (newPass == confirmPass) {
                        users[i].password = newPass;
                        cout << "\n Password changed successfully!" << endl;
                        saveUsersToFile();
                        return;
                    }
                    else {
                        cout << "\n Passwords don't match! Try again." << endl;
                        attempts++;
                    }
                }
                if (attempts >= 3) {
                    cout << " Too many attempts. Returning to menu." << endl;
                }
            }
            else {
                cout << "\n Incorrect old password!" << endl;
            }
            break;
        }
    }
    if (!found) {
        cout << "\n User not found!" << endl;
    }
}

void setSecurityQuestions() {
    clearInputBuffer();
    string username;
    cout << "\n ===== SET SECURITY QUESTIONS =====" << endl;
    cout << " Enter your username: ";
    getline(cin, username);
    username = trimSpaces(toLowerCase(username));
    bool found = false;
    for (int i = 0; i < user_count; i++) {
        if (toLowerCase(users[i].username) == username) {
            found = true;
            cout << " Enter your password to verify: ";
            string verifyPass = getHiddenPassword();
            if (verifyPass.empty()) {
                cout << " Operation cancelled." << endl;
                return;
            }
            if (verifyPass == users[i].password) {
                cout << "\n Current Security Question: " << users[i].securityQuestion << endl;
                cout << "\n Select a security question:" << endl;
                cout << " 1. What is your mother's maiden name?" << endl;
                cout << " 2. What was your first pet's name?" << endl;
                cout << " 3. What city were you born in?" << endl;
                cout << " 0. Cancel" << endl;
                cout << " Enter choice: ";
                int choice = getValidInt();
                clearInputBuffer();
                if (choice == 0) {
                    cout << " Operation cancelled." << endl;
                    return;
                }
                if (choice < 1 || choice > 3) {
                    cout << " Invalid choice!" << endl;
                    return;
                }
                switch (choice) {
                case 1:
                    users[i].securityQuestion = "What is your mother's maiden name?";
                    break;
                case 2:
                    users[i].securityQuestion = "What was your first pet's name?";
                    break;
                case 3:
                    users[i].securityQuestion = "What city were you born in?";
                    break;
                }
                string answer;
                int attempts = 0;
                while (attempts < 3) {
                    cout << " Enter your answer: ";
                    getline(cin, answer);
                    answer = trimSpaces(answer);
                    if (answer.empty()) {
                        cout << " Answer cannot be empty!" << endl;
                        attempts++;
                        continue;
                    }
                    if (answer.length() < 2) {
                        cout << " Answer must be at least 2 characters!" << endl;
                        attempts++;
                        continue;
                    }
                    users[i].securityAnswer = toLowerCase(answer);
                    cout << "\n Security question set successfully!" << endl;
                    saveUsersToFile();
                    break;
                }
                if (attempts >= 3) {
                    cout << " Too many attempts. Returning to menu." << endl;
                }
            }
            else {
                cout << "\n Incorrect password! Access denied." << endl;
            }
            break;
        }
    }
    if (!found) {
        cout << "\n User not found!" << endl;
    }
}

void forgotPassword() {
    clearInputBuffer();
    string username;
    cout << "\n ===== FORGOT PASSWORD =====" << endl;
    cout << " Enter your username: ";
    getline(cin, username);
    username = trimSpaces(toLowerCase(username));
    bool found = false;
    for (int i = 0; i < user_count; i++) {
        if (toLowerCase(users[i].username) == username) {
            found = true;
            cout << "\n Security Question: " << users[i].securityQuestion << endl;
            string answer;
            int attempts = 0;
            while (attempts < 3) {
                cout << " Enter answer (or 'cancel' to stop): ";
                getline(cin, answer);
                answer = trimSpaces(toLowerCase(answer));
                if (answer == "cancel") {
                    cout << " Password reset cancelled." << endl;
                    return;
                }
                if (answer == users[i].securityAnswer) {
                    string newPass, confirmPass;
                    int passAttempts = 0;
                    while (passAttempts < 3) {
                        cout << " Enter new password (min 6 characters): ";
                        newPass = getHiddenPassword();
                        if (newPass.empty()) {
                            cout << " Password reset cancelled." << endl;
                            return;
                        }
                        if (!isValidPassword(newPass)) {
                            cout << " Password must be at least 6 characters!" << endl;
                            passAttempts++;
                            continue;
                        }
                        if (newPass == users[i].password) {
                            cout << " New password cannot be same as old password!" << endl;
                            passAttempts++;
                            continue;
                        }
                        cout << " Confirm new password: ";
                        confirmPass = getHiddenPassword();
                        if (confirmPass.empty()) {
                            cout << " Password reset cancelled." << endl;
                            return;
                        }
                        if (newPass == confirmPass) {
                            users[i].password = newPass;
                            cout << "\n Password reset successfully!" << endl;
                            saveUsersToFile();
                            return;
                        }
                        else {
                            cout << "\n Passwords don't match! Try again." << endl;
                            passAttempts++;
                        }
                    }
                    if (passAttempts >= 3) {
                        cout << " Too many attempts. Returning to menu." << endl;
                        return;
                    }
                }
                else {
                    cout << "\n Incorrect answer!" << endl;
                    attempts++;
                }
            }
            if (attempts >= 3) {
                cout << " Too many failed attempts. Access blocked." << endl;
            }
            break;
        }
    }
    if (!found) {
        cout << "\n User not found!" << endl;
    }
}

void createNewUser() {
    if (user_count >= MAX_USERS) {
        cout << " ERROR: Maximum user limit reached!" << endl;
        return;
    }
    clearInputBuffer();
    UserSetting newUser;
    cout << "\n ===== CREATE NEW USER =====" << endl;
    cout << " (Enter 'cancel' at any time to stop)\n" << endl;

    string idStr;
    int attempts = 0;
    while (attempts < 3) {
        cout << " Enter User ID (numbers only): ";
        getline(cin, idStr);
        idStr = trimSpaces(idStr);
        if (toLowerCase(idStr) == "cancel") {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (!isAllDigits(idStr)) {
            cout << " User ID must contain only digits!" << endl;
            attempts++;
            continue;
        }
        try {
            int idNum = safeStoi(idStr);
            bool idExists = false;
            for (int i = 0; i < user_count; i++) {
                if (users[i].userID == idNum) {
                    cout << " User ID already exists!" << endl;
                    idExists = true;
                    break;
                }
            }
            if (!idExists) {
                newUser.userID = idNum;
                break;
            }
            else {
                attempts++;
            }
        }
        catch (...) {
            cout << " Invalid number format!" << endl;
            attempts++;
        }
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    attempts = 0;
    while (attempts < 3) {
        cout << " Enter Username (Real name, alphabets only): ";
        getline(cin, newUser.username);
        newUser.username = trimSpaces(newUser.username);
        if (toLowerCase(newUser.username) == "cancel") {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (!isValidName(newUser.username)) {
            cout << " Invalid name! Must contain only alphabets and spaces." << endl;
            attempts++;
            continue;
        }
        bool usernameExists = false;
        for (int i = 0; i < user_count; i++) {
            if (toLowerCase(users[i].username) == toLowerCase(newUser.username)) {
                cout << " Username already exists!" << endl;
                usernameExists = true;
                break;
            }
        }
        if (!usernameExists) {
            break;
        }
        else {
            attempts++;
        }
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    attempts = 0;
    while (attempts < 3) {
        cout << " Enter Password (min 6 characters, press ESC to cancel): ";
        newUser.password = getHiddenPassword();
        if (newUser.password.empty()) {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (!isValidPassword(newUser.password)) {
            cout << " Password must be at least 6 characters!" << endl;
            attempts++;
            continue;
        }
        break;
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    attempts = 0;
    while (attempts < 3) {
        cout << " Enter Email: ";
        getline(cin, newUser.email);
        newUser.email = trimSpaces(newUser.email);
        if (toLowerCase(newUser.email) == "cancel") {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (!isValidEmail(newUser.email)) {
            cout << " Invalid email!" << endl;
            attempts++;
            continue;
        }
        bool emailExists = false;
        for (int i = 0; i < user_count; i++) {
            if (toLowerCase(users[i].email) == toLowerCase(newUser.email)) {
                cout << " Email already registered!" << endl;
                emailExists = true;
                break;
            }
        }
        if (!emailExists) {
            break;
        }
        else {
            attempts++;
        }
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    attempts = 0;
    while (attempts < 3) {
        cout << " Enter Phone (11 digits): ";
        getline(cin, newUser.phone);
        newUser.phone = trimSpaces(newUser.phone);
        if (toLowerCase(newUser.phone) == "cancel") {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (!isValidPhoneNumber(newUser.phone)) {
            cout << " Invalid phone! Must be exactly 11 digits." << endl;
            attempts++;
            continue;
        }
        bool phoneExists = false;
        for (int i = 0; i < user_count; i++) {
            if (users[i].phone == newUser.phone) {
                cout << " Phone number already registered!" << endl;
                phoneExists = true;
                break;
            }
        }
        if (!phoneExists) {
            break;
        }
        else {
            attempts++;
        }
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    cout << "\n Select User Type:" << endl;
    cout << " 1. Admin" << endl;
    cout << " 2. Employee" << endl;
    cout << " 3. Customer" << endl;
    cout << " Enter choice (1-3): ";
    int typeChoice = getValidInt();
    clearInputBuffer();
    switch (typeChoice) {
    case 1: newUser.userType = "admin"; break;
    case 2: newUser.userType = "employee"; break;
    case 3: newUser.userType = "customer"; break;
    default:
        cout << " Invalid choice! Defaulting to Customer." << endl;
        newUser.userType = "customer";
    }

    newUser.securityQuestion = "What is your mother's maiden name?";
    cout << "\n Security Question: " << newUser.securityQuestion << endl;
    attempts = 0;
    while (attempts < 3) {
        cout << " Enter Answer: ";
        getline(cin, newUser.securityAnswer);
        newUser.securityAnswer = trimSpaces(toLowerCase(newUser.securityAnswer));
        if (newUser.securityAnswer == "cancel") {
            cout << " User creation cancelled." << endl;
            return;
        }
        if (newUser.securityAnswer.empty()) {
            cout << " Answer cannot be empty!" << endl;
            attempts++;
            continue;
        }
        break;
    }
    if (attempts >= 3) {
        cout << " Too many attempts. Returning to menu." << endl;
        return;
    }

    users[user_count] = newUser;
    user_count++;
    cout << "\n User created successfully!" << endl;
    saveUsersToFile();
}

void settingMenu() {
    static bool loaded = false;
    if (!loaded) {
        loadUsersFromFile();
        loaded = true;
    }
    int choice;
    do {
        cout << "\n========== USER SETTINGS MENU ==========" << endl;
        cout << "\n1: View All Profiles" << endl;
        cout << "2: Update Profile (Email/Phone)" << endl;
        cout << "3: Change Password" << endl;
        cout << "4: Set Security Questions" << endl;
        cout << "5: Forgot Password (Reset)" << endl;
        cout << "6: Create New User" << endl;
        cout << "0: Back To Main Menu" << endl << endl;
        cout << "Enter Your Choice: ";
        choice = getValidInt();
        clearInputBuffer();
        switch (choice) {
        case 0: cout << "\nReturning to Main Menu.....\n"; break;
        case 1: viewAllProfiles(); break;
        case 2: updateProfile(); break;
        case 3: changePassword(); break;
        case 4: setSecurityQuestions(); break;
        case 5: forgotPassword(); break;
        case 6: createNewUser(); break;
        default: cout << "Invalid Input! Please choose 0-6." << endl; break;
        }
    } while (choice != 0);
}

// REPORTS MENU

void reportMenu() {
    cout << "\n===============================================" << endl;
    cout << "          REPORTS & ANALYTICS MENU" << endl;
    cout << "===============================================\n" << endl;
    cout << " ACCESS RESTRICTED" << endl;
    cout << "This section requires ADMINISTRATOR privileges.\n" << endl;

    if (!authenticateAdmin()) {
        cout << "\nAccess denied! Returning to main menu.\n";
        return;
    }

    int choice;
    do {
        cout << "\n========== REPORTS & ANALYTICS MENU ==========" << endl;
        cout << "\n1: Daily Transaction Report.";
        cout << "\n2: Monthly Transaction Summary.";
        cout << "\n3: Customer-wise Account Report.";
        cout << "\n4: Loan Status Report.";
        cout << "\n5: Bank Revenue Analysis (Interest income).";
        cout << "\n6: Suspicious Activity Report (Fraud detection).";
        cout << "\n7: Export Reports to File (CSV/TXT).";
        cout << "\n8: Back To Main Menu." << endl << endl;

        cout << "Enter choice: ";
        choice = getValidInt();
        clearInputBuffer();

        switch (choice) {
        case 1: {
            cout << "\n--- Daily Transaction Report ---\n";
            if (txn_count == 0) {
                cout << "No transactions found.\n";
                break;
            }

            cout << "Date: " << currentDateTime() << endl;
            cout << "Total Transactions: " << txn_count << endl;

            int daily_count = 0;
            double daily_total = 0;
            for (int i = 0; i < txn_count; i++) {
                daily_count++;
                daily_total += txnArray[i].amount;
            }

            cout << "Daily Total Amount: $" << daily_total << endl;
            cout << "\nRecent Transactions:\n";
            int count = 0;
            for (int i = txn_count - 1; i >= 0 && count < 10; i--) {
                cout << txnArray[i].datetime << " | " << txnArray[i].acc_no << " | "
                    << txnArray[i].type << " | $" << txnArray[i].amount << endl;
                count++;
            }
            break;
        }
        case 2: {
            cout << "\n--- Monthly Transaction Summary ---\n";
            if (txn_count == 0) {
                cout << "No transactions found.\n";
                break;
            }

            cout << "Total Transactions: " << txn_count << endl;

            double total_deposits = 0;
            double total_withdrawals = 0;
            double total_transfers = 0;

            for (int i = 0; i < txn_count; i++) {
                if (txnArray[i].type == "Deposit") total_deposits += txnArray[i].amount;
                else if (txnArray[i].type == "Withdraw") total_withdrawals += txnArray[i].amount;
                else if (txnArray[i].type.find("Transfer") != string::npos) total_transfers += txnArray[i].amount;
            }

            cout << "\nMonthly Summary:\n";
            cout << "Total Deposits: $" << total_deposits << endl;
            cout << "Total Withdrawals: $" << total_withdrawals << endl;
            cout << "Total Transfers: $" << total_transfers << endl;
            cout << "Net Flow: $" << (total_deposits - total_withdrawals) << endl;
            break;
        }
        case 3: {
            cout << "\n--- Customer-wise Account Report ---\n";
            if (cst_count == 0) {
                cout << "No customers found.\n";
                break;
            }

            cout << "\nTotal Customers: " << cst_count << endl;
            cout << "\nCustomer Account Summary:\n";
            cout << "========================================\n";

            for (int i = 0; i < cst_count; i++) {
                cout << "\nCustomer: " << cst[i].name << " (ID: " << cst[i].cst_ID << ")" << endl;
                cout << "KYC Status: " << cst[i].KYC_status << endl;
                cout << "Total Accounts: " << cst[i].acc_count << endl;

                double customer_balance = 0;
                int active_accounts = 0;
                for (int j = 0; j < acc_count; j++) {
                    if (acc[j].cst_ID == cst[i].cst_ID && acc[j].status == "Active") {
                        customer_balance += acc[j].balance;
                        active_accounts++;
                    }
                }

                cout << "Active Accounts: " << active_accounts << endl;
                cout << "Total Balance: $" << customer_balance << endl;
                cout << "----------------------------------------\n";
            }
            break;
        }
        case 4: {
            cout << "\n--- Loan Status Report ---\n";
            loadLoans();

            if (loanCount == 0) {
                cout << "No loans found.\n";
                break;
            }

            cout << "\nTotal Loans: " << loanCount << endl;

            int pending = 0, approved = 0, rejected = 0, closed = 0;
            double total_loan_amount = 0;
            double total_interest = 0;

            for (int i = 0; i < loanCount; i++) {
                total_loan_amount += loans[i].amount;
                total_interest += loans[i].amount * loans[i].interestRate / 100 * loans[i].tenure / 12;

                if (loans[i].status == "Pending") pending++;
                else if (loans[i].status == "Approved") approved++;
                else if (loans[i].status == "Rejected") rejected++;
                else if (loans[i].status == "Closed") closed++;
            }

            cout << "\nLoan Status Breakdown:\n";
            cout << "Pending: " << pending << endl;
            cout << "Approved: " << approved << endl;
            cout << "Rejected: " << rejected << endl;
            cout << "Closed: " << closed << endl;
            cout << "\nFinancial Summary:\n";
            cout << "Total Loan Amount: $" << total_loan_amount << endl;
            cout << "Estimated Interest Revenue: $" << total_interest << endl;
            break;
        }
        case 5: {
            cout << "\n--- Bank Revenue Analysis ---\n";

            double fd_interest = 0;
            double rd_interest = 0;
            double total_balance = 0;

            for (int i = 0; i < acc_count; i++) {
                total_balance += acc[i].balance;

                if (acc[i].acc_type == "Fixed Deposit" && acc[i].status == "Active") {
                    fd_interest += acc[i].balance * acc[i].int_rate / 100;
                }
                else if (acc[i].acc_type == "Recurring Deposit" && acc[i].status == "Active") {
                    rd_interest += acc[i].balance * acc[i].int_rate / 100;
                }
            }

            cout << "\nRevenue Analysis:\n";
            cout << "Total Bank Deposits: $" << total_balance << endl;
            cout << "Fixed Deposit Interest Revenue: $" << fd_interest << " per year" << endl;
            cout << "Recurring Deposit Interest Revenue: $" << rd_interest << " per year" << endl;
            cout << "Total Estimated Interest Revenue: $" << (fd_interest + rd_interest) << " per year" << endl;
            break;
        }
        case 6: {
            cout << "\n--- Suspicious Activity Report ---\n";

            cout << "\nSuspicious Activities Detected:\n";
            cout << "================================\n";

            bool suspicious_found = false;

            for (int i = 0; i < txn_count; i++) {
                if (txnArray[i].type == "Withdraw" && txnArray[i].amount > 10000) {
                    cout << "\n Large Withdrawal Detected:\n";
                    cout << "Account: " << txnArray[i].acc_no << endl;
                    cout << "Amount: $" << txnArray[i].amount << endl;
                    cout << "Date/Time: " << txnArray[i].datetime << endl;
                    suspicious_found = true;
                }
            }

            if (!suspicious_found) {
                cout << "No suspicious activities detected.\n";
                cout << "All transactions appear normal.\n";
            }
            break;
        }
        case 7: {
            cout << "\n--- Export Reports ---\n";

            ofstream outFile("customer_report.txt");
            if (outFile) {
                outFile << "CUSTOMER REPORT\n";
                outFile << "Generated: " << currentDateTime() << "\n\n";
                outFile << "Total Customers: " << cst_count << "\n\n";

                for (int i = 0; i < cst_count; i++) {
                    outFile << "Customer ID: " << cst[i].cst_ID << "\n";
                    outFile << "Name: " << cst[i].name << "\n";
                    outFile << "Phone: " << cst[i].ph_no << "\n";
                    outFile << "Email: " << cst[i].e_mail << "\n";
                    outFile << "KYC Status: " << cst[i].KYC_status << "\n";
                    outFile << "Accounts: " << cst[i].acc_count << "\n";
                    outFile << "--------------------------------\n";
                }
                outFile.close();
                cout << "Customer report exported to 'customer_report.txt'\n";
            }

            ofstream txnFile("transaction_report.txt");
            if (txnFile) {
                txnFile << "TRANSACTION REPORT\n";
                txnFile << "Generated: " << currentDateTime() << "\n\n";
                txnFile << "Total Transactions: " << txn_count << "\n\n";

                for (int i = 0; i < txn_count; i++) {
                    txnFile << txnArray[i].datetime << " | "
                        << txnArray[i].acc_no << " | "
                        << txnArray[i].type << " | $"
                        << txnArray[i].amount << " | Balance: $"
                        << txnArray[i].balance_after << "\n";
                }
                txnFile.close();
                cout << "Transaction report exported to 'transaction_report.txt'\n";
            }

            cout << "\nAll reports exported successfully!\n";
            break;
        }
        case 8:
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 8);
}

// ADMIN MENU

void adminMenu() {
    cout << "\n===============================================" << endl;
    cout << "        ADMIN & SECURITY PANEL MENU" << endl;
    cout << "===============================================\n" << endl;
    cout << " ACCESS RESTRICTED" << endl;
    cout << "This section requires ADMINISTRATOR privileges.\n" << endl;

    if (!authenticateAdmin()) {
        cout << "\nAccess denied! Returning to main menu.\n";
        return;
    }

    int choice;
    do {
        cout << "\n========== ADMIN & SECURITY PANEL MENU ==========" << endl;
        cout << "\n1: Create New System User (Employee Login).";
        cout << "\n2: View All Users.";
        cout << "\n3: Reset User Password.";
        cout << "\n4: Remove User Access.";
        cout << "\n5: Backup Database / Files.";
        cout << "\n6: Logs (Login Logs / Error Logs / Transaction Logs).";
        cout << "\n7: System Settings (Interest Rates, Limits).";
        cout << "\n8: Back To Main Menu." << endl << endl;

        cout << "Enter choice: ";
        choice = getValidInt();
        clearInputBuffer();

        switch (choice) {
        case 1: {
            cout << "\n--- Create New System User ---\n";
            createNewUser();
            break;
        }
        case 2: {
            cout << "\n--- View All Users ---\n";
            viewAllProfiles();
            break;
        }
        case 3: {
            cout << "\n--- Reset User Password ---\n";
            clearInputBuffer();
            string username;
            cout << "Enter username to reset password: ";
            getline(cin, username);
            username = trimSpaces(toLowerCase(username));

            bool found = false;
            for (int i = 0; i < user_count; i++) {
                if (toLowerCase(users[i].username) == username) {
                    found = true;
                    cout << "Resetting password for: " << users[i].username << endl;
                    cout << "Current user type: " << users[i].userType << endl;

                    string newPassword;
                    int attempts = 0;
                    while (attempts < 3) {
                        cout << "Enter new password (min 6 chars, ESC to cancel): ";
                        newPassword = getHiddenPassword();

                        if (newPassword.empty()) {
                            cout << "Password reset cancelled.\n";
                            return;
                        }

                        if (!isValidPassword(newPassword)) {
                            cout << "Password must be at least 6 characters!\n";
                            attempts++;
                            continue;
                        }

                        users[i].password = newPassword;
                        saveUsersToFile();
                        cout << "\nPassword reset successfully for user: " << users[i].username << endl;
                        break;
                    }
                    if (attempts >= 3) {
                        cout << "Too many attempts. Operation cancelled.\n";
                    }
                    break;
                }
            }
            if (!found) {
                cout << "User not found!\n";
            }
            break;
        }
        case 4: {
            cout << "\n--- Remove User Access ---\n";
            clearInputBuffer();
            string username;
            cout << "Enter username to remove access: ";
            getline(cin, username);
            username = trimSpaces(toLowerCase(username));

            bool found = false;
            for (int i = 0; i < user_count; i++) {
                if (toLowerCase(users[i].username) == username) {
                    found = true;
                    cout << "\nUser Details:\n";
                    cout << "Username: " << users[i].username << endl;
                    cout << "User Type: " << users[i].userType << endl;
                    cout << "Email: " << users[i].email << endl;

                    cout << "\nAre you sure you want to remove access for this user? (y/n): ";
                    char confirm;
                    cin >> confirm;
                    clearInputBuffer();

                    if (confirm == 'y' || confirm == 'Y') {
                        int adminCount = 0;
                        for (int j = 0; j < user_count; j++) {
                            if (users[j].userType == "admin") {
                                adminCount++;
                            }
                        }

                        if (users[i].userType == "admin" && adminCount <= 1) {
                            cout << "Cannot remove the last admin user!\n";
                            break;
                        }

                        for (int j = i; j < user_count - 1; j++) {
                            users[j] = users[j + 1];
                        }
                        user_count--;
                        saveUsersToFile();
                        cout << "User access removed successfully!\n";
                    }
                    else {
                        cout << "Operation cancelled.\n";
                    }
                    break;
                }
            }
            if (!found) {
                cout << "User not found!\n";
            }
            break;
        }
        case 5: {
            cout << "\n--- Backup Database ---\n";
            cout << "Backing up all data files...\n";

            time_t now = time(0);
            tm localTime;
#ifdef _WIN32
            localtime_s(&localTime, &now);
#else
            localtime_r(&now, &localTime);
#endif
            char timestamp[20];
            strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", &localTime);

            string backupFolder = "backup_" + string(timestamp);

#ifdef _WIN32
            system(("mkdir " + backupFolder + " 2>nul").c_str());
            system(("copy customers.txt " + backupFolder + "\\customers_backup.txt >nul 2>&1").c_str());
            system(("copy bank_accounts.txt " + backupFolder + "\\accounts_backup.txt >nul 2>&1").c_str());
            system(("copy transactions.txt " + backupFolder + "\\transactions_backup.txt >nul 2>&1").c_str());
            system(("copy loans.txt " + backupFolder + "\\loans_backup.txt >nul 2>&1").c_str());
            system(("copy user_data.txt " + backupFolder + "\\users_backup.txt >nul 2>&1").c_str());
            system(("copy atm_accounts.txt " + backupFolder + "\\atm_backup.txt >nul 2>&1").c_str());
#else
            system(("mkdir -p " + backupFolder).c_str());
            system(("cp customers.txt " + backupFolder + "/customers_backup.txt 2>/dev/null").c_str());
            system(("cp bank_accounts.txt " + backupFolder + "/accounts_backup.txt 2>/dev/null").c_str());
            system(("cp transactions.txt " + backupFolder + "/transactions_backup.txt 2>/dev/null").c_str());
            system(("cp loans.txt " + backupFolder + "/loans_backup.txt 2>/dev/null").c_str());
            system(("cp user_data.txt " + backupFolder + "/users_backup.txt 2>/dev/null").c_str());
            system(("cp atm_accounts.txt " + backupFolder + "/atm_backup.txt 2>/dev/null").c_str());
#endif

            cout << "Backup completed successfully!\n";
            cout << "Backup saved in folder: " << backupFolder << endl;
            break;
        }
        case 6: {
            cout << "\n--- System Logs ---\n";
            ifstream logFile("system_log.txt");
            if (logFile) {
                cout << "\nSystem Logs:\n";
                cout << "============\n";
                string line;
                while (getline(logFile, line)) {
                    cout << line << endl;
                }
                logFile.close();
            }
            else {
                cout << "No system logs found.\n";
                cout << "Creating sample log entry...\n";

                ofstream newLog("system_log.txt");
                newLog << "System Log - " << currentDateTime() << endl;
                newLog << "Admin accessed system at: " << currentDateTime() << endl;
                newLog << "Total customers: " << cst_count << endl;
                newLog << "Total accounts: " << acc_count << endl;
                newLog << "Total transactions: " << txn_count << endl;
                newLog.close();
                cout << "Sample log created: system_log.txt\n";
            }
            break;
        }
        case 7: {
            cout << "\n--- System Settings ---\n";
            cout << "\nCurrent System Settings:\n";
            cout << "=======================\n";
            cout << "1. Max Customers: " << MAX_CUSTOMERS << endl;
            cout << "2. Max Accounts: " << MAX_ACCOUNTS << endl;
            cout << "3. Max Users: " << MAX_USERS << endl;
            cout << "4. Max Login Attempts: " << MAX_LOGIN_ATTEMPTS << endl;
            cout << "\nNote: These are system constants and cannot be changed at runtime.\n";
            break;
        }
        case 8:
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 8);
}

// HELP MENU

void helpMenu() {
    int choice;
    do {
        cout << "\n========== HELP or ABOUT MENU ==========" << endl;
        cout << "\n1: How To Use The System.";
        cout << "\n2: System Features.";
        cout << "\n3: Developers Details.";
        cout << "\n4: Version Information.";
        cout << "\n5: Back To Main Menu." << endl << endl;

        cout << "Enter choice: ";
        choice = getValidInt();
        clearInputBuffer();

        switch (choice) {
        case 1: {
            cout << "\n--- How To Use The System ---\n";
            cout << "===================================================\n";
            cout << "1. CUSTOMER MANAGEMENT:\n";
            cout << "   - Add new customers with validated information\n";
            cout << "   - Search customers by ID, Name, Phone or CNIC\n";
            cout << "   - Update or delete customer records\n";
            cout << "   - All names are converted to lowercase for consistency\n\n";

            cout << "2. ACCOUNT MANAGEMENT:\n";
            cout << "   - Open accounts for existing customers\n";
            cout << "   - View account details by account number or customer ID\n";
            cout << "   - Close accounts (only if balance is zero)\n";
            cout << "   - Search accounts case-insensitively\n\n";

            cout << "3. TRANSACTIONS:\n";
            cout << "   - Deposit and withdraw money\n";
            cout << "   - Transfer funds between accounts\n";
            cout << "   - View mini statements (5 or 10 transactions)\n";
            cout << "   - ATM simulation for separate ATM accounts\n\n";

            cout << "4. LOAN SERVICES:\n";
            cout << "   - Apply for loans with eligibility checking\n";
            cout << "   - View and manage existing loans\n";
            cout << "   - Pay EMIs for approved loans\n\n";

            cout << "5. REPORTS & ANALYTICS:\n";
            cout << "   - View various reports (Admin only)\n";
            cout << "   - Requires admin password authentication\n";
            cout << "   - Export reports to files\n\n";

            cout << "6. USER SETTINGS:\n";
            cout << "   - Create new users with different access levels\n";
            cout << "   - Update email and phone\n";
            cout << "   - Change passwords with security\n";
            cout << "   - Set security questions for password recovery\n\n";

            cout << "7. ADMIN PANEL:\n";
            cout << "   - Manage system users (Admin only)\n";
            cout << "   - Backup and restore data\n";
            cout << "   - View system logs\n";
            cout << "   - Requires admin password authentication\n\n";

            cout << "8. SECURITY FEATURES:\n";
            cout << "   - Admin authentication for sensitive sections\n";
            cout << "   - 3-attempt limit for password entry\n";
            cout << "   - Hidden password input\n";
            cout << "   - User role-based access control\n";
            cout << "===================================================\n";
            break;
        }
        case 2: {
            cout << "\n--- System Features ---\n";
            cout << "===================================================\n";
            cout << "1. COMPREHENSIVE VALIDATION:\n";
            cout << "   - Input validation for all fields\n";
            cout << "   - Case-insensitive searching\n";
            cout << "   - Duplicate prevention\n";
            cout << "   - Error handling for invalid inputs\n\n";

            cout << "2. DATA PERSISTENCE:\n";
            cout << "   - Automatic saving to text files\n";
            cout << "   - Data loaded on program start\n";
            cout << "   - Multiple data files for organization\n";
            cout << "   - Backup and restore capability\n\n";

            cout << "3. SECURITY FEATURES:\n";
            cout << "   - Password hiding with asterisks\n";
            cout << "   - Security questions for password recovery\n";
            cout << "   - Input attempt limits (3 attempts)\n";
            cout << "   - Case-insensitive login\n";
            cout << "   - Role-based access control\n";
            cout << "   - Admin authentication for sensitive operations\n\n";

            cout << "4. USER-FRIENDLY INTERFACE:\n";
            cout << "   - Clear menu navigation\n";
            cout << "   - Detailed error messages\n";
            cout << "   - Confirmation prompts for critical actions\n";
            cout << "   - Search with partial matching\n";
            cout << "===================================================\n";
            break;
        }
        case 3: {
            cout << "\n--- Developers Details ---\n";
            cout << "===================================================\n";
            cout << "BANK MANAGEMENT SYSTEM\n";
            cout << "Developed for educational purposes\n";
            cout << "Version: 3.0 (Enhanced with Security)\n";
            cout << "\nFEATURES IMPLEMENTED:\n";
            cout << "1. Complete customer management\n";
            cout << "2. Full account management\n";
            cout << "3. Transaction processing\n";
            cout << "4. Loan management system\n";
            cout << "5. User settings with security\n";
            cout << "6. File-based data storage\n";
            cout << "7. Comprehensive validation\n";
            cout << "8. Role-based access control\n";
            cout << "9. Admin authentication system\n";
            cout << "10. Reports with access control\n";
            cout << "===================================================\n";
            break;
        }
        case 4: {
            cout << "\n--- Version Information ---\n";
            cout << "===================================================\n";
            cout << "Bank Management System v3.0\n";
            cout << "Last Updated: 2024\n";
            cout << "\nENHANCEMENTS IN THIS VERSION:\n";
            cout << "1. Case-insensitive searching\n";
            cout << "2. Strict gender validation (male/female/other)\n";
            cout << "3. Strict KYC status validation\n";
            cout << "4. Email validation\n";
            cout << "5. Integrated user settings module\n";
            cout << "6. Password security with hidden input\n";
            cout << "7. All data saved to files\n";
            cout << "8. Input validation improvements\n";
            cout << "9. Admin authentication system\n";
            cout << "10. Role-based access control\n";
            cout << "11. Secure reports module\n";
            cout << "12. Backup system\n";
            cout << "===================================================\n";
            break;
        }
        case 5:
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);
}

// MAIN MENU

void displayMenu() {
    cout << "\n========================================================================" << endl;
    cout << "                      BANK MANAGEMENT SYSTEM v3.0                    " << endl;
    cout << "========================================================================\n" << endl;

    cout << "========== MAIN MENU ==========" << endl;
    cout << "1:  Customer Management." << endl;
    cout << "2:  Account Management." << endl;
    cout << "3:  Transactions." << endl;
    cout << "4:  Loan & Credit Services." << endl;
    cout << "5:  Reports & Analytics." << endl;
    cout << "6:  User Setting." << endl;
    cout << "7:  Admin & Security Panel." << endl;
    cout << "8:  Help or About." << endl;
    cout << "9:  Exit Program." << endl;
    cout << "===============================" << endl;
}

int main() {
    int choice;

    loadFromFile();
    loadAccountsFromFile();
    loadTransactions();
    loadLoans();
    loadATMAccounts();
    loadUsersFromFile();

    cout << "\nWelcome to Bank Management System v3.0!\n";
    cout << "======================================\n";

    do {
        displayMenu();
        cout << "\nEnter Your Choice (1-9): ";
        choice = getValidInt();

        switch (choice) {
        case 1: customerMenu(); break;
        case 2: accountMenu(); break;
        case 3: transactionMenu(); break;
        case 4: loanMenu(); break;
        case 5: reportMenu(); break;
        case 6: settingMenu(); break;
        case 7: adminMenu(); break;
        case 8: helpMenu(); break;
        case 9:
            cout << "\nSaving data...\n";
            saveToFile();
            saveAccountsToFile();
            saveTransactions();
            saveLoans();
            saveATMAccounts();
            saveUsersToFile();
            cout << "Exiting program... Thank you!\n";
            break;
        default:
            cout << "Invalid choice! Please enter 1-9.\n";
            clearInputBuffer();
            break;
        }
    } while (choice != 9);

    return 0;
}
