#include "contact.h"
#include <iostream>
#include <limits>

using namespace std;

int main() {
    vector<Contact> contacts = loadContacts();

    printHeader();
    cout << "  Contacts loaded: " << contacts.size() << endl;

    int choice = 0;

    while (true) {
        cout << "\n";
        cout << string(60, '=') << endl;
        cout << "  MAIN MENU" << endl;
        cout << string(60, '-') << endl;
        cout << "  1.  View All Contacts" << endl;
        cout << "  2.  Add New Contact" << endl;
        cout << "  3.  Search Contact" << endl;
        cout << "  4.  Edit Contact" << endl;
        cout << "  5.  Delete Contact" << endl;
        cout << "  0.  Exit" << endl;
        cout << string(60, '-') << endl;
        cout << "  Enter choice : ";

        cin >> choice;

        // handle bad input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [ERROR] Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: viewAllContacts(contacts);  break;
            case 2: addContact(contacts);       break;
            case 3: searchContact(contacts);    break;
            case 4: editContact(contacts);      break;
            case 5: deleteContact(contacts);    break;
            case 0:
                cout << "\n  Goodbye! Data saved.\n\n";
                return 0;
            default:
                cout << "  [ERROR] Invalid choice. Try 0-5.\n";
        }
    }

    return 0;
}