
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void search(AddressBook addressBook[])
{

    char detail[20], call[4];
    int i, find, found = 0;
    printf("Which one you want to search:\n");
    printf("1.By Name:\n");
    printf("2.By Phone_Number:\n");
    printf("3.By Email:\n");
    printf("4.Back to Main Menu:\n");
    printf("Please Enter the Number within 1 to 4: ");
    do
    {
        if ((scanf("%d", &find)) != 1)
        {
            printf("Invalid choice! Enter Numbers Only!!\n");
            printf("Which one you want to search:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
            printf("Please Enter the Number within 1 to 4: ");
            while (getchar() != '\n')
                ;
            find = 0;
        }
        else if (find < 1 || find > 4)
        {
            printf("Invalid choice! Try again\n");
            printf("Which one you want to search:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
            printf("Please Enter the Number within 1 to 4: ");
        }

    } while (find < 1 || find > 4);
    switch (find)
    {

    case 1:

        printf("Enter the name:");
        scanf(" %[^\n]", detail);
        detail[0] = toupper(detail[0]);
        for (i = 0; i <= addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].name, detail) != NULL)
            {
                found = 1;
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
        }
        break;

    case 2:

        printf("Enter the number:");
        scanf(" %s", detail);
        for (i = 0; i <= addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].phone, detail) != NULL)
            {
                found = 1;
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
        }
        break;

    case 3:

        printf("Enter the Email:");
        scanf(" %s", detail);
        for (i = 0; i <= addressBook->contactCount; i++)
        {
            if (strcasestr(addressBook->contacts[i].email, detail) != NULL)
            {
                found = 1;
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
        }
    }
    if (found == 0)
        printf("Contact Not found\n");
    printf("Do you want to Search more!![yes/No]: ");
    scanf(" %s", call);
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0)
        return search(addressBook);
    else
        return;
}
