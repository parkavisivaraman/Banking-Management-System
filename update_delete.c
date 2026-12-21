#include "header.h"
void update_customer(Customer *cust)
{
	int choice;
    read_result result;
    if(cust == NULL)
    {
        printf("Invalid Customer\n");
        return;
    }

    printf("\nUpdate Account Details\n");
    printf("1. Update Name\n");
    printf("2. Update Address\n");
    printf("3. Update Phone Number\n");
    printf("4. Update Email\n");
    printf("0. Back\n");
    result = read_int_in_range("Enter choice: ", 0, 4, &choice);

        if(result == read_EOF)
            return;
	while(1)
	{
        switch(choice)
        {
            case 1:
                if(read_required_text("Enter new name: ",
                    cust->name, NAME_LEN) == read_ok)
		{
                    printf("Name updated successfully.\n");
		    return;
		}
                break;

            case 2:
                if(read_required_text("Enter new address: ",
                    cust->address, ADDR_LEN) == read_ok)
		{
                    printf("Address updated successfully.\n");
		    return;
		}
                break;

            case 3:
                if(read_ph_no("Enter new phone number: ",
                    cust->ph_no) == read_ok)
		{
                    printf("Phone updated successfully.\n");
		    return;
		}
                break;

            case 4:
                if(read_email("Enter new email: ",
                    cust->email) == read_ok)
		{
                    printf("Email updated successfully.\n");
		    return;
		}
                break;

            case 0:
                return;
       }
     }
}
void delete_customer(Customer **head, Customer *cust)
{
    Customer *temp;
    Customer *prev = NULL;

    if(head == NULL || *head == NULL || cust == NULL)
    {
        printf("Invalid Customer\n");
        return;
    }

    temp = *head;

    while(temp != NULL && temp != cust)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Customer not found.\n");
        return;
    }

    if(prev == NULL)
        *head = temp->next;
    else
        prev->next = temp->next;

    /* Free transaction history */
    Transaction *t = temp->trans;

    while(t != NULL)
    {
        Transaction *next = t->next;
        free(t);
        t = next;
    }

    free(temp);

    printf("Account deleted successfully.\n");
}
