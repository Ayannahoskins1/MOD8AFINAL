#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int MAX = 100;

enum Menu {
    ADD = 1,
    VIEW,
    SAVE,
    LOAD,
    EXIT
};

struct Item {
    int id;
    string name;
    double price;
};

void displayMenu();
void addItem(Item items[], int& count);
void viewItems(Item items[], int count);
void saveFile(Item items[], int count);
void loadFile(Item items[], int& count);

int main() {
    Item items[MAX];
    int count = 0;
    int choice;

    loadFile(items, count);

    do {
        displayMenu();
        cin >> choice;

        switch(choice) {
            case ADD:
                addItem(items, count);
                break;

            case VIEW:
                viewItems(items, count);
                break;

            case SAVE:
                saveFile(items, count);
                break;

            case LOAD:
                loadFile(items, count);
                break;

            case EXIT:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while(choice != EXIT);

    return 0;
}

void displayMenu() {
    cout << "\n===== MENU =====\n";
    cout << "1. Add Item\n";
    cout << "2. View Items\n";
    cout << "3. Save to File\n";
    cout << "4. Load from File\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
}

void addItem(Item items[], int& count) {
    if (count >= MAX) {
        cout << "Inventory full!\n";
        return;
    }

    cout << "Enter ID: ";
    cin >> items[count].id;

    cout << "Enter Name: ";
    cin >> items[count].name;

    cout << "Enter Price: ";
    cin >> items[count].price;

    count++;
}

void viewItems(Item items[], int count) {
    if (count == 0) {
        cout << "No items available.\n";
        return;
    }

    cout << "\nID\tName\tPrice\n";
    cout << "----------------------\n";

    for (int i = 0; i < count; i++) {
        cout << items[i].id << "\t"
             << items[i].name << "\t"
             << fixed << setprecision(2)
             << items[i].price << endl;
    }
}

void saveFile(Item items[], int count) {
    ofstream file("data.txt");

    for (int i = 0; i < count; i++) {
        file << items[i].id << " "
             << items[i].name << " "
             << items[i].price << endl;
    }

    file.close();
    cout << "Data saved successfully.\n";
}

void loadFile(Item items[], int& count) {
    ifstream file("data.txt");
    count = 0;

    while (file >> items[count].id >> items[count].name >> items[count].price) {
        count++;
    }

    file.close();
    cout << "Data loaded successfully.\n";
}