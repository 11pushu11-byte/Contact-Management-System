#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Contact
{
    string name;
    string phone;
};

int main()
{
    Contact c;
    int choice;
    string searchName;

    do
    {
        cout << "\n========== CONTACT MANAGEMENT SYSTEM ==========";
        cout << "\n1. Add Contact";
        cout << "\n2. View Contacts";
        cout << "\n3. Search Contact";
        cout << "\n4. Delete Contact";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice)
        {
            case 1:
            {
                ofstream file("contacts.txt", ios::app);

                cout << "Enter Name: ";
                getline(cin, c.name);

                cout << "Enter Phone Number: ";
                getline(cin, c.phone);

                file << c.name << "|" << c.phone << endl;
                file.close();

                cout << "\nContact Added Successfully!" << endl;
                break;
            }

            case 2:
            {
                ifstream file("contacts.txt");
                string name, phone;

                cout << "\n----- Contact List -----\n";

                while(getline(file, name, '|') && getline(file, phone))
                {
                    cout << "Name : " << name << endl;
                    cout << "Phone: " << phone << endl;
                    cout << "------------------------" << endl;
                }

                file.close();
                break;
            }

            case 3:
            {
                ifstream file("contacts.txt");
                string name, phone;
                bool found = false;

                cout << "Enter Name to Search: ";
                getline(cin, searchName);

                while(getline(file, name, '|') && getline(file, phone))
                {
                    if(name == searchName)
                    {
                        cout << "\nContact Found!" << endl;
                        cout << "Name : " << name << endl;
                        cout << "Phone: " << phone << endl;
                        found = true;
                    }
                }

                if(!found)
                    cout << "\nContact Not Found!" << endl;

                file.close();
                break;
            }

            case 4:
            {
                ifstream file("contacts.txt");
                ofstream temp("temp.txt");

                string name, phone;
                bool found = false;

                cout << "Enter Name to Delete: ";
                getline(cin, searchName);

                while(getline(file, name, '|') && getline(file, phone))
                {
                    if(name != searchName)
                    {
                        temp << name << "|" << phone << endl;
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
                    cout << "\nContact Deleted Successfully!" << endl;
                else
                    cout << "\nContact Not Found!" << endl;

                break;
            }

            case 5:
                cout << "\nThank You for using Contact Management System!" << endl;
                break;

            default:
                cout << "\nInvalid Choice!" << endl;
        }

    } while(choice != 5);

    return 0;
}