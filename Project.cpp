#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string categoryNames[4] = { "Food", "Transport", "Education", "Other" };

// Read a number and reject blank input, letters, or extra characters.
bool readNumber(string prompt, double& number) {
    string extra;

    while (true) {
        cout << prompt;

        while (cin.peek() == ' ' || cin.peek() == '\t')
            cin.get();

        if (cin.peek() == '\n') {
            cin.get();
            cout << "Enter a valid number only.\n";
            continue;
        }

        if (cin >> number) {
            getline(cin, extra);

            bool valid = true;
            for (string::size_type i = 0; i < extra.length(); i++)
                if (extra[i] != ' ' && extra[i] != '\t')
                    valid = false;

            if (valid)
                return true;
        }
        else {
            if (cin.eof() || cin.bad())
                return false;

            cin.clear();
            getline(cin, extra);
        }

        cout << "Enter a valid number only.\n";
    }
}

bool readAmount(string prompt, double& amount) {
    while (readNumber(prompt, amount)) {
        if (amount > 0 && amount <= 1000000)
            return true;

        cout << "Amount must be greater than 0 and at most 1000000.\n";
    }
    return false;
}

bool readChoice(string prompt, int minimum, int maximum, int& choice) {
    double number;

    while (readNumber(prompt, number)) {
        if (number >= minimum && number <= maximum) {
            if (number == (int)number) {
                choice = (int)number;
                return true;
            }
        }
        cout << "Enter a whole number from "
            << minimum << " to " << maximum << ".\n";
    }
    return false;
}

// Dates accept YYYY-MM-DD or YYYY/MM/DD.
bool readDate(string prompt, int& date) {
    string input;

    while (true) {
        cout << prompt;
        if (!getline(cin, input))
            return false;

        if (input.length() == 10 && (input[4] == '-' || input[4] == '/') &&
            input[7] == input[4]) {
            bool digitsOnly = true;
            int enteredDate = 0;

            for (int i = 0; i < 10; i++) {
                if (i == 4 || i == 7)
                    continue;

                if (input[i] < '0' || input[i] > '9') {
                    digitsOnly = false;
                    break;
                }

                enteredDate = enteredDate * 10 + (input[i] - '0');
            }

            if (digitsOnly && enteredDate >= 19000101 &&
                enteredDate <= 99991231) {
                int year = enteredDate / 10000;
                int month = (enteredDate / 100) % 100;
                int day = enteredDate % 100;

                int days[12] = { 31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31 };

                if (year % 400 == 0 ||
                    (year % 4 == 0 && year % 100 != 0))
                    days[1] = 29;

                if (month >= 1 && month <= 12) {
                    if (day >= 1 && day <= days[month - 1]) {
                        date = enteredDate;
                        return true;
                    }
                }
            }
        }

        cout << "Invalid date. Use YYYY-MM-DD or YYYY/MM/DD.\n";
    }
}

// Keep dates numeric in the files and add dashes for console output.
string formatDate(int date) {
    string digits = to_string(date);
    if (digits.length() != 8)
        return digits;

    return digits.substr(0, 4) + "-" + digits.substr(4, 2) +
        "-" + digits.substr(6, 2);
}

bool readDescription(string& description) {
    while (true) {
        cout << "Enter description (one word, up to 40 characters): ";
        if (!getline(cin, description))
            return false;

        bool valid = description.length() > 0 &&
            description.length() <= 40;

        for (string::size_type i = 0; i < description.length(); i++)
            if (description[i] == ' ' || description[i] == '\t')
                valid = false;

        if (valid)
            return true;

        cout << "Use one word, such as Lunch or Bus_ticket.\n";
    }
}

// ----- Budget -----
double getBudget(int& startDate, int& endDate) {
    startDate = 0;
    endDate = 0;

    double budget;
    int savedStart, savedEnd;
    ifstream file("budget_period.txt");

    if (!(file >> budget >> savedStart >> savedEnd))
        return 0;

    if (budget <= 0 || budget > 1000000 ||
        savedStart < 19000101 || savedEnd > 99991231 ||
        savedEnd < savedStart)
        return 0;

    startDate = savedStart;
    endDate = savedEnd;
    return budget;
}

void saveBudget(double budget, int startDate, int endDate) {
    ofstream file("budget_period.txt");
    file.precision(15);
    file << budget << " " << startDate << " " << endDate << endl;
    file.close();

    if (file)
        cout << "Budget saved.\n";
    else
        cout << "Could not save budget.\n";
}

void setBudget() {
    double budget;
    int startDate, endDate;

    if (!readAmount("Enter total budget: ", budget))
        return;

    if (!readDate("Start date (YYYY-MM-DD or YYYY/MM/DD): ", startDate))
        return;

    do {
        if (!readDate("End date (YYYY-MM-DD or YYYY/MM/DD): ", endDate))
            return;

        if (endDate < startDate)
            cout << "End date cannot be before start date.\n";
    } while (endDate < startDate);

    saveBudget(budget, startDate, endDate);
}

// ----- Totals -----
// Pass 0 and 99999999 to include every date.
double getTotal(string wantedType, int startDate, int endDate) {
    ifstream file("dated_transactions.txt");
    string type, category, description;
    double amount, total = 0;
    int date;

    while (file >> type >> amount >> category >> description >> date)
        if (type == wantedType && date >= startDate && date <= endDate)
            total += amount;

    return total;
}

