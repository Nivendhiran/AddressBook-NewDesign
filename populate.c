#include <stdio.h>
#include<string.h>
#include "contact.h"
// Dummy contact data
void populateAddressBook(AddressBook *addressBook)
{
    FILE *fp;
    char name[20], phone[11], email[30];

    if ((fp = fopen("contacts.txt", "r")) == NULL)
    {
        printf("File opening failed\n");
        return;
    }

    while (fscanf(fp, "%s %s %s", name, phone, email) == 3)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,name );
        strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
        strcpy(addressBook->contacts[addressBook->contactCount].email, email);
        addressBook->contactCount++;
    }

    //saveContactsToFile(addressBook);
    fclose(fp);
}
