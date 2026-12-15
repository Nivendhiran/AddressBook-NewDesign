#include <stdio.h>       // Standard input and output functions
#include <string.h>      // String handling functions
#include <ctype.h>       // Character handling functions
#include "contact.h"     // Include contact structure and function declarations

void search(AddressBook addressBook[])
{

    char detail[20], call[4]; // Store the search detail and user's response
    int i, find, found = 0; // Declare loop counter, menu choice, and search status
    printf("Which one you want to search:\n"); // Display search menu heading
    printf("1.By Name:\n"); // Option to search by name
    printf("2.By Phone_Number:\n"); // Option to search by phone number
    printf("3.By Email:\n"); // Option to search by email
    printf("4.Back to Main Menu:\n"); // Option to return to main menu
    printf("Please Enter the Number within 1 to 4: "); // Ask the user to enter a choice
    do
    {
        if ((scanf("%d", &find)) != 1) // Check whether the entered choice is an integer
        {
            printf("Invalid choice! Enter Numbers Only!!\n"); // Display error for non-integer input
            printf("Which one you want to search:\n"); // Display the search menu again
            printf("1.By Name:\n"); // Show name search option
            printf("2.By Phone_Number:\n"); // Show phone search option
            printf("3.By Email:\n"); // Show email search option
            printf("4.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 4: "); // Ask for a valid choice
            while (getchar() != '\n') // Clear remaining characters from the input buffer
                ;
            find = 0; // Reset find to an invalid value
        }
        else if (find < 1 || find > 4) // Check whether the choice is outside the valid range
        {
            printf("Invalid choice! Try again\n"); // Display invalid choice message
            printf("Which one you want to search:\n"); // Display the search menu again
            printf("1.By Name:\n"); // Show name search option
            printf("2.By Phone_Number:\n"); // Show phone search option
            printf("3.By Email:\n"); // Show email search option
            printf("4.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 4: "); // Ask for a valid choice
        }

    } while (find < 1 || find > 4); // Repeat until the user enters a valid choice
    switch (find) // Select the search operation based on the user's choice
    {

    case 1:

        printf("Enter the name:"); // Ask the user to enter a name
        scanf(" %[^\n]", detail); // Read the name entered by the user
        detail[0] = toupper(detail[0]); // Convert the first character to uppercase
        for (i = 0; i <= addressBook->contactCount; i++) // Loop through the contacts
        {
            if (strcasestr(addressBook->contacts[i].name, detail) != NULL) // Check whether the name contains the search text
            {
                found = 1; // Mark that a matching contact was found
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Display matching contact details
            }
        }
        break; // Exit the name search case

    case 2:

        printf("Enter the number:"); // Ask the user to enter a phone number
        scanf(" %s", detail); // Read the phone number entered by the user
        for (i = 0; i <= addressBook->contactCount; i++) // Loop through the contacts
        {
            if (strcasestr(addressBook->contacts[i].phone, detail) != NULL) // Check whether the phone number contains the search text
            {
                found = 1; // Mark that a matching contact was found
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Display matching contact details
            }
        }
        break; // Exit the phone search case

    case 3:

        printf("Enter the Email:"); // Ask the user to enter an email address
        scanf(" %s", detail); // Read the email entered by the user
        for (i = 0; i <= addressBook->contactCount; i++) // Loop through the contacts
        {
            if (strcasestr(addressBook->contacts[i].email, detail) != NULL) // Check whether the email contains the search text
            {
                found = 1; // Mark that a matching contact was found
                printf("%-15s %-15s %-15s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Display matching contact details
            }
        }
    }
    if (found == 0) // Check whether no matching contact was found
        printf("Contact Not found\n"); // Display message when no contact matches
    printf("Do you want to Search more!![yes/No]: "); // Ask whether the user wants to search again
    scanf(" %s", call); // Read the user's response
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0) // Check whether the user wants to continue searching
        return search(addressBook); // Call the search function again
    else
        return; // Exit the search function
}