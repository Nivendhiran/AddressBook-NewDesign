#include <stdio.h>
#include <string.h>
#include "contact.h"
void edit(AddressBook addressBook[], char search[])
{
    int i, found = 0, input;
    char name[20], number[11], email[30];
    for (i = 0; i <= addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, search) == 0)
        {
            printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            found = 1;
            printf("Which one you want to edit:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            scanf("%d", &input);
            if (input == 1)
            {
                printf("Enter the Name: ");
                scanf(" %[^\n]", name);
                validate_name(addressBook, name);
                strcpy(addressBook->contacts[i].name, name);
            }
            else if (input == 2)
            {
                printf("Enter the Number: ");
                scanf(" %s", number);
                validate_phone(addressBook, number);
                strcpy(addressBook->contacts[i].phone, number);
            }
            else if (input == 3)
            {
                printf("Enter the Email: ");
                scanf(" %s", email);
                validate_email(addressBook, email);
                strcpy(addressBook->contacts[i].email, email);
            }

            printf("%s %s %s", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            break;
        }
    }
    if (found == 0)
        printf("Contact Not found");
}