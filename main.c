#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_CATEGORIES 50
#define MAX_EXPENSES 1000
#define TITLE_LEN 40
#define CATEGORY_LEN 20
#define INPUT_LEN 256
#define WARNING_THRESHOLD 0.80f

typedef struct {
    char title[TITLE_LEN];
    char category[CATEGORY_LEN];
    float amount;
    int day; /* Day within the selected budget period: 1-31 */
} Expense;

typedef struct {
    char category[CATEGORY_LEN];
    float budgetLimit;
    float spent;
} CategoryBudget;

static CategoryBudget categories[MAX_CATEGORIES];
static Expense expenses[MAX_EXPENSES];
static int categoryCount = 0;
static int expenseCount = 0;

static int same_text(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

static void trim_newline(char *text) {
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
}

static void read_line(const char *prompt, char *buffer, size_t size) {
    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        if (strchr(buffer, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Discard any extra input. */
            }
            printf("Input is too long. Please try again.\n");
            continue;
        }

        trim_newline(buffer);
        if (buffer[0] == '\0') {
            printf("Input cannot be empty. Please try again.\n");
            continue;
        }
        return;
    }
}

static float read_nonnegative_float(const char *prompt) {
    char line[INPUT_LEN];
    char *end = NULL;
    float value;

    for (;;) {
        read_line(prompt, line, sizeof(line));
        errno = 0;
        value = strtof(line, &end);

        while (end != NULL && isspace((unsigned char)*end)) {
            ++end;
        }

        if (end == line || (end != NULL && *end != '\0') ||
            errno == ERANGE || value != value || value < 0.0f) {
            printf("Please enter a valid amount that is zero or greater.\n");
            continue;
        }
        return value;
    }
}

static int read_day(void) {
    char line[INPUT_LEN];
    char *end = NULL;
    long day;

    for (;;) {
        read_line("Enter day (1-31): ", line, sizeof(line));
        errno = 0;
        day = strtol(line, &end, 10);

        while (end != NULL && isspace((unsigned char)*end)) {
            ++end;
        }

        if (end == line || (end != NULL && *end != '\0') ||
            errno == ERANGE || day < 1 || day > 31) {
            printf("Invalid day. Enter a whole number from 1 to 31.\n");
            continue;
        }
        return (int)day;
    }
}

static int find_category(const char *name) {
    int i;
    for (i = 0; i < categoryCount; ++i) {
        if (same_text(categories[i].category, name)) {
            return i;
        }
    }
    return -1;
}

static void list_categories(void) {
    int i;
    if (categoryCount == 0) {
        printf("No categories have been added yet.\n");
        return;
    }

    printf("\nAvailable categories:\n");
    for (i = 0; i < categoryCount; ++i) {
        printf("  %d. %s\n", i + 1, categories[i].category);
    }
}

static int add_category(void) {
    char name[INPUT_LEN];
    char storedName[CATEGORY_LEN];

    if (categoryCount >= MAX_CATEGORIES) {
        printf("Category limit reached.\n");
        return -1;
    }

    read_line("Enter new category name: ", name, sizeof(name));
    if (strlen(name) >= CATEGORY_LEN) {
        printf("Category name must be shorter than %d characters.\n", CATEGORY_LEN);
        return -1;
    }
    if (find_category(name) >= 0) {
        printf("That category already exists.\n");
        return find_category(name);
    }

    snprintf(storedName, sizeof(storedName), "%s", name);
    snprintf(categories[categoryCount].category,
             sizeof(categories[categoryCount].category), "%s", storedName);
    categories[categoryCount].budgetLimit = 0.0f;
    categories[categoryCount].spent = 0.0f;

    printf("Category '%s' added. Set its budget using option 1.\n",
           categories[categoryCount].category);
    return categoryCount++;
}

static int choose_category(void) {
    char input[INPUT_LEN];
    int index;

    for (;;) {
        list_categories();
        read_line("\nEnter category name or number (or type ADD): ",
                  input, sizeof(input));

        if (same_text(input, "ADD")) {
            index = add_category();
            if (index >= 0) {
                return index;
            }
            continue;
        }

        index = find_category(input);
        if (index >= 0) {
            return index;
        }

        /* Also accept a displayed category number. */
        {
            char *end = NULL;
            long choice = strtol(input, &end, 10);
            if (end != input && *end == '\0' &&
                choice >= 1 && choice <= categoryCount) {
                return (int)choice - 1;
            }
        }

        printf("Unknown category. Choose an existing category or type ADD.\n");
    }
}

static void set_category_budget(void) {
    int index;
    float budget;

    if (categoryCount == 0) {
        printf("No categories yet. Add one first.\n");
        if (add_category() < 0) {
            return;
        }
    }

    index = choose_category();
    budget = read_nonnegative_float("Enter budget limit for this period: ");
    categories[index].budgetLimit = budget;

    printf("Budget for %s set to %.2f.\n",
           categories[index].category, categories[index].budgetLimit);
}

