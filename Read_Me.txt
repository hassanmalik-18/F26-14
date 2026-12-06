STUDENT EXPENSE TRACKER
Programming Fundamentals | Fall 2026

Project overview
----------------
This C++ console program records income and expenses, sets a spending
budget for a selected date range, and saves the data between runs.
The Summary option shows the all-time balance and spending within the
budget period. Category Totals shows spending for Food, Transport,
Education, and Other during that period.

Build and run in Visual Studio
------------------------------
1. Extract the ZIP. Use Visual Studio with the Desktop development
   with C++ workload installed.
2. Create an Empty Project in C++. In Solution Explorer, right-click
   Source Files, choose Add > Existing Item, and add Project.cpp.
3. Copy both data files into the folder containing the .vcxproj file.
   In Project Properties > Configuration Properties > Debugging, set
   Working Directory to $(ProjectDir) so the program finds both files.
4. Select Build > Build Solution. Press Ctrl+F5 to run the program.

Using the tracker
-----------------
Choose 1 to set a budget. Choose 2 to add income or 3 to add an expense.
Enter dates as YYYY-MM-DD or YYYY/MM/DD. For example, enter
2026-01-04 or 2026/01/04 for January 4, 2026. Use the same separator
throughout a date. The console displays saved dates as YYYY-MM-DD.
Use a one-word description such as Lunch or Bus_ticket.
Choose 4 to view transactions, 5 for the summary, or 6 for category totals.
Choose 7 to clear both data files after confirmation, or 0 to exit.

Budget warnings and revisions
-----------------------------
The tracker counts expenses dated from the budget's start date through
its end date, including both dates. When spending reaches the budget,
it displays a warning. If a newly saved expense for that period puts
spending over the limit, the tracker shows the current budget and total
spent, then offers a revision.

Enter 1 to set a new total spending limit for the same period or 0 to
keep the current limit. The expense is saved either way. To set a budget
for a different period, use option 1 (Set Budget) from the main menu.

Files
-----
Project.cpp contains the complete program, including the menu,
input validation, file handling, and calculations.

budget_period.txt stores the budget amount, start date, and end date
on one line. Saving a new budget replaces the previous one.

dated_transactions.txt stores one transaction per line in this order:
type, amount, category, description, and date. Adding a transaction
appends a new line to the file.

Both data files store dates as YYYYMMDD (for example, 20260104).
The program converts the date you type to that format when saving.

The program creates either data file if it is missing when it first
saves the corresponding data.

Team contributions
------------------
Yahya Zeeshan (26L-3074)
1. Main menu - Displays the available actions and returns to the menu
   after an action is completed.
2. Set a budget - Saves a spending limit and its start and end dates.
3. Add an expense - Records the amount, description, date, and category.
4. View recorded expenses - Displays saved expenses in a readable list
   alongside recorded income.

Hassan Shahid Malik (26L-3070)
5. Spending summary - Calculates total spending, spending within the
   budget period, and the remaining budget.
6. Category-wise totals - Shows spending by category during the budget
   period.
7. Budget warning - Alerts users when they reach or exceed the limit
   and offers to revise it after an expense puts them over budget.
8. Input validation - Rejects invalid menu choices, non-positive
   amounts, invalid dates, and descriptions that break the input rules.
