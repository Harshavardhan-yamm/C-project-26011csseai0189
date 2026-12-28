#include <stdio.h>
#include <string.h>

struct Expense {
    char title[40];
    char category[20];
    float amount;
    int day;
};

struct CategoryBudget {
    char category[20];
    float budgetLimit;
    float spent;
};

int main() {
    struct CategoryBudget cats[10] = {
        {"Food", 3000, 0},
        {"Transport", 1500, 0},
        {"Study", 2000, 0},
        {"Personal", 1500, 0}
    };
    int catCount = 4;

    struct Expense expenses[50];
    int expCount = 0;
    int choice;

    while (1) {
        printf("\n1. Set Budget  2. Add Expense  3. Summary  4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[20];
            float limit;
            int found = -1;

            printf("Category: ");
            scanf("%19s", name);
            printf("Budget limit: ");
            scanf("%f", &limit);

            if (limit < 0) {
                printf("Limit cannot be negative.\n");
                continue;
            }

            for (int i = 0; i < catCount; i++) {
                if (strcmp(cats[i].category, name) == 0) {
                    found = i;
                }
            }

            if (found != -1) {
                cats[found].budgetLimit = limit;
            } else {
                strcpy(cats[catCount].category, name);
                cats[catCount].budgetLimit = limit;
                cats[catCount].spent = 0;
                catCount++;
            }
            printf("Budget saved.\n");
        } else if (choice == 2) {
            struct Expense e;
            int found = -1;

            printf("Title (no spaces): ");
            scanf("%39s", e.title);
            printf("Category: ");
            scanf("%19s", e.category);

            for (int i = 0; i < catCount; i++) {
                if (strcmp(cats[i].category, e.category) == 0) {
                    found = i;
                }
            }

            if (found == -1) {
                printf("Unknown category. Pick a valid one or add it in option 1.\n");
                continue;
            }

            printf("Amount: ");
            scanf("%f", &e.amount);
            if (e.amount < 0) {
                printf("Amount cannot be negative.\n");
                continue;
            }

            printf("Day (1-31): ");
            scanf("%d", &e.day);
            if (e.day < 1 || e.day > 31) {
                printf("Day must be 1 to 31.\n");
                continue;
            }

            expenses[expCount++] = e;
            cats[found].spent += e.amount;

            if (cats[found].spent > cats[found].budgetLimit) {
                printf("ALERT: %s exceeded budget!\n", e.category);
            } else if (cats[found].spent >= 0.8f * cats[found].budgetLimit) {
                printf("WARNING: %s is near budget limit.\n", e.category);
            }
        } else if (choice == 3) {
            for (int i = 0; i < catCount; i++) {
                float rem = cats[i].budgetLimit - cats[i].spent;
                printf("%s | Spent: %.2f | Remaining: %.2f",
                       cats[i].category, cats[i].spent, rem);
                if (cats[i].spent > cats[i].budgetLimit) {
                    printf(" [EXCEEDED]");
                }
                printf("\n");
            }
        } else if (choice == 4) {
            break;
        }
    }

    return 0;
}
