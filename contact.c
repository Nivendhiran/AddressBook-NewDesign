#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    int i;
    printf("Name        Phone           Email\n");
    printf("==========================================\n");
    for (i = 0; i < addressBook->contactCount; i++)
        printf("%s  %s  %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    printf("Total Contacts:%d\n", addressBook->contactCount);
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);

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

    // STOP
}

void searchContact(AddressBook *addressBook)
{
    printf("================SEARCH CONTACT====================\n");

    /* Define the logic for search */

    int i, found = 0;
    char search[20], detail[20];
    printf("how you search name or phone or Email: ");
    scanf("%s", search);

    if (search[0] == 'n' || search[0] == 'N')
    {
        printf("Enter the name:");
        scanf(" %[^\n]", detail);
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

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    printf("================EDIT CONTACT====================\n");
    int i, found = 0, input;
    char search[20], name[20], number[11], email[30];
    printf("Please enter the name to edit: ");
    scanf(" %[^\n]", search);
    edit(addressBook,search);

}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    printf("================DELETE CONTACT====================\n");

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
        for (i = 0; i < addressBook->contactCount; i++)
            printf("%s  %s  %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

        printf("Total Contacts:%d\n", addressBook->contactCount);
    }
}