static void add_expense(void) {
    char title[INPUT_LEN];
    int index;
    float amount;
    int day;

    if (expenseCount >= MAX_EXPENSES) {
        printf("Expense limit reached. No more expenses can be recorded.\n");
        return;
    }
    if (categoryCount == 0) {
        printf("No categories exist. Add a category first.\n");
        if (add_category() < 0) {
            return;
        }
    }

    read_line("Enter expense title: ", title, sizeof(title));
    if (strlen(title) >= TITLE_LEN) {
        printf("Title must be shorter than %d characters. Expense not added.\n",
               TITLE_LEN);
        return;
    }

    index = choose_category();
    amount = read_nonnegative_float("Enter expense amount: ");
    day = read_day();

    snprintf(expenses[expenseCount].title,
             sizeof(expenses[expenseCount].title), "%s", title);
    snprintf(expenses[expenseCount].category,
             sizeof(expenses[expenseCount].category), "%s",
             categories[index].category);
    expenses[expenseCount].amount = amount;
    expenses[expenseCount].day = day;

    categories[index].spent += amount;
    ++expenseCount;

    printf("Expense recorded successfully.\n");
    if (categories[index].budgetLimit > 0.0f) {
        float ratio = categories[index].spent / categories[index].budgetLimit;
        if (ratio >= 1.0f) {
            printf("ALERT: %s has exceeded its budget by %.2f!\n",
                   categories[index].category,
                   categories[index].spent - categories[index].budgetLimit);
        } else if (ratio >= WARNING_THRESHOLD) {
            printf("WARNING: %s has used %.1f%% of its budget.\n",
                   categories[index].category, ratio * 100.0f);
        }
    } else {
        printf("Tip: Set a budget for %s to enable budget alerts.\n",
               categories[index].category);
    }
}

static void view_expenses(void) {
    int i;
    float total = 0.0f;

    if (expenseCount == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("\n%-4s %-25s %-18s %10s %5s\n",
           "No.", "Title", "Category", "Amount", "Day");
    printf("-----------------------------------------------------------------------\n");
    for (i = 0; i < expenseCount; ++i) {
        printf("%-4d %-25.25s %-18.18s %10.2f %5d\n",
               i + 1, expenses[i].title, expenses[i].category,
               expenses[i].amount, expenses[i].day);
        total += expenses[i].amount;
    }
    printf("-----------------------------------------------------------------------\n");
    printf("Total expenses: %.2f\n", total);
}

static void view_budget_status(void) {
    int i;

    if (categoryCount == 0) {
        printf("No categories have been added yet.\n");
        return;
    }

    printf("\n%-18s %12s %12s %12s  %s\n",
           "Category", "Budget", "Spent", "Remaining", "Status");
    printf("----------------------------------------------------------------------------\n");

    for (i = 0; i < categoryCount; ++i) {
        float remaining = categories[i].budgetLimit - categories[i].spent;
        const char *status;

        if (categories[i].budgetLimit <= 0.0f) {
            status = "No budget set";
        } else if (categories[i].spent > categories[i].budgetLimit) {
            status = "EXCEEDED";
        } else if (categories[i].spent >=
                   categories[i].budgetLimit * WARNING_THRESHOLD) {
            status = "WARNING";
        } else {
            status = "Safe";
        }

        printf("%-18.18s %12.2f %12.2f %12.2f  %s\n",
               categories[i].category, categories[i].budgetLimit,
               categories[i].spent, remaining, status);
    }
}

static void show_menu(void) {
    printf("\n========== DAILY EXPENSE TRACKER ==========\n");
    printf("1. Set/update category budget\n");
    printf("2. Add a category\n");
    printf("3. Add an expense\n");
    printf("4. View all expenses\n");
    printf("5. View category budget status\n");
    printf("6. Exit\n");
}

static void initialize_categories(void) {
    const char *defaults[] = {"Food", "Transport", "Study", "Personal"};
    size_t i;

    for (i = 0; i < sizeof(defaults) / sizeof(defaults[0]); ++i) {
        snprintf(categories[categoryCount].category,
                 sizeof(categories[categoryCount].category), "%s", defaults[i]);
        categories[categoryCount].budgetLimit = 0.0f;
        categories[categoryCount].spent = 0.0f;
        ++categoryCount;
    }
}

int main(void) {
    char choiceText[INPUT_LEN];
    char *end = NULL;
    long choice;

    initialize_categories();
    printf("Welcome! Default categories have been created: "
           "Food, Transport, Study, Personal.\n");

    for (;;) {
        show_menu();
        read_line("Choose an option (1-6): ", choiceText, sizeof(choiceText));
        errno = 0;
        choice = strtol(choiceText, &end, 10);

        if (end == choiceText || *end != '\0' || errno == ERANGE) {
            printf("Invalid menu choice. Enter a number from 1 to 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                set_category_budget();
                break;
            case 2:
                add_category();
                break;
            case 3:
                add_expense();
                break;
            case 4:
                view_expenses();
                break;
            case 5:
                view_budget_status();
                break;
            case 6:
                printf("Thank you for using the Daily Expense Tracker.\n");
                return EXIT_SUCCESS;
            default:
                printf("Invalid menu choice. Enter a number from 1 to 6.\n");
        }
    }
}
