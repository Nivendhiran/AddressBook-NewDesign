#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
void edit(AddressBook addressBook[])
{
    int i, j, k, temp_index = 0, index, found = 0, input, count = 0, find = 0;

    char input_data[21], value[20];

    printf("Which one you want to edit:\n");
    printf("1.By Name:\n");
    printf("2.By Phone_Number:\n");
    printf("3.By Email:\n");
    printf("4.Back to Main Menu:\n");
    printf("Please Enter the Number within 1 to 4: ");

    do
    {
        if ((scanf(" %d", &find)) != 1)
        {
            printf("Invalid choice! Enter Numbers Only!!\n");
            printf("Which one you want to edit:\n");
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
            printf("Invalid choice!!!\n");
            printf("Which one you want to edit:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
            printf("Please Enter the Number within 1 to 4: ");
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
    }
    if (found == 0)
    {
        printf("Contact Not found\n");
        char call[4];
        printf("Do you want to edit more!![yes/No]: ");
        scanf(" %s", call);
        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0)
            return edit(addressBook);
        else
            return;
    }

    // print dupicate names
    for (i = 0; i < j; i++)
    {
        k = temp_edit[i];
        printf("%d  %-15s %-15s %5s\n",
               i + 1,
               addressBook->contacts[k].name,
               addressBook->contacts[k].phone,
               addressBook->contacts[k].email);
    }
    if (count > 1)
    {
        do
        {
            printf("Which contact do you want to edit?: ");
            scanf(" %d", &temp_index);

        } while (temp_index < 1 || temp_index > j);
        index = temp_edit[temp_index - 1];
    }
    else
    {
        temp_index = 1;
        index = temp_edit[temp_index - 1];
    }

    char name[20], number[11], email[30];

    printf("Which one you want to edit:\n");
    printf("1.Name:\n");
    printf("2.Phone_Number:\n");
    printf("3.Email:\n");
    printf("4.Edit All:\n");
    printf("5.Back to Main Menu:\n");
    printf("Please Enter the Number within 1 to 5: ");
    do
    {
        if (scanf(" %d", &input) != 1)
        {
            printf("Invalid choice! Enter Numbers Only!!\n");
            printf("1.Name:\n");
            printf("2.Phone_Number:\n");
            printf("3.Email:\n");
            printf("4.Edit All:\n");
            printf("4.Edit All:\n");
            printf("5.Back to Main Menu:\n");
            printf("Please Enter the Number within 1 to 5: ");
            while (getchar() != '\n')
                ;
            input = 0;
        }
        else if (input < 1 || input > 5)
        {
            printf("Invalid choice! Try again\n");
            printf("1.Name:\n");
            printf("2.Phone_Number:\n");
            printf("3.Email:\n");
            printf("4.Edit All:\n");
            printf("5.Back to Main Menu:\n");
            printf("Please Enter the Number within 1 to 5: ");
        }
    } while (input < 1 || input > 5);

    switch (input)
    {
    case 1:
    
        printf("Enter the Name: ");
        scanf(" %[^\n]", name);
        name[0] = toupper(name[0]);
        validate_name(addressBook, name);
        strcpy(addressBook->contacts[index].name, name);
        break;
    
    case 2:
    
        printf("Enter the Number: ");
        scanf(" %s", number);
        validate_phone(addressBook, number);
        strcpy(addressBook->contacts[index].phone, number);
        break;
    
    case 3:
    
        printf("Enter the Email: ");
        scanf(" %s", email);
        validate_email(addressBook, email);
        strcpy(addressBook->contacts[index].email, email);
        break;
    
    case 4:
        printf("Enter the Name: ");
        scanf(" %[^\n]", name);
        name[0] = toupper(name[0]);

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
        break;


    case 5:
        return;
    }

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

        order(addressBook);
        saveContactsToFile(addressBook);
        char call[4];
        printf("Do you want to edit more!![yes/No]: ");
        scanf(" %s", call);
        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0)
            return edit(addressBook);
        else
            return;
    }