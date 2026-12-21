#ifndef HEADER_H
#define HEADER_H
#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include<string.h>
#include<ctype.h>
#define NAME_LEN     50
#define ADDR_LEN     100
#define EMAIL_LEN    50
#define ACC_NO_LEN   15
#define PHONE_LEN    15
#define DATE_LEN     15
#define MAX_AMOUNT 1000000.00
#define MIN_YEAR 1900
#define ACCOUNT_PREFIX "1000"
#define ACCOUNT_PREFIX_LEN 4
#define ACCOUNT_DIGITS 6
#define PIN_DIGITS 4
#define TXN_ID_DIGITS 6
#define PIN_LEN (PIN_DIGITS+1)
#define TXN_ID_LEN (TXN_ID_DIGITS+1)
typedef enum{
	savings,
	current
}account_type;
typedef enum{
	WITHDRAWAL,
	DEPOSIT
}transaction_type;
typedef enum{
	read_EOF,
	read_ok,
	read_too_long
}read_result;
typedef struct transaction {
    char id[TXN_ID_LEN];   
    transaction_type  type;
    char acc_no[ACC_NO_LEN];
    double amount;
    double after_balance;
    time_t timestamp;
    struct transaction *next;
} Transaction;
typedef struct customer{
	char name[NAME_LEN];
	char acc_no[ACC_NO_LEN];
	char address[ADDR_LEN];
	char ph_no[PHONE_LEN];
	char email[EMAIL_LEN];
	double balance;
	char DOB[DATE_LEN];
	char opening_date[DATE_LEN];
	account_type type;
	struct customer *next;
	struct transaction *trans;
	char pin[PIN_LEN];
}Customer;
read_result read_required_text(const char *prompt, char *out, int size);
read_result read_line(char*,int);
void clean_text(char *);
read_result read_int_in_range(const char *prompt, int min, int max, int *out);
read_result read_ph_no(const char *prompt,char* out);
read_result read_amount(const char *prompt, double *out);
read_result read_email(const char *prompt, char *out);
read_result read_dob(const char *prompt,char *out);
int is_leap(int year);
int days_in_month(int month, int year);
read_result acc_type(const char *prompt, account_type *out);
int get_random_byte(void);
void random_digits(char *out,int count);
void account_digits(char *out);
void pin(char *out);
void txn_id_digits(char *out);
Customer *create_customer(Customer *head);
int account_exists(Customer *head, const char *acc_no);
Customer *login(Customer *head);
void display_one(Customer *head, const char *acc_no);
void display_all(Customer *head);
void deposit_amt(Customer *cust);
int add_transaction(Customer *cust, transaction_type type, double amount);
void withdraw(Customer *cust);
void transaction_history(Customer *cust);
void update_customer(Customer *cust);
void delete_customer(Customer **head, Customer *cust);
int save_customers(Customer *head);
Customer *load_customers(void);
#endif

