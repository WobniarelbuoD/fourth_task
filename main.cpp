#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


//Variables


//Structures
struct menuItemType {
    string menuItem;
    double menuPrice;
};


//Prototype Functions
int getNumber();
bool getData(vector<menuItemType> &menuList);
bool checkRow(string line, menuItemType &item);


//Main
int main() {
    vector<menuItemType> menuList;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if (!getData(menuList)) {
        return 0;
    }

    cout << "Patiekalų skaičius: " << menuList.size() << endl;

    for (int i = 0; i < menuList.size(); i++) {
        cout << menuList[i].menuItem << " "
             << menuList[i].menuPrice << endl;
    }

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
            cout << "Neteisingas failo formatas eiluteje: "
                 << rowNumber << endl;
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

    if (!getline(data, item.menuItem, ',') ||
        !getline(data, priceText)) {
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

int getNumber() {
    int number;

    while (!(cin >> number)) {
        cout << "iveskite skaiciu: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return number;
}

