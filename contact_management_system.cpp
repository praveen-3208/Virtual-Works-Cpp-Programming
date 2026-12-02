
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Contact
{
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;

void loadContacts()
{
    contacts.clear();

    ifstream file("contacts.txt");
    Contact c;

    while (getline(file, c.name) &&
           getline(file, c.phone) &&
           getline(file, c.email))
    {
        contacts.push_back(c);
    }

    file.close();
}

void saveContacts()
{
    ofstream file("contacts.txt");

    for (int i = 0; i < contacts.size(); i++)
    {
        file << contacts[i].name << endl;
        file << contacts[i].phone << endl;
        file << contacts[i].email << endl;
    }

    file.close();
}

void addContact()
{
    Contact c;

    cout << "Enter Name: ";
    getline(cin >> ws, c.name);

    cout << "Enter Phone Number: ";
    getline(cin, c.phone);

    cout << "Enter Email: ";
    getline(cin, c.email);

    contacts.push_back(c);
    saveContacts();

    cout << "\nContact Added Successfully!\n";
}

void viewContacts()
{
    if (contacts.empty())
    {
        cout << "\nNo Contacts Found!\n";
        return;
    }

    cout << "\n===== CONTACT LIST =====\n";

    for (int i = 0; i < contacts.size(); i++)
    {
        cout << "\nContact " << i + 1 << endl;
        cout << "Name: " << contacts[i].name << endl;
        cout << "Phone: " << contacts[i].phone << endl;
        cout << "Email: " << contacts[i].email << endl;
    }
}

void searchContact()
{
    string searchName;
    bool found = false;

    cout << "Enter Name to Search: ";
    getline(cin >> ws, searchName);

    for (int i = 0; i < contacts.size(); i++)
    {
        if (contacts[i].name == searchName)
        {
            cout << "\nContact Found!\n";
            cout << "Name: " << contacts[i].name << endl;
            cout << "Phone: " << contacts[i].phone << endl;
            cout << "Email: " << contacts[i].email << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nContact Not Found!\n";
}

void deleteContact()
{
    string deleteName;
    bool found = false;

    cout << "Enter Name to Delete: ";
    getline(cin >> ws, deleteName);

    for (int i = 0; i < contacts.size(); i++)
    {
        if (contacts[i].name == deleteName)
        {
            contacts.erase(contacts.begin() + i);
            saveContacts();

            cout << "\nContact Deleted Successfully!\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nContact Not Found!\n";
}

int main()
{
    int choice;

    loadContacts();

    do
    {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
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
                saveContacts();
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 5);

    return 0;
}
