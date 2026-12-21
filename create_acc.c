#include "header.h"
Customer *create_customer(Customer *head)
{
    char txn_id[TXN_ID_LEN];

    /* 1. one zeroed customer, and check that it worked */
    Customer *cust = calloc(1, sizeof(Customer));
    if (cust == NULL)
    {
        printf("Memory allocation failed.\n");
        return head;
    }

    printf("\n===== CREATE ACCOUNT =====\n\n");

    /* 2. read every field straight into the new customer */
    if (read_required_text("Enter name: ", cust->name, NAME_LEN) == read_EOF)
        goto cancelled;
    if (read_required_text("Enter address: ", cust->address, ADDR_LEN) == read_EOF)
        goto cancelled;
    if (read_ph_no("Enter phone (10 digits): ", cust->ph_no) == read_EOF)
        goto cancelled;
    if (read_email("Enter email: ", cust->email) == read_EOF)
        goto cancelled;
    if (read_dob("Enter date of birth (DD/MM/YYYY): ", cust->DOB) == read_EOF)
        goto cancelled;
    if (acc_type("Enter choice (1-2): ", &cust->type) == read_EOF)
        goto cancelled;
    if (read_amount("Enter opening amount: ", &cust->balance) == read_EOF)
        goto cancelled;

    /* 3. values the program makes by itself */
    do
    {
        account_digits(cust->acc_no);
    } while (account_exists(head, cust->acc_no));    /* repeat while taken */

    pin(cust->pin);
    txn_id_digits(txn_id);

    time_t now = time(NULL);
    strftime(cust->opening_date, DATE_LEN, "%d/%m/%Y", localtime(&now));

    /* 4. add the new customer to the END of the list */
    if (head == NULL)
    {
        head = cust;                         /* first customer becomes the head */
    }
    else
    {
        Customer *last = head;
        while (last->next != NULL)           /* walk to the last customer */
            last = last->next;
        last->next = cust;
    }

    /* 5. show the details, the PIN appears only here */
    printf("\n===== ACCOUNT CREATED =====\n");
    printf("Name           : %s\n", cust->name);
    printf("Address        : %s\n", cust->address);
    printf("Phone          : %s\n", cust->ph_no);
    printf("Email          : %s\n", cust->email);
    printf("DOB            : %s\n", cust->DOB);
    printf("Account type   : %s\n", cust->type == savings ? "Savings" : "Current");
    printf("Account number : %s\n", cust->acc_no);
    printf("PIN            : %s   (remember it, it is shown only once)\n", cust->pin);
    printf("Balance        : %.2f\n", cust->balance);
    printf("Opened on      : %s\n", cust->opening_date);
    printf("Opening txn ID : %s\n", txn_id);

    return head;    /* 6. give the head back */

cancelled:
    printf("\nInput ended. Account not created.\n");
    free(cust);                              /* nothing is leaked */
    return head;
}
