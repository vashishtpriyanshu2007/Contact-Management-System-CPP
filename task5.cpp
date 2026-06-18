#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

void addContact() {
    Contact c;

    cin.ignore();
    cout << "\nEnter Name: ";
    getline(cin, c.name);

    cout << "Enter Phone: ";
    getline(cin, c.phone);

    cout << "Enter Email: ";
    getline(cin, c.email);

    ofstream file("contacts.txt", ios::app);

    file << c.name << endl;
    file << c.phone << endl;
    file << c.email << endl;

    file.close();

    cout << "\nContact Added Successfully!\n";
}

void viewContacts() {
    ifstream file("contacts.txt");

    Contact c;

    cout << "\n===== CONTACT LIST =====\n";

    while (getline(file, c.name)) {
        getline(file, c.phone);
        getline(file, c.email);

        cout << "\nName  : " << c.name;
        cout << "\nPhone : " << c.phone;
        cout << "\nEmail : " << c.email;
        cout << "\n------------------------\n";
    }

    file.close();
}

void searchContact() {
    string searchName;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Name to Search: ";
    getline(cin, searchName);

    ifstream file("contacts.txt");
    Contact c;

    while (getline(file, c.name)) {
        getline(file, c.phone);
        getline(file, c.email);

        if (c.name == searchName) {
            cout << "\nContact Found!\n";
            cout << "Name  : " << c.name << endl;
            cout << "Phone : " << c.phone << endl;
            cout << "Email : " << c.email << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nContact Not Found!\n";

    file.close();
}

void deleteContact() {
    string deleteName;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Name to Delete: ";
    getline(cin, deleteName);

    ifstream file("contacts.txt");
    ofstream temp("temp.txt");

    Contact c;

    while (getline(file, c.name)) {
        getline(file, c.phone);
        getline(file, c.email);

        if (c.name != deleteName) {
            temp << c.name << endl;
            temp << c.phone << endl;
            temp << c.email << endl;
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");

    if (found)
        cout << "\nContact Deleted Successfully!\n";
    else
        cout << "\nContact Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                viewContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                deleteContact();
                break;

            case 5:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}