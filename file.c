#include <stdio.h>
#include <string.h>
#include "file.h"

/*Arun 9876543210 arun@gmail.com
Bala 9876543211 bala@gmail.com
Kumar 9876543212 kumar@gmail.com
Ravi 9876543213 ravi@gmail.com
John 9876543214 john@gmail.com*/

void saveContactsToFile(AddressBook *addressBook)
{

    int i;
    FILE *fp;

    if ((fp = fopen("contacts.txt", "w")) == NULL)
    {
        printf("File opening failed\n");
        return;
    }
    for (i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,", addressBook->contacts[i].name);
        fprintf(fp, "%s,", addressBook->contacts[i].phone);
        fprintf(fp, "%s\n", addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook)
{

    FILE *fp;
    if ((fp = fopen("contacts.txt", "r")) == NULL) // file path,mode
    {
        printf("File not found");
        return;
    }
    char name[50], phone[20], email[50];

    while (fscanf(fp, " %[^,],%[^,],%[^\n]",name, phone, email) == 3)
    {
        if (addressBook->contactCount < 100)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);
            printf(" %-4d %-10s %-15s %5s\n",addressBook->contactCount+1,name, phone, email);
            addressBook->contactCount++;
            
        }
        else
        {
            printf("Maximum contact Reached!!");
            break;
        }
    }
    fclose(fp);
}
