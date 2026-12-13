#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void delete(AddressBook addressBook[])
{

    char search[20], name[20], number[11], input_data[50], email[30], value[20], confrim[4], call[4];
    int i, j, k, temp_index = 0, index, found = 0, input, count = 0;
    printf("Enter the name or phone_number or Email: ");
    scanf(" %[^\n]", input_data);
    int mail = strlen(input_data) - 10;
    if ((input_data[0] >= 'a' && input_data[0] <= 'z') || (input_data[0] >= 'A' && input_data[0] <= 'Z'))
    {
        strcpy(value, "name");
        input = 1;
    }
    else if (input_data[0] >= '6' && input_data[0] <= '9')
    {
        strcpy(value, "phone");
        input = 2;
    }
    else if (strchr(input_data, '@') != NULL)
    {
        strcpy(value, "email");
        input = 3;
    }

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
        printf("%d  %-s  %-s  %-s\n",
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
    printf("Please Enter [Y] to delete: ");
    scanf("%3s", confrim);

    if (strcmp(confrim, "yes") == 0 || strcmp(confrim, "Yes") == 0)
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
        printf("========================================================\n");
        for (i = 0; i < addressBook->contactCount; i++)
            printf("%s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

        printf("========================================================\n");
        printf("Total Contacts:%d\n", addressBook->contactCount);
    }

    printf("Do you want to delete more!![yes/No]: ");
    scanf("%3s", call);
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0)
        delete(addressBook);
}