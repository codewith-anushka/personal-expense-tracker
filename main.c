
#include <stdio.h>
#include <string.h>

#define MAX 100

int main()
{
    int choice = 0;
    int count = 0;
    int i, found, deleteNo;

    char expenseNames[MAX][50];
    char categories[MAX][30];
    char searchName[50];
    char searchCategory[30];

    double amounts[MAX];
    double total;

    FILE *fp;

    // LOAD PREVIOUS EXPENSES
    fp = fopen("expenses.txt", "r");

    if (fp != NULL)
    {
        while (count < MAX &&
               fscanf(fp, " %49[^|]|%29[^|]|%lf",
                      expenseNames[count],
                      categories[count],
                      &amounts[count]) == 3)
        {
            count++;
        }

        fclose(fp);
    }

    while (choice != 7)
    {
        printf("\n====================================\n");
        printf("       PERSONAL EXPENSE TRACKER\n");
        printf("====================================\n");

        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Delete an Expense\n");
        printf("5. Search an Expense\n");
        printf("6. Category-wise Expenses\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        // ADD EXPENSE
        if (choice == 1)
        {
            if (count < MAX)
            {
                printf("\nEnter expense name: ");
                scanf(" %49[^\n]", expenseNames[count]);

                printf("Enter category: ");
                scanf(" %29[^\n]", categories[count]);

                printf("Enter amount: Rs. ");
                scanf("%lf", &amounts[count]);

                count++;

                // Save all expenses
                fp = fopen("expenses.txt", "w");

                if (fp != NULL)
                {
                    for (i = 0; i < count; i++)
                    {
                        fprintf(fp, "%s|%s|%.2lf\n",
                                expenseNames[i],
                                categories[i],
                                amounts[i]);
                    }

                    fclose(fp);
                    printf("\nExpense added successfully!\n");
                }
                else
                {
                    count--;
                    printf("\nError saving expense!\n");
                }
            }
            else
            {
                printf("\nExpense storage is full!\n");
            }
        }

        // VIEW EXPENSES
        else if (choice == 2)
        {
            if (count == 0)
            {
                printf("\nNo expenses recorded yet.\n");
            }
            else
            {
                printf("\n========== YOUR EXPENSES ==========\n");

                for (i = 0; i < count; i++)
                {
                    printf("\nExpense Number: %d\n", i + 1);
                    printf("Name: %s\n", expenseNames[i]);
                    printf("Category: %s\n", categories[i]);
                    printf("Amount: Rs. %.2lf\n", amounts[i]);
                }
            }
        }

        // TOTAL EXPENSES
        else if (choice == 3)
        {
            total = 0;

            for (i = 0; i < count; i++)
            {
                total += amounts[i];
            }

            printf("\nTotal Expenses: Rs. %.2lf\n", total);
        }

        // DELETE EXPENSE
        else if (choice == 4)
        {
            if (count == 0)
            {
                printf("\nNo expenses available to delete.\n");
            }
            else
            {
                printf("\nEnter expense number to delete: ");
                scanf("%d", &deleteNo);

                if (deleteNo >= 1 && deleteNo <= count)
                {
                    for (i = deleteNo - 1; i < count - 1; i++)
                    {
                        strcpy(expenseNames[i], expenseNames[i + 1]);
                        strcpy(categories[i], categories[i + 1]);
                        amounts[i] = amounts[i + 1];
                    }

                    count--;

                    fp = fopen("expenses.txt", "w");

                    if (fp != NULL)
                    {
                        for (i = 0; i < count; i++)
                        {
                            fprintf(fp, "%s|%s|%.2lf\n",
                                    expenseNames[i],
                                    categories[i],
                                    amounts[i]);
                        }

                        fclose(fp);
                        printf("\nExpense deleted successfully!\n");
                    }
                    else
                    {
                        printf("\nError updating expense file!\n");
                    }
                }
                else
                {
                    printf("\nInvalid expense number!\n");
                }
            }
        }

        // SEARCH EXPENSE
        else if (choice == 5)
        {
            found = 0;

            printf("\nEnter expense name to search: ");
            scanf(" %49[^\n]", searchName);

            for (i = 0; i < count; i++)
            {
                if (strcmp(expenseNames[i], searchName) == 0)
                {
                    printf("\nExpense Found!\n");
                    printf("Name: %s\n", expenseNames[i]);
                    printf("Category: %s\n", categories[i]);
                    printf("Amount: Rs. %.2lf\n", amounts[i]);

                    found = 1;
                }
            }

            if (found == 0)
            {
                printf("\nExpense not found.\n");
            }
        }

        // CATEGORY-WISE TOTAL
        else if (choice == 6)
        {
            printf("\nEnter category name: ");
            scanf(" %29[^\n]", searchCategory);

            total = 0;
            found = 0;

            for (i = 0; i < count; i++)
            {
                if (strcmp(categories[i], searchCategory) == 0)
                {
                    total += amounts[i];
                    found = 1;
                }
            }

            if (found == 1)
            {
                printf("\nTotal spending in %s: Rs. %.2lf\n",
                       searchCategory, total);
            }
            else
            {
                printf("\nNo expenses found in this category.\n");
            }
        }

        // EXIT
        else if (choice == 7)
        {
            printf("\nThank you for using Personal Expense Tracker!\n");
        }

        else
        {
            printf("\nInvalid choice! Please select 1 to 7.\n");
        }
    }

    return 0;
}
