#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;

class Customer {
private:
    int id;
    string name;
    string phone;
    string address;
    static int customerCount;  // static variable

public:
    // Default constructor
    Customer() {
        id = 0;
        name = "";
        phone = "";
        address = "";
    }

    // Function overloading
    void input() {
        cout << "\nEnter Customer Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Address: ";
        getline(cin, address);
        customerCount++;
        id = customerCount;
    }

    void input(string n, string p, string a) {
        name = n;
        phone = p;
        address = a;
        customerCount++;
        id = customerCount;
    }

    // Friend function to show single customer
    friend void showCustomer(Customer c);

    // Operator overloading (<<)
    friend ostream& operator<<(ostream &out, Customer &c);

    // Save to file
    void saveToFile() {
        ofstream file("customer.txt", ios::app);
        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }
        file << id << "|" << name << "|" << phone << "|" << address << "\n";
        file.close();
        cout << "\nCustomer saved successfully!\n";
    }

    // View all customers
    static void viewCustomers() {
        ifstream file("customer.txt");
        if (!file) {
            cout << "No customer records found.\n";
            return;
        }

        string n, p, a, idStr;
        cout << "\n-------------------- All Customers --------------------\n";
        cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(20) << "Phone" << "Address\n";
        cout << "--------------------------------------------------------\n";

        while (getline(file, idStr, '|')) {
            getline(file, n, '|');
            getline(file, p, '|');
            getline(file, a);
            cout << left << setw(10) << idStr << setw(20) << n << setw(20) << p << a << endl;
        }
        cout << "--------------------------------------------------------\n";
        file.close();
    }

    // Search customer by phone number
    static void searchCustomer(string searchPhone) {
        ifstream file("customer.txt");
        if (!file) {
            cout << "No customer records found.\n";
            return;
        }

        string n, p, a, idStr;
        bool found = false;
        while (getline(file, idStr, '|')) {
            getline(file, n, '|');
            getline(file, p, '|');
            getline(file, a);
            if (p == searchPhone) {
                cout << "\nCustomer Found!\n";
                cout << "ID: " << idStr << "\nName: " << n << "\nPhone: " << p << "\nAddress: " << a << endl;
                found = true;
                break;
            }
        }
        if (!found) cout << "\nNo customer found with phone number: " << searchPhone << endl;
        file.close();
    }

    // Delete customer by phone number
    static void deleteCustomer(string deletePhone) {
        ifstream file("customer.txt");
        if (!file) {
            cout << "No records to delete.\n";
            return;
        }

        ofstream temp("temp.txt");
        string n, p, a, idStr;
        bool deleted = false;

        while (getline(file, idStr, '|')) {
            getline(file, n, '|');
            getline(file, p, '|');
            getline(file, a);

            if (p != deletePhone) {
                temp << idStr << "|" << n << "|" << p << "|" << a << "\n";
            } else {
                deleted = true;
            }
        }

        file.close();
        temp.close();
        remove("customer.txt");
        rename("temp.txt", "customer.txt");

        if (deleted)
            cout << "\nCustomer deleted successfully!\n";
        else
            cout << "\nNo customer found with that phone number.\n";
    }

    // Update customer info
    static void updateCustomer(string updatePhone) {
        ifstream file("customer.txt");
        if (!file) {
            cout << "No records to update.\n";
            return;
        }

        ofstream temp("temp.txt");
        string n, p, a, idStr;
        bool updated = false;

        while (getline(file, idStr, '|')) {
            getline(file, n, '|');
            getline(file, p, '|');
            getline(file, a);

            if (p == updatePhone) {
                cout << "\nEnter new details for this customer:\n";
                cout << "Enter Name: ";
                cin.ignore();
                getline(cin, n);
                cout << "Enter Phone: ";
                getline(cin, p);
                cout << "Enter Address: ";
                getline(cin, a);
                updated = true;
            }

            temp << idStr << "|" << n << "|" << p << "|" << a << "\n";
        }

        file.close();
        temp.close();
        remove("customer.txt");
        rename("temp.txt", "customer.txt");

        if (updated)
            cout << "\nCustomer updated successfully!\n";
        else
            cout << "\nNo customer found with that phone number.\n";
    }

    // Show total number of customers
    static void totalCustomers() {
        cout << "\nTotal Customers (this session): " << customerCount << endl;
    }
};

// Initialize static variable
int Customer::customerCount = 0;

// Friend function to display one customer
void showCustomer(Customer c) {
    cout << "\nCustomer Details:\n";
    cout << "ID: " << c.id << "\nName: " << c.name << "\nPhone: " << c.phone << "\nAddress: " << c.address << endl;
}

// Operator overloading (<<)
ostream& operator<<(ostream &out, Customer &c) {
    cout << "\nEnter Customer Name: ";
    cin.ignore();
    getline(cin, c.name);
    cout << "Enter Phone Number: ";
    getline(cin, c.phone);
    cout << "Enter Address: ";
    getline(cin, c.address);
    Customer::customerCount++;
    c.id = Customer::customerCount;
    return out;
}

// Main menu
int main() {
    Customer c;
    int choice;
    string phone;

    do {
        cout << "\n=========== Feast Management System: Customer Menu ===========";
        cout << "\n1. Add Customer (Normal Input)";
        cout << "\n2. Add Customer (Operator <<)";
        cout << "\n3. View All Customers";
        cout << "\n4. Search Customer by Phone";
        cout << "\n5. Update Customer Info";
        cout << "\n6. Delete Customer";
        cout << "\n7. Show Total Customer Count";
        cout << "\n8. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            c.input();
            c.saveToFile();
            break;
        case 2:
            cout << c; // Operator << overloaded
            c.saveToFile();
            break;
        case 3:
            Customer::viewCustomers();
            break;
        case 4:
            cout << "Enter phone number to search: ";
            cin >> phone;
            Customer::searchCustomer(phone);
            break;
        case 5:
            cout << "Enter phone number to update: ";
            cin >> phone;
            Customer::updateCustomer(phone);
            break;
        case 6:
            cout << "Enter phone number to delete: ";
            cin >> phone;
            Customer::deleteCustomer(phone);
            break;
        case 7:
            Customer::totalCustomers();
            break;
        case 8:
            cout << "\nExiting program...\n";
            break;
        default:
            cout << "\nInvalid choice. Try again!\n";
        }

    } while (choice != 8);

    return 0;
}
