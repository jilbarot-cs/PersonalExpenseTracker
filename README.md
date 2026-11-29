# Personal Expense Tracker (C++)

## Project Description
Personal Expense Tracker is a C++ console application that helps users record and manage their daily expenses. It allows users to view spending, organize expenses by category, and track their overall spending.

## Features
- Add expenses with a name, category, and amount.
- View all recorded expenses.
- Calculate total spending.
- Display spending grouped by category.
- View average, highest, and lowest expenses.
- Save expenses to a file and load them when the program starts.
- Validate user input to prevent invalid entries.

## Technologies Used
- C++
- Structures
- Vectors
- Maps
- File Input and Output
- Functions
- Input Validation

## How to Run

Compile the program:

g++ -std=c++11 -Wall -Wextra main.cpp -o expense


Run the program:

## Example
If the user enters:

| Expense | Category | Amount |
|---|---|---:|
| Groceries | Food | $75.00 |
| Gas | Transportation | $40.00 |
| Lunch | Food | $15.00 |

The category summary displays:

- Food: $90.00
- Transportation: $40.00
- Grand Total: $130.00

## What I Learned
Through this project, I practiced using C++ structures, vectors, maps, functions, and file handling. I also learned how to validate user input and organize program functionality into separate functions.

## Future Improvements
- Add monthly expense reports.
- Allow users to delete or edit expenses.
- Add a monthly spending budget.
- Display spending trends over time.

## Program Output

Here is an example of the Personal Expense Tracker running:

![Personal Expense Tracker Output](expense-tracker.png)
![Personal Expense Tracker Output](expense-tracker2.png)
