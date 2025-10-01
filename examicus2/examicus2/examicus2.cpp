#include <iostream> // Base C++ library
#include <fstream> // Stuff for files
#include <string> // Stuff for strings(wow)
#include <list> // List containers
#include <algorithm>   // STL stuff
using namespace std;

// Class Contact
// Represents a single contact
class Contact {
    string name;
    string phone;
public:
    // Default constructor for creating an empty contact
    Contact() : Contact("", "") {}

    // Constructor with base params to create a contact with the name and phone already
    Contact(string name, string phone) {
        SetName(name);
        SetPhone(phone);
    }
    // Setters and getters
    void SetName(string n) {
        name = n;
    }

    void SetPhone(string p) {
        phone = p;
    }

    string GetName() const {
        return name;
    }

    string GetPhone() const {
        return phone;
    }

    // Print contact info
    void Print() const {
        cout << name << " " << phone << "\n";
    }
};

// Class PhoneBook
// The stuff for where you actually store the contacts
class PhoneBook {
    // Container 4 the contacts
    list<Contact> contacts;
public:
    // Add a new contact to the phonebook
    void AddContact(const Contact& c) {
        contacts.push_back(c);
        cout << "Contact added\n";
    }

    // Remove contact by name (uses find_if and iterator)
    void RemoveContact(string name) {
        auto it = find_if(contacts.begin(), contacts.end(),[&](const Contact& c) { return c.GetName() == name; });
        // This abstract horror of a line above was not fully made by me and i had to use AI for it sadly. But it came out pretty alright?
        // It searches the list for the first contact that has a match, specifies the range with the .end and .begin
        // The lambda checks if each contact's name equals the one given
        // And after that returns an iterator to the first contact that matched, or well, contacts.end if it didnt find anything
        if (it != contacts.end()) {
            contacts.erase(it);  // erase removes element by iterator
            cout << "Contact removed\n";
        }
        else {
            cout << "Contact not found\n";
        }
    }

    // Show all contacts (uses for_each)
    void ShowContacts() {
        if (contacts.empty()) {
            cout << "Phonebook is empty\n";
            return;
        }
        for_each(contacts.begin(), contacts.end(),
            [](const Contact& c) { c.Print(); });
    }

    // Save contacts to file
    void SaveToFile(string filename) {
        ofstream file(filename);
        if (!file) {
            cout << "No file\n";
            return;
        }
        // Go through each contact in the list and write it into the file for_each takes the range [begin, end)
        // the lambda gets each Contact and writes name + phone to the file 
        for_each(contacts.begin(), contacts.end(),
            [&](const Contact& c) {
                file << c.GetName() << " " << c.GetPhone() << "\n";
            });
        cout << "Contacts saved\n";
    }

    // Load contacts from file
    void LoadFromFile(string filename) {
        ifstream file(filename);
        if (!file) {
            cout << "No existing contacts found\n";
            return;
            // If there is no file, then it just starts without anything
        }
        string name, phone;
        // Read pairs of strings from the file
        while (file >> name >> phone) {
            AddContact(Contact(name, phone));
        }
        cout << "Contacts loaded\n";
    }
};

// The start of the menu shenanigans inside a class as you requested/suggested
class Menu {
    PhoneBook pb;  // PhoneBook instance
public:
    // Constructor automatically loads data from file
    Menu() {
        pb.LoadFromFile("contacts.txt");
    }

    // The menu just ported over into a method inside a class
    void Workpls() {
        int choice;
        while (true) {
            cout << "\n1. Add contact\n";
            cout << "2. Show contacts\n";
            cout << "3. Remove contact\n";
            cout << "4. Save to file\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            // I still just stole this part from another project I found on the internet, its here to prevent the program from bricking itself whenever it fails any of the inputs
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input, please enter a number.\n\n";
                continue;
            }

            // Spamming ifs and else ifs for the menu choices, each if summons a method and or closes the program.
            if (choice == 1) {
                string name, phone;
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter phone: ";
                cin >> phone;
                pb.AddContact(Contact(name, phone));
            }
            else if (choice == 2) {
                pb.ShowContacts();
            }
            else if (choice == 3) {
                string name;
                cout << "Enter name to remove: ";
                cin >> name;
                pb.RemoveContact(name);
            }
            else if (choice == 4) {
                pb.SaveToFile("contacts.txt");
            }
            else if (choice == 0) {
                pb.SaveToFile("contacts.txt"); // Auto-save on exit
                exit(0); // Stops the program no matter what
            }
            else {
                cout << "Invalid choice\n";
            }
        }
    }
};

// Stuff which runs the menu
int main() {
    Menu m;
    m.Workpls();
}
// Also P.S. I got sick and I was making this with a slight fever so the code might not make much sense in some parts with very weird decisions to handle the problems
