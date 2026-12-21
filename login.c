
#include "header.h"

Customer *login(Customer *head)
{
    char acc_no[ACC_NO_LEN];
    char entered_pin[PIN_LEN+1];

    if (head == NULL)
    {
        printf("No accounts available.\n");
        return NULL;
    }

    printf("\n===== CUSTOMER LOGIN =====\n");

    if (read_required_text("Enter account number: ",
                           acc_no, ACC_NO_LEN) == read_EOF)
        return NULL;
    if (read_required_text("Enter PIN: ",
                       entered_pin, sizeof(entered_pin)) == read_EOF)
{
    return NULL;
}

    Customer *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->acc_no, acc_no) == 0 &&
            strcmp(temp->pin, entered_pin) == 0)
        {
            printf("\nLogin successful.\n");
            return temp;
        }

        temp = temp->next;
    }

    printf("\nInvalid account number or PIN.\n");
    return NULL;
}

