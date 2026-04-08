#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <set>
using namespace std;

class Expense {
public:
    string name;
    string category;
    float amount;

    void input() {
        cout << "Enter expense name: ";
        cin >> name;
        cout << "Enter category: ";
        cin >> category;
        cout << "Enter amount: ";
        cin >> amount;
    }

    void display(int index) {
        cout << "| " << setw(5) << index
             << "| " << setw(12) << name
             << "| " << setw(12) << category
             << "| " << setw(10) << ("Rs. " + to_string((int)amount))
             << " |\n";
    }
};

vector<Expense> expenses;

// MENU 
void printMenu() {
    cout << "\n+----------------------------------+\n";
    cout << "|       EXPENSE TRACKER MENU       |\n";
    cout << "+----------------------------------+\n";
    cout << "| 1. Add Expense                  |\n";
    cout << "| 2. View Expenses                |\n";
    cout << "| 3. Edit Expense                 |\n";
    cout << "| 4. Delete Expense               |\n";
    cout << "| 5. Total Expense                |\n";
    cout << "| 6. Filter by Category           |\n";
    cout << "| 7. Exit                         |\n";
    cout << "+----------------------------------+\n";
    cout << "Enter choice: ";
}

// TABLE 
void printHeader() {
    cout << "+-------+--------------+--------------+------------+\n";
    cout << "| Index | Name         | Category     | Amount     |\n";
    cout << "+-------+--------------+--------------+------------+\n";
}

void printFooter() {
    cout << "+-------+--------------+--------------+------------+\n";
}

// FILE 
void saveToFile() {
    ofstream file("expenses.txt");
    for (auto &e : expenses) {
        file << e.name << " " << e.category << " " << e.amount << endl;
    }
}

void loadFromFile() {
    ifstream file("expenses.txt");
    Expense e;
    while (file >> e.name >> e.category >> e.amount) {
        expenses.push_back(e);
    }
}

// FUNCTIONS 
void addExpense() {
    Expense e;
    e.input();
    expenses.push_back(e);
    saveToFile();
    cout << " Expense added successfully!\n";
}

void viewExpenses() {
    if (expenses.empty()) {
        cout << " No expenses found.\n";
        return;
    }

    printHeader();
    for (int i = 0; i < expenses.size(); i++) {
        expenses[i].display(i);
    }
    printFooter();
}

void editExpense() {
    viewExpenses();

    int index;
    cout << "\nEnter index to edit: ";
    cin >> index;

    if (index < 0 || index >= expenses.size()) {
        cout << " Invalid index!\n";
        return;
    }

    cout << "\nEnter new details:\n";
    expenses[index].input();

    saveToFile();
    cout << " Expense updated successfully!\n";
}

// DELETE 
void deleteExpense() {
    viewExpenses();

    int index;
    cout << "\nEnter index to delete: ";
    cin >> index;

    if (index < 0 || index >= expenses.size()) {
        cout << " Invalid index!\n";
        return;
    }

    
    char confirm;
    cout << "Are you sure? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        expenses.erase(expenses.begin() + index);
        saveToFile();
        cout << " Expense deleted successfully!\n";
    } else {
        cout << " Deletion cancelled.\n";
    }
}

void totalExpense() {
    float total = 0;
    for (auto &e : expenses) {
        total += e.amount;
    }
    cout << " Total Expense: Rs. " << total << endl;
}

void filterCategory() {
    if (expenses.empty()) {
        cout << " No data available.\n";
        return;
    }

    set<string> categories;
    for (auto &e : expenses) {
        categories.insert(e.category);
    }

    cout << "\nAvailable Categories:\n";
    for (auto &c : categories) {
        cout << "- " << c << endl;
    }

    string cat;
    cout << "\nEnter category: ";
    cin >> cat;

    bool found = false;

    printHeader();
    for (int i = 0; i < expenses.size(); i++) {
        if (expenses[i].category == cat) {
            expenses[i].display(i);
            found = true;
        }
    }
    printFooter();

    if (!found)
        cout << " No data found.\n";
}

//  MAIN 
int main() {
    loadFromFile();
    int choice;

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
        case 1: addExpense(); break;
        case 2: viewExpenses(); break;
        case 3: editExpense(); break;
        case 4: deleteExpense(); break;
        case 5: totalExpense(); break;
        case 6: filterCategory(); break;
        case 7: cout << "Exiting...\n"; break;
        default: cout << " Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}