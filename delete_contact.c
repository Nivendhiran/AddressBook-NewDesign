#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

void delete(AddressBook addressBook[]) // Function to delete a contact
{

    char search[20], name[20], number[11], input_data[50], email[30], value[20], confrim[4], call[4]; // Declare character variables
    int i, j, k, temp_index = 0, index, found = 0, input, count = 0, find; // Declare integer variables

    printf("How would you Search:\n"); // Display search options
    printf("1.By Name:\n"); // Search by name
    printf("2.By Phone_Number:\n"); // Search by phone number
    printf("3.By Email:\n"); // Search by email
    printf("4.Back to Main Menu:\n"); // Return to main menu

    do
    {
        if ((scanf("%d", &find)) != 1) // Read user choice
        {
            printf("How would you Search:\n"); // Display search menu again
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
            while (getchar() != '\n') // Clear input buffer
                ;
        }
        else if (find < 1 || find > 4) // Validate user choice
        {
            printf("Wrong input !!"); // Display invalid input message
            printf("How would you Search:\n");
            printf("1.By Name:\n");
            printf("2.By Phone_Number:\n");
            printf("3.By Email:\n");
            printf("4.Back to Main Menu:\n");
        }

    } while (find < 1 || find > 4); // Repeat until valid choice

    if (find == 1)
    {
        strcpy(value, "name"); // Set search type to name
        printf("Enter the Name: ");
    }
    else if (find == 2)
    {
        strcpy(value, "phone"); // Set search type to phone
        printf("Enter the Phone: ");
    }
    else if (find == 3)
    {
        strcpy(value, "email"); // Set search type to email
        printf("Enter the Email: ");
    }
    else
        return; // Return to main menu

    scanf(" %[^\n]", input_data); // Read search input

    int temp_delete[addressBook->contactCount]; // Store matching contact indexes
    j = 0;
    for (i = 0; i < addressBook->contactCount; i++) // Traverse all contacts
    {
        if (strcmp(value, "name") == 0) // Check name search option
        {
            if (strcasestr(addressBook->contacts[i].name, input_data) != NULL) // Search name without case sensitivity
            {
                found = 1; // Mark contact as found
                count++; // Increment matching count
                temp_delete[j++] = i; // Store matching contact index
            }
        }
        else if (strcmp(value, "phone") == 0) // Check phone search option
        {
            if (strcasestr(addressBook->contacts[i].phone, input_data) != NULL) // Search phone number
            {
                found = 1; // Mark contact as found
                count++; // Increment matching count
                temp_delete[j++] = i; // Store matching contact index
            }
        }
        else if (strcmp(value, "email") == 0) // Check email search option
        {
            if (strcasestr(addressBook->contacts[i].email, input_data) != NULL) // Search email
            {
                found = 1; // Mark contact as found
                count++; // Increment matching count
                temp_delete[j++] = i; // Store matching contact index
            }
        }
        else
        {
            printf("Invalid input\n"); // Display invalid input message
            delete(addressBook); // Call delete function again
        }
    }

    if (found == 0) // Check whether contact exists
    {
        printf("Contact Not found"); // Display contact not found
        printf("Do you want to delete more!![yes/No]: ");
        scanf(" %3s", call); // Read retry choice
        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0) // Check retry confirmation
            return delete(addressBook); // Call delete function again
        else
            return; // Exit function
    }

    // print dupicate names
    for (i = 0; i < j; i++) // Display matching contacts
    {
        k = temp_delete[i]; // Get matching contact index
        printf("%d  %-15s %-15s %5s\n",
               i + 1,
               addressBook->contacts[k].name,
               addressBook->contacts[k].phone,
               addressBook->contacts[k].email); // Display contact details
    }

    if (count > 1) // Check for duplicate contacts
    {
        do
        {
            printf("Which contact do you want to edit?: ");
            scanf(" %d", &temp_index); // Read selected contact number

        } while (temp_index < 1 || temp_index > j); // Validate selection
        index = temp_delete[temp_index - 1]; // Get selected contact index
    }
    else
    {
        temp_index = 0; // Set first matching index
        index = temp_delete[temp_index]; // Get first matching contact
    }

    input_data[0] = toupper(input_data[0]); // Convert first character to uppercase
    printf("Please Enter [Yes] to delete: ");
    scanf("%3s", confrim); // Read deletion confirmation

    if (strcmp(confrim, "yes") == 0 || strcmp(confrim, "Yes") == 0 || strcmp(confrim, "YES") == 0) // Check user confirmation
    {
        for (j = index; j < addressBook->contactCount - 1; j++) // Shift remaining contacts
        {
            addressBook->contacts[j] = addressBook->contacts[j + 1]; // Overwrite selected contact
        }
        addressBook->contactCount--; // Decrease total contact count
    }
    else
    {
        printf("Deletion has Been cancelled!!\n"); // Display cancellation message
        printf("Do you want to delete more!![yes/No]: ");
        scanf("%3s", call); // Read retry choice

        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0) // Check retry option
            delete(addressBook); // Call delete function again

        else
            return; // Exit function
    }

    if (found == 0) // Check whether contact was found
        printf("Contact Not Found!!\n"); // Display contact not found
    else
    {
        order(addressBook); // Sort contacts
        saveContactsToFile(addressBook); // Save updated contacts to file

        // printf("%-22s %-20s %-30s\n", "Name", "Phone", "Email");
        printf("+----+------------------+---------------+--------------------------+\n");
        printf("| %-2s | %-16s | %-13s | %-24s |\n",
               "#", "Name", "Phone", "Email"); // Display table headings
        printf("+----+------------------+---------------+--------------------------+\n");

        for (int i = 0; i < addressBook->contactCount; i++) // Traverse updated contacts
        {
            printf("| %-2d | %-16s | %-13s | %-15s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email); // Display contact details
            printf("+----+------------------+---------------+--------------------------+\n");
        }
        printf("Total Contacts:%d\n", addressBook->contactCount); // Display total contacts
    }

    printf("Do you want to delete more!![yes/No]: ");
    scanf(" %3s", call); // Read whether to continue deletion
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0) // Check continuation choice
        return delete(addressBook); // Recursively call delete function
    else
        return; // Exit function
}