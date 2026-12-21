#include "header.h"
#include <ctype.h>
read_result r;
read_result read_line(char* buf,int size)
{
	if(fgets(buf,size,stdin)==NULL){
		buf[0]='\0';
		return read_EOF;
	}
	char *nl=strchr(buf,'\n');
	if(nl!=NULL)
	{
		*nl='\0';
		return read_ok;
	}
	int c;
	while((c=getchar())!='\n'&&c!=EOF){
	}
	return read_too_long;
}
void clean_text(char *buf)
{
    char s[ADDR_LEN];
    int i, j = 0;

    /* 1. skip the spaces at the start */
    for (i = 0; buf[i] == ' '; i++);

    /* 2. copy, skipping extra spaces between words */
    while (buf[i] != '\0')
    {
        if (buf[i] == ' ' && j > 0 && s[j - 1] == ' ')
            i++;
        else
        {
            s[j] = buf[i];
            i++;
            j++;
        }
    }
    s[j] = '\0';

    /* 3. remove the space at the end */
    while (j > 0 && s[j - 1] == ' ')
    {
        j--;
        s[j] = '\0';
    }

    /* 4. put the clean text back into buf */
    strcpy(buf, s);
}
read_result read_int_in_range(const char *prompt, int min, int max, int *out)
{
    char buf[20];

    while (1)
    {
        printf("%s", prompt);

        r = read_line(buf, sizeof(buf));

        if (r == read_EOF)
            return read_EOF;

        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        clean_text(buf);

        char *end;
        long value = strtol(buf, &end, 10); /* converts the digits at the start; end points to where it stopped */

        if (end == buf || *end != '\0')
        {
            printf("Please enter a number.\n");
            continue;
        }

        if (value < min || value > max)
        {
            printf("Enter a number from %d to %d.\n", min, max);
            continue;
        }

        *out = (int)value;
        return read_ok;
    }
}
read_result read_required_text(const char *prompt, char *out, int size)
{
    while (1)
    {
        printf("%s", prompt);

        r = read_line(out, size);

        if (r == read_EOF)
            return read_EOF;

        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        clean_text(out);

        if (out[0] == '\0')
        {
            printf("This field cannot be empty.\n");
            continue;
        }

        return read_ok;
    }
}
read_result read_ph_no(const char *prompt,char* out)
{
    char buf[20];
    while (1)
    {
        printf("%s", prompt);

        r = read_line(buf, sizeof(buf));

        if (r == read_EOF)
            return read_EOF;

        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        clean_text(buf);
	if(strlen(buf)!=10)
	{
		printf("Phone must be 10 digits.\n");
		continue;
	}
	int digit=1,i=0;
	while(buf[i]!='\0')
	{
		if(!isdigit((unsigned char)buf[i]))
		{
			digit=0;
			break;
		}i++;
		
	}
        if(!digit)
	{
	printf("digits only\n");
	continue;
	}
	strcpy(out,buf);
        return read_ok;
    }
}
read_result read_amount(const char *prompt, double *out)
{
    char buf[30];

    while (1)
    {
        printf("%s", prompt);

        /* 1. read one line */
        r = read_line(buf, sizeof(buf));

        /* 2. input ended: stop */
        if (r == read_EOF)
            return read_EOF;

        /* 3. too long: ask again */
        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        /* 4. clean the spaces */
        clean_text(buf);

        /* 5. convert text to a decimal number */
        char *end;
        double value = strtod(buf, &end);

        /* 6. nothing converted, or junk after the number */
        if (end == buf || *end != '\0')
        {
            printf("Please enter an amount, for example 500 or 250.75\n");
            continue;
        }

        /* 7. accept ONLY if above 0 and below the maximum */
        if (!(value > 0 && value < MAX_AMOUNT))
        {
            printf("Amount must be above 0 and below %.2f.\n", MAX_AMOUNT);
            continue;
        }

        /* 8. round to two decimals */
        long cents = (long)(value * 100 + 0.5);
        *out = cents / 100.0;

        return read_ok;
    }
}
read_result read_email(const char *prompt,char *out)
{
	char buf[EMAIL_LEN];
	 while (1)
    {
        printf("%s", prompt);

         r = read_line(buf, sizeof(buf));

        if (r == read_EOF)
            return read_EOF;

        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        clean_text(buf);
	char *at=strchr(buf,'@');
	if(at==NULL)
	{
		printf("Email must contain @\n");
		continue;
	}
	if(at==buf)
	{
		printf("there is nothing before @\n");
		continue;
	}
	if(strchr(at+1,'@')!=NULL)
	{
		printf("there must be one @\n");
		continue;
	}
	char *dot=strrchr(buf,'.');
	if(dot==NULL||dot<at)
	{
		printf("dot missing after @\n");
		continue;
	}
	if(at[-1]=='.')
        {
                printf("There must not be a dot just before @.\n");
                continue;
        }
        if(strstr(buf,"..")!=NULL)
        {
                printf("Two dots in a row are not allowed.\n");
                continue;
        }
	if(dot==at+1)
	{
		printf("nothing between @ and (.)\n");
		continue;
	}
	if (dot[1] == '\0')
        {
            printf("Nothing after the dot.\n");
            continue;
        }
        if (strchr(buf, ' ') != NULL)
        {
            printf("No spaces allowed in an email.\n");
            continue;
        }
        strcpy(out, buf);
        return read_ok;
    }
}
int is_leap(int year)
{
	return ((year%4==0)&&(year%100!=0)||(year%400==0));
}
int days_in_month(int month,int year)
{
	switch(month)
	{
		case 1: case 3: case 5: case 7: case 8: case 10: case 12:
			return 31;
		case 4: case 6: case 9: case 11:
			return 30;
		case 2:
			return is_leap(year)?29:28;
		default:
			return 0;
	}
}
read_result read_dob( const char *prompt,char *out)
{
	char buf[15];
	 while (1)
        {
        printf("%s", prompt);

         r = read_line(buf, sizeof(buf));

        if (r == read_EOF)
            return read_EOF;

        if (r == read_too_long)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        clean_text(buf);
	if (strlen(buf)!=10)
	{
		printf("Date of birth should be in dd/mm/yyyy\n");
		continue;
	}
	int flag=1;
	for(int i=0;i<10;i++)
	{
		if(i==2||i==5)
		{
			if(buf[i]!='/')
			{
				flag=0;
				break;
			}
		}
		else if(!isdigit((unsigned char)buf[i]))
		{
			flag=0;
			break;
		}
	}
	if (!flag)
        {
            printf("Use the format DD/MM/YYYY, for example 15/08/2000.\n");
            continue;
        }
	int day   = (buf[0] - '0') * 10 + (buf[1] - '0');
        int month = (buf[3] - '0') * 10 + (buf[4] - '0');
        int year  = (buf[6] - '0') * 1000 + (buf[7] - '0') * 100
                  + (buf[8] - '0') * 10   + (buf[9] - '0');
	if(month<1||month>12)
	{
		printf("month should be between 1 to 12\n");
		continue;
	}
	if (day<1||day>days_in_month(month,year))
	{
		printf("That day does not exist in that month\n.");
		continue;
	}
	if (year < MIN_YEAR)
        {
            printf("Year must be %d or later.\n", MIN_YEAR);
            continue;
        }
	time_t now = time(NULL);
        struct tm *t = localtime(&now);
        int cy = t->tm_year + 1900;
        int cm = t->tm_mon + 1;
        int cd = t->tm_mday;

        if (year > cy ||
           (year == cy && (month > cm || (month == cm && day > cd))))
        {
            printf("Date of birth cannot be in the future.\n");
            continue;
        }
        strcpy(out, buf);
        return read_ok;
    }
}
read_result acc_type(const char *prompt,account_type *out)
{
        int choice;
        printf("%s", prompt);
	printf("1.Savings\n");
	printf("2.Current\n");
	r = read_int_in_range("enter a choice:\n",1,2,&choice);
	if(r==EOF)
	{
	return read_EOF;
	}	
	if(choice==1)
	 {
		 *out=savings;
	 }
	 else
		 *out=current;
	 return read_ok;
}

