#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


//Structures
struct menuItemType {
    string menuItem;
    double menuPrice;
};


//Prototype Functions
int getNumber();
int getPositiveNumber();
int getNumberInRange(int min, int max);
bool getData(vector<menuItemType> &menuList);
bool checkRow(string line, menuItemType &item);
void showMenu(const vector<menuItemType> &menuList);
void takeOrder(const vector<menuItemType> &menuList, vector<int> &quantities);
void printCheck(const vector<menuItemType> &menuList, const vector<int> &quantities);


//Main
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<menuItemType> menuList;

    if (!getData(menuList)) {
        return 0;
    }

    vector<int> quantities(menuList.size(), 0);
    takeOrder(menuList, quantities);
    printCheck(menuList, quantities);

    return 0;
}


//Functions
bool getData(vector<menuItemType> &menuList) {
    ifstream file("meniu.txt");

    if (!file.is_open()) {
        cout << "Nepavyko atidaryti meniu failo." << endl;
        return false;
    }

    string line;
    int rowNumber = 1;

    getline(file, line);

    while (getline(file, line)) {
        rowNumber++;
        menuItemType item;

        if (!checkRow(line, item)) {
            cout << "Neteisingas failo formatas eiluteje: " << rowNumber << endl;
            return false;
        }

        menuList.push_back(item);
    }

    file.close();

    if (menuList.empty()) {
        cout << "Meniu nera patiekalu." << endl;
        return false;
    }

    return true;
}

bool checkRow(string line, menuItemType &item) {
    stringstream data(line);
    string priceText;

    if (!getline(data, item.menuItem, ',') || !getline(data, priceText)) {
        return false;
    }

    if (item.menuItem.empty()) {
        return false;
    }

    stringstream priceStream(priceText);

    if (!(priceStream >> item.menuPrice) || item.menuPrice <= 0) {
        return false;
    }

    priceStream >> ws;

    return priceStream.eof();
}

void showMenu(const vector<menuItemType> &menuList) {
    cout << "--- Pusryciu meniu ---" << endl;
    cout << fixed << setprecision(2);

    for (int i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". " << menuList[i].menuItem << " - " << menuList[i].menuPrice << " EUR" << endl;
    }

    cout << "0. Baigti uzsakyma" << endl;
}

void takeOrder(const vector<menuItemType> &menuList, vector<int> &quantities) {
    while (true) {
        showMenu(menuList);
        cout << "\nPasirinkite patiekala: ";
        int choice = getNumberInRange(0, menuList.size());

        if (choice == 0) {
            break;
        }

        cout << "Pasirinkta: " << menuList[choice - 1].menuItem << endl;
        cout << "Iveskite porciju kieki: ";
        int quantity = getPositiveNumber();
        quantities[choice - 1] += quantity;
        cout << "Patiekalas pridetas prie uzsakymo." << endl;
    }
}

void printCheck(const vector<menuItemType> &menuList, const vector<int> &quantities) {
    double subtotal = 0;
    ostringstream receipt;
    receipt << fixed << setprecision(2);
    receipt << "\n========== UZSAKYMO CEKIS ==========" << endl;

    for (int i = 0; i < menuList.size(); i++) {
        if (quantities[i] > 0) {
            double itemTotal = menuList[i].menuPrice * quantities[i];
            subtotal += itemTotal;
            receipt << menuList[i].menuItem << ":" << endl;
            receipt << quantities[i] << " x " << menuList[i].menuPrice << " EUR = " << itemTotal << " EUR" << endl;
            receipt << endl;
        }
    }

    double vat = subtotal * 0.21;
    double total = subtotal + vat;
    receipt << "------------------------------------" << endl;
    receipt << "Tarpine suma: " << subtotal << " EUR" << endl;
    receipt << "PVM (21%): " << vat << " EUR" << endl;
    receipt << "Galutine suma: " << total << " EUR" << endl;
    receipt << "====================================" << endl;
    cout << receipt.str();
    ofstream file("receipt.txt");

    if (!file.is_open()) {
        cout << "Nepavyko issaugoti cekio." << endl;
        return;
    }

    file << receipt.str();
    file.close();

    if (!file) {
        cout << "Nepavyko issaugoti cekio." << endl;
        return;
    }

    cout << "Cekis issaugotas receipt.txt faile." << endl;
}

int getNumber() {
    string line;
    int number;

    while (true) {
        getline(cin, line);
        stringstream data(line);

        if (data >> number) {
            data >> ws;

            if (data.eof()) {
                return number;
            }
        }
        cout << "Iveskite sveikaji skaiciu: ";
    }
}

int getPositiveNumber() {
    int number = getNumber();

    while (number <= 0) {
        cout << "Iveskite skaiciu didesni uz 0: ";
        number = getNumber();
    }

    return number;
}

int getNumberInRange(int min, int max) {
    int number = getNumber();

    while (number < min || number > max) {
        cout << "Iveskite skaiciu nuo " << min << " iki " << max << ": ";
        number = getNumber();
    }

    return number;
}

