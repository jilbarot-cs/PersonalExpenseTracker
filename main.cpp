
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <map>

using namespace std;

struct Expense {
    string name;
    string category;
    double amount;
};

const string FILE_NAME = "expenses.txt";

// Read a non-empty line from the user.
string getText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        if (!value.empty()) {
            return value;
        }

        cout << "Input cannot be empty. Try again.\n";
    }
}

// Read and validate a positive expense amount.
double getAmount() {
    string line;
    double amount;
    char extra;

    while (true) {
        cout << "Enter amount ($): ";
        getline(cin, line);

        stringstream input(line);

        if (input >> amount && !(input >> extra) && amount > 0) {
            return amount;
        }

        cout << "Please enter a valid amount greater than 0.\n";
    }
}

// Load saved expenses from the file.
vector<Expense> loadExpenses() {
    vector<Expense> expenses;
    ifstream file(FILE_NAME);

    if (!file.is_open()) {
        return expenses;
    }

    string name, category;
    double amount;

    while (getline(file, name) &&
           getline(file, category) &&
           file >> amount) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (amount > 0) {
            expenses.push_back({name, category, amount});
        }
    }

    file.close();
    return expenses;
}

// Save all expenses to the file.
void saveExpenses(const vector<Expense>& expenses) {
    ofstream file(FILE_NAME);

    if (!file.is_open()) {
        cout << "Error: Could not save expenses.\n";
        return;
    }

    for (const Expense& expense : expenses) {
        file << expense.name << '\n';
        file << expense.category << '\n';
        file << fixed << setprecision(2) << expense.amount << '\n';
    }

    file.close();
}

// Add a new expense.
void addExpense(vector<Expense>& expenses) {
    cout << "\n========== ADD EXPENSE ==========\n";

    Expense expense;

    expense.name = getText("Enter expense name: ");
    expense.category = getText("Enter category: ");
    expense.amount = getAmount();

    expenses.push_back(expense);
    saveExpenses(expenses);

    cout << "\nExpense added successfully!\n";
}

// Display all saved expenses.
void viewExpenses(const vector<Expense>& expenses) {
    cout << "\n========== ALL EXPENSES ==========\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << left << setw(5) << "No."
         << setw(25) << "Name"
         << setw(20) << "Category"
         << right << setw(12) << "Amount\n";

    cout << string(62, '-') << '\n';

    double total = 0;

    for (size_t i = 0; i < expenses.size(); i++) {
        cout << left << setw(5) << i + 1
             << setw(25) << expenses[i].name
             << setw(20) << expenses[i].category
             << right << "$" << setw(10)
             << fixed << setprecision(2)
             << expenses[i].amount << '\n';

        total += expenses[i].amount;
    }

    cout << string(62, '-') << '\n';
    cout << "Total expenses: $" << fixed
         << setprecision(2) << total << '\n';
}

// Display spending grouped by category.
void categorySummary(const vector<Expense>& expenses) {
    cout << "\n======= CATEGORY SUMMARY =======\n";

    if (expenses.empty()) {
        cout << "No expenses available.\n";
        return;
    }

    map<string, double> totals;

    for (const Expense& expense : expenses) {
        totals[expense.category] += expense.amount;
    }

    double grandTotal = 0;

    for (const auto& item : totals) {
        cout << left << setw(25) << item.first
             << right << "$" << fixed
             << setprecision(2) << item.second << '\n';

        grandTotal += item.second;
    }

    cout << string(37, '-') << '\n';
    cout << left << setw(25) << "Grand Total"
         << right << "$" << fixed
         << setprecision(2) << grandTotal << '\n';
}

// Display overall spending statistics.
void spendingSummary(const vector<Expense>& expenses) {
    cout << "\n======= SPENDING SUMMARY =======\n";

    if (expenses.empty()) {
        cout << "No expenses available.\n";
        return;
    }

    double total = 0;
    double highest = expenses[0].amount;
    double lowest = expenses[0].amount;

    for (const Expense& expense : expenses) {
        total += expense.amount;

        if (expense.amount > highest) {
            highest = expense.amount;
        }

        if (expense.amount < lowest) {
            lowest = expense.amount;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Number of expenses: " << expenses.size() << '\n';
    cout << "Total spending:     $" << total << '\n';
    cout << "Average expense:    $"
         << total / expenses.size() << '\n';
    cout << "Highest expense:    $" << highest << '\n';
    cout << "Lowest expense:     $" << lowest << '\n';
}

// Read a valid menu choice.
int getMenuChoice() {
    string line;
    int choice;
    char extra;

    while (true) {
        cout << "\nEnter your choice: ";
        getline(cin, line);

        stringstream input(line);

        if (input >> choice && !(input >> extra) &&
            choice >= 1 && choice <= 6) {
            return choice;
        }

        cout << "Invalid choice. Enter a number from 1 to 6.\n";
    }
}

int main() {
    vector<Expense> expenses = loadExpenses();

    cout << "====================================\n";
    cout << "       PERSONAL EXPENSE TRACKER\n";
    cout << "====================================\n";
    cout << "Loaded " << expenses.size()
         << " saved expense(s).\n";

    bool running = true;

    while (running) {
        cout << "\n============== MENU ==============\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Category Summary\n";
        cout << "4. Spending Statistics\n";
        cout << "5. Save Expenses\n";
        cout << "6. Exit\n";
        cout << "==================================\n";

        int choice = getMenuChoice();

        switch (choice) {
            case 1:
                addExpense(expenses);
                break;

            case 2:
                viewExpenses(expenses);
                break;

            case 3:
                categorySummary(expenses);
                break;

            case 4:
                spendingSummary(expenses);
                break;

            case 5:
                saveExpenses(expenses);
                cout << "Expenses saved successfully!\n";
                break;

            case 6:
                saveExpenses(expenses);
                cout << "\nYour expenses have been saved.\n";
                cout << "Thank you for using Expense Tracker!\n";
                running = false;
                break;
        }
    }

    return 0;
}
