#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    if (addressBook->contactCount > 0)
    {
        int i, j;
        if (sortCriteria == 1)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (addressBook->contacts[j].name[0] > addressBook->contacts[j + 1].name[0])
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        else if (sortCriteria == 2)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (addressBook->contacts[j].phone[0] > addressBook->contacts[j + 1].phone[0])
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        else if (sortCriteria == 3)
        {
            for (i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (addressBook->contacts[j].email[0] > addressBook->contacts[j + 1].email[0])
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
        }
        else
        {
            printf("Enter input correctly: ");
            return;
        }

        printf("\n+----+------------------+---------------+------------------------+\n");
        printf("| #  | Name             | Phone         | Email                  |\n");
        printf("+----+------------------+---------------+------------------------+\n");

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("| %-2d | %-16s | %-13s | %-22s |\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }

        printf("+----+------------------+---------------+------------------------+\n");

        printf("Total contacts: %d / %d\n",
               addressBook->contactCount, MAX_CONTACTS);
    }
    else
        printf("contact count is 0!!\n");

    // printf("========================================================\n");
    // printf("%-22s %-20s %-30s\n", "Name", "Phone", "Email");
    // printf("========================================================\n");
    // for (i = 0; i < addressBook->contactCount; i++)
    //     printf("%-20s %-15s %-30s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    // printf("========================================================\n");
    // printf("Total Contacts:%d\n", addressBook->contactCount);
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    printf("================CREATE CONTACT====================\n");
    int i, j;

    // Check whether maximum contact limit is reached
    if (addressBook->contactCount >= 100)
    {
        printf("Contact limit reached:");
        return;
    }

    // Get name from the user into temporary storage
    char temp_name[20];
    printf("Enter the Temporary name: ");
    scanf(" %[^\n]", temp_name);

    // Validate the name
    validate_name(addressBook, temp_name);

    // Get phone number from the user into temporary storage
    char temp_phone[20];
    printf("Enter the Temporary number: ");
    scanf("%s", temp_phone);

    // Validate the phone number
    validate_phone(addressBook, temp_phone);

    // Get email ID from the user into temporary storage
    char temp_email[20];
    printf("Enter the Temporary email:");
    scanf("%s", temp_email);

    // Validate the email ID
    validate_email(addressBook, temp_email);

    // Add the validated name, phone number and email ID
    // to the current contact in the address book
    strcpy(addressBook->contacts[addressBook->contactCount].name, temp_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, temp_phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, temp_email);

    // Display "Contact Created Successfully"
    printf("Contact Created Successfully!");

    // Increment contact count
    addressBook->contactCount++;
    saveContactsToFile(addressBook);

    // STOP
}

void searchContact(AddressBook *addressBook)
{
    printf("================SEARCH CONTACT====================\n");

    /* Define the logic for search */
    if (addressBook->contactCount > 0)
    {
        int i, found = 0;
        char find[20], detail[20];
        printf("how you search name or phone or Email: ");
        scanf("%s", find);
        search(addressBook, find);
    }
    else
        printf("contact count is 0!!\n");
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    printf("================EDIT CONTACT====================\n");
    if (addressBook->contactCount > 0)
    {
        int i, found = 0, input;
        char search[20], name[20], number[11], email[30];
        printf("Please enter the name to edit: ");
        scanf(" %[^\n]", search);
        edit(addressBook, search);
    }
    else
        printf("contact count is 0!!\n");
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    printf("================DELETE CONTACT====================\n");

    if (addressBook->contactCount > 0)
    {
        int i, j, found = 0;
        char search[20], name[20], number[11], email[30], confrim;
        printf("Please enter the name to delete: ");
        scanf(" %[^\n]", search);

        for (i = 0; i <= addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, search) == 0)
            {
                printf("Please Enter [Y] to delete: ");
                scanf(" %c", &confrim);
                if (confrim == 'Y' || confrim == 'y')
                {
                    for (j = i; j < addressBook->contactCount - 1; j++)
                    {
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                    }
                    addressBook->contactCount--;
                    found = 1;
                    break;
                }
                else
                    break;
            }
        }
        if (found == 0)
            printf("Contact Not Found!!\n");
        else
        {

            FILE *fp;

            if ((fp = fopen("contacts.txt", "w")) == NULL)
            {
                printf("File opening failed\n");
                return;
            }

            for (int j = 0; j < addressBook->contactCount; j++)
            {
                fprintf(fp, "%s %s %s\n",
                        addressBook->contacts[j].name,
                        addressBook->contacts[j].phone,
                        addressBook->contacts[j].email);
            }

            fclose(fp);

            printf("%-22s %-20s %-30s\n", "Name", "Phone", "Email");
            printf("========================================================\n");
            for (i = 0; i < addressBook->contactCount; i++)
                printf("%-20s %-15s %-30s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

            printf("========================================================\n");
            printf("Total Contacts:%d\n", addressBook->contactCount);
        }
    }
    else
        printf("contact count is 0!!\n");
}
