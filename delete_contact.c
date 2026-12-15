#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void delete(AddressBook addressBook[])
{

    char search[20], name[20], number[11], input_data[50], email[30], value[20], confrim[4], call[4];
    int i, j, k, temp_index = 0, index, found = 0, input, count = 0,find;
    
    printf("Which one you want to delete:\n");
    printf("1.By Name:\n");
    printf("2.By Phone_Number:\n");
    printf("3.By Email:\n");
    printf("4.Back to Main Menu:\n");

    do
    {
        if ((scanf("%d", &find)) != 1)
        {
            printf("Which one you want to delete:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
            while (getchar() != '\n')
                ;
        }
        else if (find < 1 || find > 4)
        {
            printf("Wrong input !!");
            printf("Which one you want to delete:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
        }

    } while (find < 1 || find > 4);
    if (find == 1)
    {
        strcpy(value, "name");
        printf("Enter the Name: ");
    }
    else if (find == 2)
    {
        strcpy(value, "phone");
        printf("Enter the Phone: ");
    }
    else if (find == 3)
    {
        strcpy(value, "email");
        printf("Enter the Email: ");
    }
    else
        return;

    scanf(" %[^\n]", input_data);

    int temp_delete[addressBook->contactCount];
    j = 0;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(value, "name") == 0)
        {
            if (strcasestr(addressBook->contacts[i].name, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_delete[j++] = i;
            }
        }
        else if (strcmp(value, "phone") == 0)
        {
            if (strcasestr(addressBook->contacts[i].phone, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_delete[j++] = i;
            }
        }
        else if (strcmp(value, "email") == 0)
        {
            if (strcasestr(addressBook->contacts[i].email, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_delete[j++] = i;
            }
        }
        else
        {
            printf("Invalid input\n");
            delete(addressBook);
        }
    }
    if (found == 0)
    {
        printf("Contact Not found");

        return;
    }

    // print dupicate names
    for (i = 0; i < j; i++)
    {
        k = temp_delete[i];
        printf("%d  %-15s %-15s %5s\n",
               i + 1,
               addressBook->contacts[k].name,
               addressBook->contacts[k].phone,
               addressBook->contacts[k].email);
    }
    if (count > 1)
    {
        if (strcmp(value, "name") == 0)
        {
            do
            {
                printf("Which contact do you want to delete? ");
                scanf(" %d", &temp_index);

            } while (temp_index < 1 || temp_index > j);
        }
    }
    else
        temp_index = 1;

    index = temp_delete[temp_index - 1];
    input_data[0] = toupper(input_data[0]);
    printf("Please Enter [Yes] to delete: ");
    scanf("%3s", confrim);

    if (strcmp(confrim, "yes") == 0 || strcmp(confrim, "Yes") == 0 || strcmp(confrim, "YES") == 0)
    {
        for (j = index; j < addressBook->contactCount - 1; j++)
        {
            addressBook->contacts[j] = addressBook->contacts[j + 1];
        }
        addressBook->contactCount--;
    }
    else
    {
        printf("Deletion has Been cancelled!!\n");
        printf("Do you want to delete more!![yes/No]: ");
        scanf("%3s", call);

        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0)
            delete(addressBook);

        else
            return;
    }

    if (found == 0)
        printf("Contact Not Found!!\n");
    else
    {
        order(addressBook);
        saveContactsToFile(addressBook);

        // printf("%-22s %-20s %-30s\n", "Name", "Phone", "Email");
        printf("+----+------------------+---------------+--------------------------+\n");
        printf("| %-2s | %-16s | %-13s | %-24s |\n",
               "#", "Name", "Phone", "Email");
        printf("+----+------------------+---------------+--------------------------+\n");

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("| %-2d | %-16s | %-13s | %-15s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            printf("+----+------------------+---------------+--------------------------+\n");
        }
        printf("Total Contacts:%d\n", addressBook->contactCount);
    }

    printf("Do you want to delete more!![yes/No]: ");
    scanf(" %3s", call);
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0)
        return delete(addressBook);
    else
    return;
}