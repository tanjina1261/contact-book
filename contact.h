#ifndef CONTACT_H
#define CONTACT_H

#include <string>
#include <vector>

struct Contact {
    int id;
    std::string name;
    std::string phone;
    std::string email;
    std::string category; // Friend, Work, Family, Other
};

// file operations
void saveContacts(const std::vector<Contact>& contacts);
std::vector<Contact> loadContacts();

// contact operations
void addContact(std::vector<Contact>& contacts);
void viewAllContacts(const std::vector<Contact>& contacts);
void searchContact(const std::vector<Contact>& contacts);
void deleteContact(std::vector<Contact>& contacts);
void editContact(std::vector<Contact>& contacts);

// helpers
void printContact(const Contact& c);
void printHeader();
void printLine();

#endif