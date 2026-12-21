
#include "header.h"

void display_one(Customer *head, const char *acc_no)
{
    Customer *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->acc_no, acc_no) == 0)
        {
            printf("\n========== ACCOUNT DETAILS ==========\n");

            printf("+----------------+----------------------+\n");
            printf("| Field          | Value                |\n");
            printf("+----------------+----------------------+\n");

            printf("| Name           | %-20s |\n", temp->name);
            printf("| Account No     | %-20s |\n", temp->acc_no);
            printf("| Address        | %-20.20s |\n", temp->address);
            printf("| Phone          | %-20s |\n", temp->ph_no);
            printf("| Email          | %-20s |\n", temp->email);
            printf("| PIN            | ****                 |\n");
            printf("| Balance        | %-20.2f |\n", temp->balance);
            printf("| DOB            | %-20s |\n", temp->DOB);

            printf("| Account Type   | %-20s |\n",
                   temp->type == savings ? "Savings" : "Current");

            printf("| Opening Date   | %-20s |\n", temp->opening_date);

            printf("+----------------+----------------------+\n");

            return;
        }

        temp = temp->next;
    }

    printf("Account not found.\n");
}


void display_all(Customer *head)
{
    Customer *temp = head;
    int count = 0;

    if (head == NULL)
    {
        printf("\nNo accounts available.\n");
        return;
    }

    printf("\n================ ALL ACCOUNTS ================\n");

    printf("%-15s %-20s %-15s %-12s %-15s\n",
           "Account No", "Name", "Phone", "Balance", "Opening Date");

    printf("--------------------------------------------------------------------------\n");

    while (temp != NULL)
    {
        printf("%-15s %-20.20s %-15s %-12.2f %-15s\n",
               temp->acc_no,
               temp->name,
               temp->ph_no,
               temp->balance,
               temp->opening_date);

        count++;

        temp = temp->next;
    }

    printf("--------------------------------------------------------------------------\n");

    printf("Total Accounts: %d\n", count);
}

