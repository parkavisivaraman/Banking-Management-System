
#include "header.h"

int main(void)
{
    int choice;
    Customer *head = NULL;
    Customer *logged_customer = NULL;
    char confirm[10];
    read_result r;

    /* Load previously saved customers */
    head = load_customers();

    while (1)
    {
        printf("\n===== BANKING SYSTEM =====\n");
        printf("1. Create new account\n");
        printf("2. Update account details\n");
        printf("3. Delete account\n");
        printf("4. View an account\n");
        printf("5. Deposit money\n");
        printf("6. Withdraw money\n");
        printf("7. View all accounts\n");
        printf("8. Transaction history\n");
        printf("9. Save\n");
        printf("0. Exit\n");

        r = read_int_in_range("Enter choice (0-9): ", 0, 9, &choice);

        if (r == read_EOF)
        {
            printf("\nInput ended. Saving data...\n");
            if (save_customers(head))
                printf("Data saved successfully.\n");
            else
                printf("Data saving failed.\n");

            break;
        }

        switch (choice)
        {
            case 1:
                printf("Create account selected\n");
                head = create_customer(head);
                break;

            case 2:
                printf("Update account selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                    update_customer(logged_customer);

                break;

            case 3:
                printf("Delete account selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                {
                    printf("Are you sure? (y/n): ");
                    r = read_line(confirm, sizeof(confirm));

                    if (r == read_ok &&
                        (confirm[0] == 'y' || confirm[0] == 'Y') &&
                        confirm[1] == '\0')
                    {
                        delete_customer(&head, logged_customer);
                    }
                    else
                    {
                        printf("Account deletion cancelled.\n");
                    }
                }
                break;

            case 4:
                printf("View account selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                    display_one(head, logged_customer->acc_no);

                break;

            case 5:
                printf("Deposit selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                    deposit_amt(logged_customer);

                break;

            case 6:
                printf("Withdraw selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                    withdraw(logged_customer);

                break;

            case 7:
                printf("View all selected\n");
                display_all(head);
                break;

            case 8:
                printf("History selected\n");
                logged_customer = login(head);

                if (logged_customer != NULL)
                    transaction_history(logged_customer);

                break;

            case 9:
                printf("Saving data...\n");

                if (save_customers(head))
                    printf("Data saved successfully.\n");
                else
                    printf("Data saving failed.\n");

                break;

            case 0:
                printf("Saving data before exit...\n");

                if (save_customers(head))
                    printf("Data saved successfully.\n");
                else
                    printf("Data saving failed.\n");

                printf("Goodbye!\n");
                return 0;
        }
    }

    return 0;
}

