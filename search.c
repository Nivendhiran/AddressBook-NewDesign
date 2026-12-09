
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void search(AddressBook addressBook[], char search[])
{
    if (addressBook->contactCount > 0)
    {
        int i, found = 0;
        char detail[20];
        if (search[0] == 'n' || search[0] == 'N')
        {
            printf("Enter the name:");
            scanf(" %[^\n]", detail);
            detail[0] = toupper(detail[0]);
            for (i = 0; i <= addressBook->contactCount; i++)
            {
                if (strncmp(addressBook->contacts[i].name, detail, strlen(detail)) == 0)
                {
                    found = 1;
                    printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                }
            }
            if (found == 0)
                printf("Contact Not found");
        }

        else if (search[0] == 'p' || search[0] == 'P')
        {
            printf("Enter the number:");
            scanf(" %s", detail);
            for (i = 0; i <= addressBook->contactCount; i++)
            {
                if (strncmp(addressBook->contacts[i].phone, detail, strlen(detail)) == 0)
                {
                    found = 1;
                    printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                }
            }
            if (found == 0)
                printf("Contact Not found");
        }

        else if (search[0] == 'e' || search[0] == 'E')
        {
            printf("Enter the Email:");
            scanf(" %s", detail);
            for (i = 0; i <= addressBook->contactCount; i++)
            {
                if (strncmp(addressBook->contacts[i].email, detail, strlen(detail)) == 0)
                {
                    found = 1;
                    printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                }
            }
            if (found == 0)
                printf("Contact Not found");
        }

        else
        {
            printf("Give correct index to search!\n");
            searchContact(addressBook);
        }
    }
    else
       printf("contact count is 0!!\n");
}