#include <stdio.h>
#include <string.h>
#include "contact.h"

void validate_name(AddressBook addressBook[], char temp_name[])
{
    int i, correct = 0, count = 0;
    while (temp_name[count])
    {
        count++;
    }

    if (count >= 3)
    {
        for (i = 0; temp_name[i] != '\0'; i++)
        {
            if ((temp_name[i] >= 'a' && temp_name[i] <= 'z') || (temp_name[i] >= 'A' && temp_name[i] <= 'Z') || temp_name[i] == ' ')
            {
                correct = 1;
            }
            else
            {
                printf("Name not in correct format\n");
                correct = 0;
                printf("Enter the Name: ");
                scanf(" %[^\n]", temp_name);
                validate_name(addressBook, temp_name);
            }
        }
    }
    else
    {
        printf("Name length is less than 3\n");
        correct = 0;
        printf("Enter the Name: ");
        scanf(" %[^\n]", temp_name);
        validate_name(addressBook, temp_name);
    }

    
}

void validate_phone(AddressBook addressBook[], char temp_phone[])
{

    int i, j, count = 0;
    while (temp_phone[count])
    {
        count++;
    }

    while (1)
    {
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(temp_phone, addressBook->contacts[i].phone) == 0)
            {
                printf("phone already exists!\n");
                printf("Enter the Phone Number: ");
                scanf(" %s", temp_phone);
                validate_phone(addressBook, temp_phone);
                break;
            }
        }

        if (i == addressBook->contactCount)
            break;
    }

    if ((temp_phone[0] >= '6' || temp_phone[0] <= '9') && count ==10)
    {
        for (i = 0; temp_phone[i] != '\0'; i++)
        {
            if (temp_phone[i] >= '0' && temp_phone[i] <= '9')
            {
                continue;
            }
            else
            {
                printf("Phone number not in correct format\n");
                printf("Enter the Phone Number: ");
                scanf(" %s", temp_phone);
                validate_phone(addressBook, temp_phone);
            }
        }
    }
    else
    {
        printf("Phone number not in correct format\n");
        printf("Enter the Phone Number: ");
        scanf(" %s", temp_phone);
        validate_phone(addressBook, temp_phone);
    }
}

void validate_email(AddressBook addressBook[], char temp_email[])
{
    int i, upper = 0, count = 0;
    for (i = 0; temp_email[i] != '\0'; i++)
    {
        if (temp_email[i] >= 'A' && temp_email[i] <= 'Z')
        {
            temp_email[i] += 32;
        }
    }
    while (1)
    {
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(temp_email, addressBook->contacts[i].email) == 0)
            {
                printf("Email already exists!\n");
                printf("Enter the Email: ");
                scanf(" %s", temp_email);
                validate_email(addressBook, temp_email);
                break;
            }
        }

        if (i == addressBook->contactCount)
            break;
    }

    com(addressBook, temp_email);
}

void com(AddressBook addressBook[], char temp_email[])
{

    int count = 0, i, j = 0;
    char last[10] = ".com";

    while (temp_email[count])
    {
        count++;
    }
    for (i = count - 4; temp_email[i] != '\0'; i++)
    {
        if (temp_email[i] == last[j])
        {
            j++;
        }
        else
        {
            printf(".com Not in Correct foramt or Not found!!\n");
            printf("Enter the Email: ");
            scanf(" %s", temp_email);
            return validate_email(addressBook, temp_email);

            // return 0;
        }
    }
    if (j == 4)
        at(addressBook, temp_email, count);
}

void at(AddressBook addressBook[], char temp_email[], int length)
{
    int i, j = 0, last=0;
    while(temp_email[last]!='@')
    {
        last++;
    }

    // printf("%d\n",length-10);
    if(temp_email[last]=='@' &&temp_email[last+1]=='.' )
        {
            printf("Need a Character in between @ and .\n");
            printf("Enter the Email: ");
            scanf(" %s", temp_email);
            return validate_email(addressBook, temp_email);
        }
    for (i = 0; i < last; i++)
        if (temp_email[i] == '@')
        {
            printf("@ occured more times:\n");
            printf("Invalid Email....\n");
            printf("Enter the Email: ");
            scanf(" %s", temp_email);
            return validate_email(addressBook, temp_email);
        }
    format(addressBook, temp_email, length);

    // if (ret == 1)
    //     if (j == length - last)
    //     {
    //         printf("temp_email: %s\n", temp_email);
    //     }
}

void format(AddressBook addressBook[], char temp_email[], int length)
{
    int i, j, check=0, found = 0;
     while(temp_email[check]!='@')
    {
        check++;
    }

    for (i = 0; i < check; i++)
    {
        if ((temp_email[i] >= 'a' && temp_email[i] <= 'z') || (temp_email[i] >= '0' && temp_email[i] <= '9'))
        {
            continue;
        }
        else
        {
            printf("Invalid Email....\n");
            printf("Enter the Email:");
            scanf("%s", temp_email);
            validate_email(addressBook, temp_email);
        }
    }
    if (strlen(temp_email) <= 10)
    {
        printf("Gmail Length is too low!!\n");

        printf("Enter the Temporary Email:");
        scanf("%s", temp_email);
        validate_email(addressBook, temp_email);
    }
}