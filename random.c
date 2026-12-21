#include "header.h" 
int get_random_byte(void)
{
        FILE *fp=fopen("/dev/urandom", "rb");
        if(fp!=NULL)
        {
                unsigned char b;
                size_t byte=fread(&b,1,1,fp);
        fclose(fp);
        if(byte==1)
                return b;
        }
        return rand()%256;


}
void random_digits(char *out,int count)
{
        for(int i=0;i<count;i++)
        {
        out[i]=get_random_byte()%10+'0';
        }
        out[count]='\0';
}
void account_digits(char *out)
{
	strcpy(out,ACCOUNT_PREFIX);
	random_digits(out + ACCOUNT_PREFIX_LEN,ACCOUNT_DIGITS);
}
void pin(char *out)
{
	do
	{
	random_digits(out,PIN_DIGITS);
	}
	while(out[0]==0);
}
void txn_id_digits(char *out)
{
    out[0] = get_random_byte() % 9 + 1 + '0'; 
    random_digits(out + 1, TXN_ID_DIGITS- 1);     
}
int account_exists(Customer *head, const char *acc_no)
{
    Customer *cur = head;                    /* start at the first customer */

    while (cur != NULL)                      /* until the end of the chain */
    {
        if (strcmp(cur->acc_no, acc_no) == 0)
            return 1;                        /* found: this number is taken */
        cur = cur->next;                     /* move to the next customer */
    }
    return 0;                                /* not found (also when the list is empty) */
}