void reviseBudget(double budget, double spent, int startDate, int endDate) {
    cout << "Budget period: " << formatDate(startDate) << " to "
        << formatDate(endDate) << endl;
    cout << "Current budget: " << budget << endl;
    cout << "Spent this period: " << spent << endl;

    int choice;
    if (!readChoice("Revise this budget? 1 = Yes, 0 = Keep it: ", 0, 1, choice))
        return;

    if (choice == 0)
        return;

    double newBudget;
    if (readAmount("Enter the new total budget for this period: ", newBudget))
        saveBudget(newBudget, startDate, endDate);
}

void checkBudgetWarning(int expenseDate = 0) {
    int startDate, endDate;
    double budget = getBudget(startDate, endDate);

    if (budget <= 0)
        return;

    double spent = getTotal("Expense", startDate, endDate);

    // Compare amounts rounded to paisas.
    long long spentPaisas = (long long)(spent * 100 + 0.5);
    long long budgetPaisas = (long long)(budget * 100 + 0.5);

    if (spentPaisas > budgetPaisas) {
        cout << "WARNING: You have exceeded your budget!\n";
        if (expenseDate >= startDate && expenseDate <= endDate)
            reviseBudget(budget, spent, startDate, endDate);
    }
    else if (spentPaisas == budgetPaisas)
        cout << "WARNING: You have reached your budget.\n";
}

// ----- Add income / expense -----
void addTransaction(string type) {
    double amount;
    string description, category = "Income";
    int date;

    if (!readAmount("Enter amount: ", amount))
        return;

    if (!readDescription(description))
        return;

    if (!readDate("Transaction date (YYYY-MM-DD or YYYY/MM/DD): ", date))
        return;

    if (type == "Expense") {
        int choice;
        cout << "1. Food\n2. Transport\n3. Education\n4. Other\n";

        if (!readChoice("Choose category: ", 1, 4, choice))
            return;

        category = categoryNames[choice - 1];
    }

    ofstream file("dated_transactions.txt", ios::app);
    file.precision(15);
    file << type << " " << amount << " " << category << " "
        << description << " " << date << endl;
    file.close();

    if (!file) {
        cout << "Could not save transaction.\n";
        return;
    }

    cout << type << " saved.\n";

    if (type == "Expense")
        checkBudgetWarning(date);
}

// ----- View -----
void viewAll() {
    ifstream file("dated_transactions.txt");
    string type, category, description;
    double amount;
    int date, count = 0;

    while (file >> type >> amount >> category >> description >> date) {
        count++;
        cout << count << ". " << formatDate(date) << " | " << type << " | "
            << amount << " | " << category << " | "
            << description << endl;
    }

    if (count == 0)
        cout << "No transactions found, or file unavailable.\n";
}

// ----- Summary -----
void showSummary() {
    double income = getTotal("Income", 0, 99999999);
    double expense = getTotal("Expense", 0, 99999999);
    int startDate, endDate;
    double budget = getBudget(startDate, endDate);

    cout << "\n--- All-Time Summary ---\n";
    cout << "Total Income:  " << income << endl;
    cout << "Total Expense: " << expense << endl;
    cout << "Balance:       " << income - expense << endl;

    if (budget > 0) {
        double spent = getTotal("Expense", startDate, endDate);

        cout << "\nBudget period: " << formatDate(startDate) << " to "
            << formatDate(endDate) << endl;
        cout << "Budget:        " << budget << endl;
        cout << "Period Expense:" << spent << endl;
        cout << "Budget Left:   " << budget - spent << endl;
        checkBudgetWarning();
    }
    else
        cout << "No budget set.\n";
}

// ----- Category totals -----
void showCategoryTotals() {
    double totals[4] = { 0, 0, 0, 0 };
    int startDate, endDate;
    double budget = getBudget(startDate, endDate);

    if (budget <= 0) {
        cout << "Set a budget period first.\n";
        return;
    }

    ifstream file("dated_transactions.txt");
    string type, category, description;
    double amount;
    int date;

    while (file >> type >> amount >> category >> description >> date) {
        if (type == "Expense" && date >= startDate && date <= endDate) {
            for (int i = 0; i < 4; i++)
                if (category == categoryNames[i])
                    totals[i] += amount;
        }
    }

    cout << "\n--- Category Totals ---\n";
    cout << "Period: " << formatDate(startDate) << " to "
        << formatDate(endDate) << endl;

    for (int i = 0; i < 4; i++)
        cout << categoryNames[i] << ": " << totals[i] << endl;
}

// ----- Clear -----
void clearAll() {
    int confirm;

    if (!readChoice("Clear all data? 1 = Yes, 0 = Cancel: ", 0, 1, confirm))
        return;

    if (confirm == 0)
        return;

    ofstream file1("dated_transactions.txt");
    ofstream file2("budget_period.txt");

    if (file1 && file2)
        cout << "All data cleared.\n";
    else
        cout << "Could not clear all files. Some data may be cleared.\n";
}

int main() {
    int choice;
    cout << fixed; // Display floating-point amounts in fixed-point notation.
    cout.precision(2);

    do {
        cout << "\n===== Student Expense Tracker =====\n";
        cout << "1. Set Budget\n";
        cout << "2. Add Income\n";
        cout << "3. Add Expense\n";
        cout << "4. View All Transactions\n";
        cout << "5. Summary\n";
        cout << "6. Category Totals\n";
        cout << "7. Clear All Data\n";
        cout << "0. Exit\n";

        if (!readChoice("Enter your choice: ", 0, 7, choice))
            break;

        switch (choice) {
        case 1: setBudget(); break;
        case 2: addTransaction("Income"); break;
        case 3: addTransaction("Expense"); break;
        case 4: viewAll(); break;
        case 5: showSummary(); break;
        case 6: showCategoryTotals(); break;
        case 7: clearAll(); break;
        case 0: cout << "Goodbye!\n"; break;
        }
    } while (choice != 0 && cin);

    return 0;
}
