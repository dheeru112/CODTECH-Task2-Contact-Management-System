#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Contact
{
    string name;
    string phone;
};

void addContact()
{
    Contact c;

    ofstream file("contacts.txt", ios::app);

    cout << "\nEnter Name: ";
    cin.ignore();
    getline(cin, c.name);

    cout << "Enter Phone Number: ";
    getline(cin, c.phone);

    file << c.name << "," << c.phone << endl;

    file.close();

    cout << "\nContact Saved Successfully!\n";
}

void viewContacts()
{
    ifstream file("contacts.txt");

    string line;

    cout << "\n===== CONTACT LIST =====\n";

    while(getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void searchContact()
{
    ifstream file("contacts.txt");

    string line;
    string searchName;

    cout << "\nEnter Name To Search: ";
    cin.ignore();
    getline(cin, searchName);

    bool found = false;

    while(getline(file, line))
    {
        if(line.find(searchName) != string::npos)
        {
            cout << "\nContact Found:\n";
            cout << line << endl;
            found = true;
        }
    }

    if(!found)
    {
        cout << "\nContact Not Found!\n";
    }

    file.close();
}

void deleteContact()
{
    ifstream file("contacts.txt");
    ofstream temp("temp.txt");

    string line;
    string deleteName;

    cout << "\nEnter Name To Delete: ";
    cin.ignore();
    getline(cin, deleteName);

    bool found = false;

    while(getline(file, line))
    {
        if(line.find(deleteName) == string::npos)
        {
            temp << line << endl;
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");

    if(found)
        cout << "\nContact Deleted Successfully!\n";
    else
        cout << "\nContact Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n================================";
        cout << "\n CONTACT MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Add Contact";
        cout << "\n2. View Contacts";
        cout << "\n3. Search Contact";
        cout << "\n4. Delete Contact";
        cout << "\n5. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch(choice)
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
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 5);

    return 0;
}