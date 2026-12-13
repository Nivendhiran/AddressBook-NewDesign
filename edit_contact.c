#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void edit(AddressBook addressBook[])
{
    int i, j, k, temp_index, index, found = 0, input, count = 0;
    ;
    char input_data[21], value[20];
    printf("Enter the name or phone_number or Email: ");
    scanf(" %[^\n]", input_data);
    int mail = strlen(input_data) - 10;
    if ((input_data[0] >= 'a' && input_data[0] <= 'z') || (input_data[0] >= 'A' && input_data[0] <= 'Z'))
    {
        strcpy(value, "name");
    }
    else if (input_data[0] >= '6' && input_data[0] <= '9')
    {
        strcpy(value, "phone");
    }
    else if (strchr(input_data, '@') != NULL)
    {
        strcpy(value, "email");
    }

    int temp_edit[addressBook->contactCount];
    j = 0;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(value, "name") == 0)
        {
            if (strcasestr(addressBook->contacts[i].name, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_edit[j++] = i;
            }
        }
        else if (strcmp(value, "phone") == 0)
        {
            if (strcasestr(addressBook->contacts[i].phone, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_edit[j++] = i;
            }
        }
        else if (strcmp(value, "email") == 0)
        {
            if (strcasestr(addressBook->contacts[i].email, input_data) != NULL)
            {
                found = 1;
                count++;
                temp_edit[j++] = i;
            }
        }
        else
        {
            printf("Invalid input\n");
            edit(addressBook);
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
        k = temp_edit[i];
        printf("%d  %s  %s  %s\n",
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
    index = temp_edit[temp_index - 1];

    char name[20], number[11], email[30];

    printf("Which one you want to edit:\n");
    printf("1.By Name:\n");
    printf("2.By Phone_Number:\n");
    printf("3.By Email:\n");
    printf("4.Edit All:\n");
    do
    {
        if (scanf("%d", &input) != 1)
        {
            printf("Which one you want to edit:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Edit All:\n");
            while (getchar() != '\n')
                ;
        }
        else if (input < 1 || input > 4)
        {
            printf("Which one you want to edit:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Edit All:\n");
        }
    } while (input < 1 || input > 4);
    if (input == 1)
    {
        printf("Enter the Name: ");
        scanf(" %[^\n]", name);
        name[0] = toupper(name[0]);
        validate_name(addressBook, name);
        strcpy(addressBook->contacts[index].name, name);
    }
    else if (input == 2)
    {
        printf("Enter the Number: ");
        scanf(" %s", number);
        validate_phone(addressBook, number);
        strcpy(addressBook->contacts[index].phone, number);
    }
    else if (input == 3)
    {
        printf("Enter the Email: ");
        scanf(" %s", email);
        validate_email(addressBook, email);
        strcpy(addressBook->contacts[index].email, email);
    }
    else if (input == 4)
    {

        printf("Enter the Name: ");
        name[0] = toupper(name[0]);
        scanf(" %[^\n]", name);
        validate_name(addressBook, name);
        strcpy(addressBook->contacts[index].name, name);

        printf("Enter the Number: ");
        scanf(" %s", number);
        validate_phone(addressBook, number);
        strcpy(addressBook->contacts[index].phone, number);

        printf("Enter the Email: ");
        scanf(" %s", email);
        validate_email(addressBook, email);
        strcpy(addressBook->contacts[index].email, email);
    }

    printf("%s %s %s\n", addressBook->contacts[index].name, addressBook->contacts[index].phone, addressBook->contacts[index].email);
    order(addressBook);
    saveContactsToFile(addressBook);
    char call[4];
    printf("Do you want to edit more!![yes/No]: ");
    scanf(" %s", call);
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0)
        edit(addressBook);
}