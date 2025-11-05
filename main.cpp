#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Structure to represent a contact
struct Contact {
    string name;
    string phone;
    string email;
    string address;
    
    // Constructor
    Contact(const string& n = "", const string& p = "", 
            const string& e = "", const string& a = "")
        : name(n), phone(p), email(e), address(a) {}
};

// Contact Manager Class
class ContactManager {
private:
    vector<Contact> contacts;
    string filename;
    
public:
    ContactManager(const string& file = "contacts.txt") : filename(file) {
        loadContacts();
    }
    
    // Load contacts from file
    void loadContacts() {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "No existing contact file found. Starting fresh.\n";
            return;
        }
        
        Contact contact;
        while (getline(file, contact.name) && 
               getline(file, contact.phone) && 
               getline(file, contact.email) && 
               getline(file, contact.address)) {
            contacts.push_back(contact);
            // Read empty line between contacts
            string emptyLine;
            getline(file, emptyLine);
        }
        
        file.close();
        cout << "Loaded " << contacts.size() << " contacts from file.\n";
    }
    
    // Save contacts to file
    void saveContacts() {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file for writing!\n";
            return;
        }
        
        for (const auto& contact : contacts) {
            file << contact.name << "\n"
                 << contact.phone << "\n"
                 << contact.email << "\n"
                 << contact.address << "\n\n";
        }
        
        file.close();
        cout << "Contacts saved to file successfully!\n";
    }
    
    // Add a new contact
    void addContact() {
        Contact contact;
        
        cout << "\n=== ADD NEW CONTACT ===\n";
        
        cout << "Enter Name: ";
        getline(cin, contact.name);
        
        cout << "Enter Phone: ";
        getline(cin, contact.phone);
        
        cout << "Enter Email: ";
        getline(cin, contact.email);
        
        cout << "Enter Address: ";
        getline(cin, contact.address);
        
        // Validate required fields
        if (contact.name.empty() || contact.phone.empty()) {
            cout << "Error: Name and Phone are required fields!\n";
            return;
        }
        
        contacts.push_back(contact);
        cout << "Contact added successfully!\n";
    }
    
    // Display all contacts
    void displayAllContacts() {
        if (contacts.empty()) {
            cout << "\nNo contacts found!\n";
            return;
        }
        
        cout << "\n=== ALL CONTACTS ===\n";
        cout << left << setw(20) << "Name" 
             << setw(15) << "Phone" 
             << setw(25) << "Email" 
             << "Address" << endl;
        cout << string(80, '-') << endl;
        
        for (size_t i = 0; i < contacts.size(); ++i) {
            const auto& contact = contacts[i];
            cout << left << setw(20) << (contact.name.length() > 18 ? contact.name.substr(0, 15) + "..." : contact.name)
                 << setw(15) << contact.phone
                 << setw(25) << (contact.email.length() > 23 ? contact.email.substr(0, 20) + "..." : contact.email)
                 << (contact.address.length() > 30 ? contact.address.substr(0, 27) + "..." : contact.address)
                 << endl;
        }
    }
    
    // Search contacts by name
    void searchContact() {
        if (contacts.empty()) {
            cout << "\nNo contacts to search!\n";
            return;
        }
        
        string searchName;
        cout << "\nEnter name to search: ";
        getline(cin, searchName);
        
        transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);
        
        vector<Contact> results;
        for (const auto& contact : contacts) {
            string contactNameLower = contact.name;
            transform(contactNameLower.begin(), contactNameLower.end(), contactNameLower.begin(), ::tolower);
            
            if (contactNameLower.find(searchName) != string::npos) {
                results.push_back(contact);
            }
        }
        
        if (results.empty()) {
            cout << "No contacts found with name containing: " << searchName << "\n";
            return;
        }
        
        cout << "\n=== SEARCH RESULTS ===\n";
        for (const auto& contact : results) {
            displayContactDetails(contact);
        }
    }
    
    // Display detailed contact information
    void displayContactDetails(const Contact& contact) {
        cout << "\nName: " << contact.name
             << "\nPhone: " << contact.phone
             << "\nEmail: " << contact.email
             << "\nAddress: " << contact.address
             << "\n" << string(40, '-') << endl;
    }
    
    // Update a contact
    void updateContact() {
        if (contacts.empty()) {
            cout << "\nNo contacts to update!\n";
            return;
        }
        
        displayAllContacts();
        
        int index;
        cout << "\nEnter contact number to update (1-" << contacts.size() << "): ";
        cin >> index;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (index < 1 || index > static_cast<int>(contacts.size())) {
            cout << "Invalid contact number!\n";
            return;
        }
        
        Contact& contact = contacts[index - 1];
        
        cout << "\n=== UPDATE CONTACT ===\n";
        cout << "Current details:\n";
        displayContactDetails(contact);
        
        string input;
        cout << "Enter new Name (press enter to keep current: " << contact.name << "): ";
        getline(cin, input);
        if (!input.empty()) contact.name = input;
        
        cout << "Enter new Phone (press enter to keep current: " << contact.phone << "): ";
        getline(cin, input);
        if (!input.empty()) contact.phone = input;
        
        cout << "Enter new Email (press enter to keep current: " << contact.email << "): ";
        getline(cin, input);
        if (!input.empty()) contact.email = input;
        
        cout << "Enter new Address (press enter to keep current: " << contact.address << "): ";
        getline(cin, input);
        if (!input.empty()) contact.address = input;
        
        cout << "Contact updated successfully!\n";
    }
    
    // Delete a contact
    void deleteContact() {
        if (contacts.empty()) {
            cout << "\nNo contacts to delete!\n";
            return;
        }
        
        displayAllContacts();
        
        int index;
        cout << "\nEnter contact number to delete (1-" << contacts.size() << "): ";
        cin >> index;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (index < 1 || index > static_cast<int>(contacts.size())) {
            cout << "Invalid contact number!\n";
            return;
        }
        
        cout << "\nDeleting contact: " << contacts[index - 1].name << "\n";
        cout << "Are you sure? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (confirm == 'y' || confirm == 'Y') {
            contacts.erase(contacts.begin() + index - 1);
            cout << "Contact deleted successfully!\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }
    
    // Display menu
    void displayMenu() {
        cout << "\n=== CONTACT MANAGEMENT SYSTEM ===\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Update Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Save Contacts to File\n";
        cout << "7. Exit\n";
        cout << "Choose an option (1-7): ";
    }
    
    // Run the application
    void run() {
        int choice;
        
        do {
            displayMenu();
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            switch (choice) {
                case 1:
                    addContact();
                    break;
                case 2:
                    displayAllContacts();
                    break;
                case 3:
                    searchContact();
                    break;
                case 4:
                    updateContact();
                    break;
                case 5:
                    deleteContact();
                    break;
                case 6:
                    saveContacts();
                    break;
                case 7:
                    saveContacts(); // Auto-save on exit
                    cout << "Thank you for using Contact Management System!\n";
                    break;
                default:
                    cout << "Invalid choice! Please try again.\n";
            }
        } while (choice != 7);
    }
};

// Main function
int main() {
    cout << "Welcome to Contact Management System!\n";
    
    ContactManager manager;
    manager.run();
    
    return 0;
}