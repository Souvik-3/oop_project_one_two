#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ============================ Customer Class ============================
class Customer {
private:
    int id;
    string name;
    string phone;
    string address;
    static int customerCount;  // static variable

public:
    // Default constructor
    Customer() : id(0), name(""), phone(""), address("") {}

    // Function overloading
    void input() {
        cin.ignore();
        cout << "\nEnter Customer Name: ";
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Address: ";
        getline(cin, address);
        id = ++customerCount;
    }

    void input(string n, string p, string a) {
        name = n;
        phone = p;
        address = a;
        id = ++customerCount;
    }

    // Friend function
    friend void showCustomer(const Customer &c);

    // Operator overloading (>>) for input
    friend istream& operator>>(istream &in, Customer &c);

    // Save to file
    void saveToFile() const {
        ofstream file("customer.txt", ios::app);
        file << id << "|" << name << "|" << phone << "|" << address << "\n";
        file.close();
        cout << "\n✅ Customer saved successfully!\n";
    }

    static void viewCustomers() {
        ifstream file("customer.txt");
        if (!file) {
            cout << "\nNo customer records found.\n";
            return;
        }

        string idStr, n, p, a;
        cout << "\n-------------------- All Customers --------------------\n";
        cout << left << setw(10) << "ID" << setw(20) << "Name"
             << setw(20) << "Phone" << "Address\n";
        cout << "--------------------------------------------------------\n";

        while (getline(file, idStr, '|')) {
            getline(file, n, '|');
            getline(file, p, '|');
            getline(file, a);
            cout << left << setw(10) << idStr << setw(20) << n
                 << setw(20) << p << a << endl;
        }
        cout << "--------------------------------------------------------\n";
        file.close();
    }

    static void totalCustomers() {
        cout << "\nTotal Customers (this session): " << customerCount << endl;
    }
};

int Customer::customerCount = 0;

void showCustomer(const Customer &c) {
    cout << "\nCustomer Details:\n";
    cout << "ID: " << c.id << "\nName: " << c.name
         << "\nPhone: " << c.phone << "\nAddress: " << c.address << endl;
}

istream& operator>>(istream &in, Customer &c) {
    in.ignore();
    cout << "\nEnter Customer Name: ";
    getline(in, c.name);
    cout << "Enter Phone Number: ";
    getline(in, c.phone);
    cout << "Enter Address: ";
    getline(in, c.address);
    c.id = ++Customer::customerCount;
    return in;
}

// ============================ Meal Class ============================
class Meal {
private:
    int boarderNo;
    float mealCost;
    static int totalMeals;

public:
    // Default constructor
    Meal() : boarderNo(0), mealCost(0.0) {}

    // Function overloading
    void input() {
        cout << "\nEnter Boarder Number: ";
        cin >> boarderNo;
        cout << "Enter Meal Cost (Taka): ";
        cin >> mealCost;
        totalMeals++;
    }

    void input(int bNo, float cost) {
        boarderNo = bNo;
        mealCost = cost;
        totalMeals++;
    }

    // Friend function
    friend void showMeal(const Meal &m);

    // Operator overloading (>>) for input
    friend istream& operator>>(istream &in, Meal &m);

    // Save to file
    void saveToFile() const {
        ofstream file("meal.txt", ios::app);
        file << boarderNo << "|" << mealCost << "\n";
        file.close();
        cout << "\n✅ Meal entry saved successfully!\n";
    }

    // View all meal records
    static void viewMeals() {
        ifstream file("meal.txt");
        if (!file) {
            cout << "\nNo meal records found.\n";
            return;
        }

        string bNo, cost;
        cout << "\n----------- All Meal Entries -----------\n";
        cout << left << setw(15) << "Boarder No" << "Meal Cost (Taka)\n";
        cout << "----------------------------------------\n";
        while (getline(file, bNo, '|')) {
            getline(file, cost);
            cout << left << setw(15) << bNo << cost << endl;
        }
        cout << "----------------------------------------\n";
        file.close();
    }

    // Show total cost for a specific boarder
    static void totalCostByBoarder(int bNo) {
        ifstream file("meal.txt");
        if (!file) {
            cout << "\nNo meal records found.\n";
            return;
        }

        string boarderStr, costStr;
        float sum = 0;
        while (getline(file, boarderStr, '|')) {
            getline(file, costStr);
            if (stoi(boarderStr) == bNo) {
                sum += stof(costStr);
            }
        }
        file.close();
        if (sum == 0)
            cout << "\n❌ No meal found for Boarder " << bNo << ".\n";
        else
            cout << "\n🍛 Total Meal Cost for Boarder " << bNo << " = " << sum << " Taka\n";
    }

    // Show total meal entries (session)
    static void totalMealCount() {
        cout << "\nTotal Meals Recorded (this session): " << totalMeals << endl;
    }
};

int Meal::totalMeals = 0;

// Friend function for Meal
void showMeal(const Meal &m) {
    cout << "\nMeal Entry:\nBoarder No: " << m.boarderNo
         << "\nMeal Cost: " << m.mealCost << " Taka\n";
}

istream& operator>>(istream &in, Meal &m) {
    cout << "\nEnter Boarder Number: ";
    in >> m.boarderNo;
    cout << "Enter Meal Cost (Taka): ";
    in >> m.mealCost;
    Meal::totalMeals++;
    return in;
}

// ============================ MAIN MENU ============================
int main() {
    Customer c;
    Meal m;
    int choice, boarderNum;

    do {
        cout << "\n========== Hall Feast Management System ==========";
        cout << "\n1. Add Customer";
        cout << "\n2. View All Customers";
        cout << "\n3. Add Meal Entry";
        cout << "\n4. Add Meal Entry (Operator >>)";
        cout << "\n5. View All Meal Entries";
        cout << "\n6. Check Total Meal Cost by Boarder No";
        cout << "\n7. Show Total Counts (Customer & Meal)";
        cout << "\n8. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cin >> c;
            c.saveToFile();
            break;
        case 2:
            Customer::viewCustomers();
            break;
        case 3:
            m.input();
            m.saveToFile();
            break;
        case 4:
            cin >> m;  // operator >> overloading
            m.saveToFile();
            break;
        case 5:
            Meal::viewMeals();
            break;
        case 6:
            cout << "\nEnter Boarder Number: ";
            cin >> boarderNum;
            Meal::totalCostByBoarder(boarderNum);
            break;
        case 7:
            Customer::totalCustomers();
            Meal::totalMealCount();
            break;
        case 8:
            cout << "\nExiting program... 👋\n";
            break;
        default:
            cout << "\nInvalid choice. Try again!\n";
        }

    } while (choice != 8);

    return 0;
}
