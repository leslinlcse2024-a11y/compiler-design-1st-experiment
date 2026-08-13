#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Structure definition
struct Table {
    string var;
    int value;
};

// Global variables
Table tbl[20];
int n = 0;

// Function prototypes
void create();
void insert();
void modify();
int search(const string& variable);
void display();

int main() {
    int ch, result;
    string v;

    do {
        cout << "\n--- Symbol Table Menu ---";
        cout << "\n1. Create";
        cout << "\n2. Insert";
        cout << "\n3. Modify";
        cout << "\n4. Search";
        cout << "\n5. Display";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                create();
                break;

            case 2:
                insert();
                break;

            case 3:
                modify();
                break;

            case 4:
                cout << "\nEnter the variable to be searched for: ";
                cin >> v;

                result = search(v);

                if (result == -1) {
                    cout << "\nThe variable does not belong to the table.\n";
                } else {
                    cout << "\nThe location of the variable is " << result + 1 << "\n";
                    cout << "The value of " << tbl[result].var << " is " << tbl[result].value << "\n";
                }
                break;

            case 5:
                display();
                break;

            case 6:
                cout << "\nExiting...\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
    } while (ch != 6);

    return 0;
}

void create() {
    cout << "\nEnter the no. of entries: ";
    cin >> n;

    if (n > 20) {
        cout << "\nMaximum 20 entries are allowed. Setting entries to 20.\n";
        n = 20;
    }

    cout << "\nEnter the variable and the value:\n";

    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "Entry " << i + 1 << ": ";
            cin >> tbl[i].var >> tbl[i].value;

            // Check if the variable starts with an alphabet
            if (isalpha(tbl[i].var[0])) {
                break;
            }

            cout << "Error: The variable should start with an alphabet.\n";
            cout << "Enter a correct variable name.\n";
        }
    }
}

void insert() {
    if (n >= 20) {
        cout << "\nCannot insert. Table is full.\n";
        return;
    }

    while (true) {
        cout << "\nEnter the variable and the value: ";
        cin >> tbl[n].var >> tbl[n].value;

        if (isalpha(tbl[n].var[0])) {
            break;
        }

        cout << "Error: The variable should start with an alphabet.\n";
        cout << "Enter a correct variable name.\n";
    }
    
    n++; // Increment size after successful insertion

    cout << "\nThe table after insertion is:\n";
    display();
}

void modify() {
    string variable;
    int loc;

    cout << "\nEnter the variable to be modified: ";
    cin >> variable;

    loc = search(variable);

    if (loc == -1) {
        cout << "\nThe variable does not belong to the table.\n";
        return;
    }

    cout << "Enter the new value: ";
    cin >> tbl[loc].value;

    cout << "\nThe table after modification is:\n";
    display();
}

int search(const string& variable) {
    for (int i = 0; i < n; i++) {
        if (tbl[i].var == variable) {
            return i; // Return the index of the found variable
        }
    }
    return -1; // -1 indicates the variable was not found
}

void display() {
    if (n == 0) {
        cout << "\nTable is empty.\n";
        return;
    }

    cout << "\nVARIABLE\tVALUE\n";
    cout << "-----------------------\n";

    for (int i = 0; i < n; i++) {
        cout << tbl[i].var << "\t\t" << tbl[i].value << "\n";
    }
}
