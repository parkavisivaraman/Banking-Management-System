
#include "header.h"

/* Read one text line from file */
static int read_file_text(FILE *fp, char *out, int size)
{
    int ch;
    int i = 0;

    /* Skip leftover newline characters */
    do
    {
        ch = fgetc(fp);
    } while(ch == '\n' || ch == '\r');

    if(ch == EOF)
        return 0;

    /* Read text until newline */
    do
    {
        if(i >= size - 1)
            return 0;

        out[i++] = (char)ch;
        ch = fgetc(fp);

    } while(ch != '\n' && ch != EOF);

    if(i > 0 && out[i - 1] == '\r')
        i--;

    out[i] = '\0';

    return 1;
}

/* Save customer and transaction details */
int save_customers(Customer *head)
{
    FILE *fp;
    Customer *temp;
    Transaction *t;
    int count = 0;
    int txn_count;

    fp = fopen("customers.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to open file.\n");
        return 0;
    }

    /* Count customers */
    temp = head;

    while(temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    fprintf(fp, "%d\n", count);

    temp = head;

    while(temp != NULL)
    {
        fprintf(fp, "%s\n", temp->name);
        fprintf(fp, "%s\n", temp->acc_no);
        fprintf(fp, "%s\n", temp->address);
        fprintf(fp, "%s\n", temp->ph_no);
        fprintf(fp, "%s\n", temp->email);
        fprintf(fp, "%.2lf\n", temp->balance);
        fprintf(fp, "%s\n", temp->DOB);
        fprintf(fp, "%s\n", temp->opening_date);
        fprintf(fp, "%d\n", temp->type);
        fprintf(fp, "%s\n", temp->pin);

        /* Count transactions */
        txn_count = 0;
        t = temp->trans;

        while(t != NULL)
        {
            txn_count++;
            t = t->next;
        }

        fprintf(fp, "%d\n", txn_count);

        /* Save transactions */
        t = temp->trans;

        while(t != NULL)
        {
            fprintf(fp, "%s\n", t->id);
            fprintf(fp, "%d\n", t->type);
            fprintf(fp, "%s\n", t->acc_no);
            fprintf(fp, "%.2lf\n", t->amount);
            fprintf(fp, "%.2lf\n", t->after_balance);
            fprintf(fp, "%ld\n", (long)t->timestamp);

            t = t->next;
        }

        temp = temp->next;
    }

    if(fclose(fp) != 0)
    {
        printf("File closing failed.\n");
        return 0;
    }

    printf("Customer data saved successfully.\n");
    return 1;
}


/* Free allocated customer and transaction nodes */
static void free_loaded_customers(Customer *head)
{
    while(head != NULL)
    {
        Customer *next_customer = head->next;
        Transaction *t = head->trans;

        while(t != NULL)
        {
            Transaction *next_transaction = t->next;
            free(t);
            t = next_transaction;
        }

        free(head);
        head = next_customer;
    }
}


/* Load customer and transaction details */
Customer *load_customers(void)
{
    FILE *fp;
    Customer *head = NULL;
    Customer *tail = NULL;
    Customer *cust;
    Transaction *txn;
    Transaction *txn_tail;
    int count, txn_count;
    int i, j, type;
    long timestamp;

    fp = fopen("customers.txt", "r");

    if(fp == NULL)
    {
        printf("No saved customer file found.\n");
        return NULL;
    }

    if(fscanf(fp, "%d", &count) != 1 || count < 0)
        goto error;

    for(i = 0; i < count; i++)
    {
        cust = calloc(1, sizeof(Customer));

        if(cust == NULL)
            goto error;

        if(!read_file_text(fp, cust->name, NAME_LEN) ||
           !read_file_text(fp, cust->acc_no, ACC_NO_LEN) ||
           !read_file_text(fp, cust->address, ADDR_LEN) ||
           !read_file_text(fp, cust->ph_no, PHONE_LEN) ||
           !read_file_text(fp, cust->email, EMAIL_LEN))
        {
            free(cust);
            goto error;
        }

        if(fscanf(fp, "%lf", &cust->balance) != 1 ||
           !read_file_text(fp, cust->DOB, DATE_LEN) ||
           !read_file_text(fp, cust->opening_date, DATE_LEN) ||
           fscanf(fp, "%d", &type) != 1 ||
           !read_file_text(fp, cust->pin, PIN_LEN))
        {
            free(cust);
            goto error;
        }

        cust->type = (account_type)type;

        if(fscanf(fp, "%d", &txn_count) != 1 || txn_count < 0)
        {
            free(cust);
            goto error;
        }

        cust->next = NULL;
        cust->trans = NULL;
        txn_tail = NULL;

        /* Load transaction history */
        for(j = 0; j < txn_count; j++)
        {
            txn = calloc(1, sizeof(Transaction));

            if(txn == NULL)
            {
                free(cust);
                goto error;
            }

            if(!read_file_text(fp, txn->id, TXN_ID_LEN) ||
               fscanf(fp, "%d", &type) != 1 ||
               !read_file_text(fp, txn->acc_no, ACC_NO_LEN) ||
               fscanf(fp, "%lf", &txn->amount) != 1 ||
               fscanf(fp, "%lf", &txn->after_balance) != 1 ||
               fscanf(fp, "%ld", &timestamp) != 1)
            {
                free(txn);
                free(cust);
                goto error;
            }

            txn->type = (transaction_type)type;
            txn->timestamp = (time_t)timestamp;
            txn->next = NULL;

            if(cust->trans == NULL)
                cust->trans = txn;
            else
                txn_tail->next = txn;

            txn_tail = txn;
        }

        if(head == NULL)
            head = cust;
        else
            tail->next = cust;

        tail = cust;
    }

    fclose(fp);

    printf("Customer data loaded successfully.\n");
    return head;

error:
    fclose(fp);
    free_loaded_customers(head);
    printf("Error: Saved file is incomplete or corrupted.\n");
    return NULL;
}

