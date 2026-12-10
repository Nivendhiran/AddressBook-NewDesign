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

    // fprintf(fp,"========================================================\n");
    // fprintf("%-22s %-20s %-30s\n", "Name", "Phone", "Email");
    // fprintf("========================================================\n");
    for (i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%-20s", addressBook->contacts[i].name);
        fprintf(fp, " %-15s", addressBook->contacts[i].phone);
        fprintf(fp, " %-30s\n", addressBook->contacts[i].email);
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
    char name[20], phone[11], email[50];
    while (fscanf(fp, "%19s %10s %49s", name, phone, email) == 3)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name, name);
        strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
        strcpy(addressBook->contacts[addressBook->contactCount].email, email);
        addressBook->contactCount++;
        printf("%-20s %-15s %-30s\n", name, phone, email);
    }
    fclose(fp);
}
