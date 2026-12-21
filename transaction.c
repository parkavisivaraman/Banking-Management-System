#include "header.h"
void deposit_amt(Customer *cust)
{
double amount;
if(cust==NULL)
{
	printf("Invalid Customer\n");
	return ;
}
if(read_amount("Enter Deposit amount:\n",&amount)==read_EOF)
return;
double old_bal=cust->balance;
double new_bal=old_bal+amount;
if(new_bal>MAX_AMOUNT)
{
	printf("Max amount limited\n");
	return;
}
cust->balance = new_bal;

if(add_transaction(cust,DEPOSIT, amount) == 0)
{
    cust->balance = old_bal;
    printf("Transaction failed. Deposit cancelled.\n");
    return;
}

printf("Deposit successful!\n");
printf("Current Balance: %.2lf\n", cust->balance);
}
void withdraw(Customer *cust)
{
    double amount;
    double old_bal, new_bal;

    if(cust == NULL)
    {
        printf("Invalid Customer\n");
        return;
    }

    if(read_amount("Enter Withdrawal Amount: ", &amount) == read_EOF)
        return;

    old_bal = cust->balance;

    if(amount > old_bal)
    {
        printf("Insufficient balance!\n");
        return;
    }

    new_bal = old_bal - amount;
    cust->balance = new_bal;

    if(add_transaction(cust, WITHDRAWAL, amount) == 0)
    {
        cust->balance = old_bal;
        printf("Transaction failed. Withdrawal cancelled.\n");
    	return;
    }
    printf("Withdrawal successful!\n");
    printf("Current Balance: %.2lf\n", cust->balance);
}
void transaction_history(Customer *cust)
{
    Transaction *temp;

    if(cust == NULL)
    {
        printf("Invalid Customer\n");
        return;
    }

    if(cust->trans == NULL)
    {
        printf("No transactions found.\n");
        return;
    }

    temp = cust->trans;

    printf("\n========== TRANSACTION HISTORY ==========\n");
    printf("Transaction ID   Type          Amount       Balance\n");

    while(temp != NULL)
    {
        printf("%-16s ", temp->id);

        if(temp->type == DEPOSIT)
            printf("%-13s ", "Deposit");
        else
            printf("%-13s ", "Withdrawal");

        printf("%-12.2lf %.2lf\n",
               temp->amount,
               temp->after_balance);

        temp = temp->next;
    }
}
int add_transaction(Customer *cust, transaction_type type, double amount)
{
    Transaction *new_trans;
    Transaction *temp;

    if (cust == NULL)
        return 0;

    new_trans = calloc(1, sizeof(Transaction));

    if (new_trans == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    txn_id_digits(new_trans->id);

    new_trans->type = type;
    strcpy(new_trans->acc_no, cust->acc_no);
    new_trans->amount = amount;
    new_trans->after_balance = cust->balance;
    new_trans->timestamp = time(NULL);
    new_trans->next = NULL;
    if (cust->trans == NULL)
    {
        cust->trans = new_trans;
    }
    else
    {
        temp = cust->trans;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = new_trans;
    }

    return 1;
}


