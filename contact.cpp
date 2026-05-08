#include "contact.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

// ── helpers ────────────────────────────────────────────────────────────────

void printLine() {
    cout << string(60, '-') << endl;
}

void printHeader() {
    cout << endl;
    cout << string(60, '=') << endl;
    cout << "        CONTACT BOOK - Personal Directory v1.0" << endl;
    cout << string(60, '=') << endl;
}

void printContact(const Contact& c) {
    printLine();
    cout << "  ID       : " << c.id << endl;
    cout << "  Name     : " << c.name << endl;
    cout << "  Phone    : " << c.phone << endl;
    cout << "  Email    : " << c.email << endl;
    cout << "  Category : " << c.category << endl;
}

// ── file operations ────────────────────────────────────────────────────────

void saveContacts(const vector<Contact>& contacts) {
    ofstream file("contacts.txt");
    for (const auto& c : contacts) {
        file << c.id << "|"
             << c.name << "|"
             << c.phone << "|"
             << c.email << "|"
             << c.category << "\n";
    }
    file.close();
}

vector<Contact> loadContacts() {
    vector<Contact> contacts;
    ifstream file("contacts.txt");
    if (!file.is_open()) return contacts;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Contact c;

        getline(ss, token, '|'); c.id       = stoi(token);
        getline(ss, token, '|'); c.name     = token;
        getline(ss, token, '|'); c.phone    = token;
        getline(ss, token, '|'); c.email    = token;
        getline(ss, token, '|'); c.category = token;

        contacts.push_back(c);
    }
    file.close();
    return contacts;
}

// ── add contact ────────────────────────────────────────────────────────────

void addContact(vector<Contact>& contacts) {
    Contact c;
    cout << "\n  [ ADD NEW CONTACT ]\n";
    printLine();

    // generate id
    c.id = contacts.empty() ? 1 : contacts.back().id + 1;

    cout << "  Name     : ";
    cin.ignore();
    getline(cin, c.name);

    cout << "  Phone    : ";
    getline(cin, c.phone);

    cout << "  Email    : ";
    getline(cin, c.email);

    cout << "  Category (Friend / Work / Family / Other) : ";
    getline(cin, c.category);

    // default category if invalid
    vector<string> valid = {"Friend", "Work", "Family", "Other"};
    bool found = false;
    for (auto& v : valid)
        if (v == c.category) { found = true; break; }
    if (!found) c.category = "Other";

    contacts.push_back(c);
    saveContacts(contacts);

    cout << "\n  [OK] Contact \"" << c.name << "\" saved!\n";
}

// ── view all ───────────────────────────────────────────────────────────────

void viewAllContacts(const vector<Contact>& contacts) {
    cout << "\n  [ ALL CONTACTS — " << contacts.size() << " total ]\n";
    if (contacts.empty()) {
        printLine();
        cout << "  No contacts found. Add some first!\n";
        printLine();
        return;
    }
    for (const auto& c : contacts)
        printContact(c);
    printLine();
}

// ── search ─────────────────────────────────────────────────────────────────

void searchContact(const vector<Contact>& contacts) {
    cout << "\n  [ SEARCH CONTACT ]\n";
    printLine();
    cout << "  Enter name or phone to search : ";
    cin.ignore();
    string query;
    getline(cin, query);

    // convert query to lowercase
    string q = query;
    transform(q.begin(), q.end(), q.begin(), ::tolower);

    int found = 0;
    for (const auto& c : contacts) {
        string name = c.name;
        string phone = c.phone;
        transform(name.begin(),  name.end(),  name.begin(),  ::tolower);
        transform(phone.begin(), phone.end(), phone.begin(), ::tolower);

        if (name.find(q) != string::npos ||
            phone.find(q) != string::npos) {
            printContact(c);
            found++;
        }
    }

    if (found == 0) {
        printLine();
        cout << "  No contact found matching \"" << query << "\"\n";
    } else {
        cout << "\n  " << found << " result(s) found.\n";
    }
    printLine();
}

// ── delete ─────────────────────────────────────────────────────────────────

void deleteContact(vector<Contact>& contacts) {
    cout << "\n  [ DELETE CONTACT ]\n";
    printLine();
    cout << "  Enter Contact ID to delete : ";
    int id;
    cin >> id;

    auto it = find_if(contacts.begin(), contacts.end(),
                      [id](const Contact& c){ return c.id == id; });

    if (it == contacts.end()) {
        cout << "  [ERROR] No contact with ID " << id << "\n";
        return;
    }

    cout << "  Deleting: " << it->name << endl;
    cout << "  Are you sure? (y/n) : ";
    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        contacts.erase(it);
        saveContacts(contacts);
        cout << "  [OK] Contact deleted.\n";
    } else {
        cout << "  Cancelled.\n";
    }
}

// ── edit ───────────────────────────────────────────────────────────────────

void editContact(vector<Contact>& contacts) {
    cout << "\n  [ EDIT CONTACT ]\n";
    printLine();
    cout << "  Enter Contact ID to edit : ";
    int id;
    cin >> id;
    cin.ignore();

    auto it = find_if(contacts.begin(), contacts.end(),
                      [id](const Contact& c){ return c.id == id; });

    if (it == contacts.end()) {
        cout << "  [ERROR] No contact with ID " << id << "\n";
        return;
    }

    cout << "  Editing: " << it->name << "\n";
    cout << "  (Press Enter to keep current value)\n\n";

    cout << "  Name [" << it->name << "] : ";
    string input;
    getline(cin, input);
    if (!input.empty()) it->name = input;

    cout << "  Phone [" << it->phone << "] : ";
    getline(cin, input);
    if (!input.empty()) it->phone = input;

    cout << "  Email [" << it->email << "] : ";
    getline(cin, input);
    if (!input.empty()) it->email = input;

    cout << "  Category [" << it->category << "] : ";
    getline(cin, input);
    if (!input.empty()) it->category = input;

    saveContacts(contacts);
    cout << "\n  [OK] Contact updated!\n";
}