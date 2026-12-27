# Daily Expense Tracker (C)

## What the project does

The Daily Expense Tracker is a menu-driven C program for recording expenses and monitoring category-wise budgets during a monthly or other 1–31-day budget period.

It starts with four categories: **Food**, **Transport**, **Study**, and **Personal**. Users can set or update each category's budget, add more categories, record expenses, view all recorded expenses, and see each category's remaining budget.

When an expense is recorded, the program automatically adds its amount to the selected category's total spending. It displays a warning when spending reaches 80% of the category budget and an exceeded-budget alert when spending goes over the limit.

The program keeps data in memory while it is running. Expenses and budgets are not saved after the program exits.

## How to compile and run

You need a C compiler such as GCC.

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o expense_tracker
./expense_tracker
```

### Windows (MinGW GCC)

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o expense_tracker.exe
expense_tracker.exe
```

## Sample input and output

The following is an example session. User input is shown after each prompt.

```text
Welcome! Default categories have been created: Food, Transport, Study, Personal.

========== DAILY EXPENSE TRACKER ==========
1. Set/update category budget
2. Add a category
3. Add an expense
4. View all expenses
5. View category budget status
6. Exit
Choose an option (1-6): 1

Available categories:
  1. Food
  2. Transport
  3. Study
  4. Personal

Enter category name or number (or type ADD): Food
Enter budget limit for this period: 5000
Budget for Food set to 5000.00.

Choose an option (1-6): 3
Enter expense title: Groceries

Available categories:
  1. Food
  2. Transport
  3. Study
  4. Personal

Enter category name or number (or type ADD): Food
Enter expense amount: 4200
Enter day (1-31): 12
Expense recorded successfully.
WARNING: Food has used 84.0% of its budget.

Choose an option (1-6): 5

Category                 Budget        Spent    Remaining  Status
----------------------------------------------------------------------------
Food                    5000.00      4200.00       800.00  WARNING
Transport                  0.00         0.00         0.00  No budget set
Study                      0.00         0.00         0.00  No budget set
Personal                   0.00         0.00         0.00  No budget set

Choose an option (1-6): 6
Thank you for using the Daily Expense Tracker.
```

## Input validation and limits

- Expense amounts and budget limits must be zero or greater; negative values are rejected.
- Expense day must be a whole number from 1 through 31.
- Empty titles and category names are rejected.
- Unknown categories are not silently accepted. The user can select an existing category or type `ADD` to create one.
- Category names are limited to 19 characters; expense titles are limited to 39 characters.
- The program supports up to 50 categories and 1,000 expenses per run.
- A budget of zero is treated as “No budget set” to avoid division by zero.
