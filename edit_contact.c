#include <stdio.h>       // Standard input and output functions
#include <string.h>      // String handling functions
#include <ctype.h>       // Character handling functions
#include "contact.h"     // Include contact structure and function declarations

void edit(AddressBook addressBook[])
{
    int i, j, k, temp_index = 0, index, found = 0, input, count = 0, find = 0; // Declare variables for searching and editing contacts

    char input_data[21], value[20]; // Store user search input and selected search field

    //User want to choose the option to serach by details
    printf("How would you Search:\n"); // Display search menu
    printf("1.By Name:\n"); // Option to search by name
    printf("2.By Phone_Number:\n"); // Option to search by phone number
    printf("3.By Email:\n"); // Option to search by email
    printf("4.Back to Main Menu:\n"); // Option to return to main menu
    printf("Please Enter the Number within 1 to 4: "); // Ask user to enter a choice

    do
    {
        if ((scanf(" %d", &find)) != 1)//user input will be in integer and check in it...
        {
            printf("Invalid choice! Enter Numbers Only!!\n"); // Display error for non-integer input
            printf("How would you Search:\n"); // Display search menu again
            printf("1.By Name:\n"); // Show name search option
            printf("2.By Phone_Number:\n"); // Show phone search option
            printf("3.By Email:\n"); // Show email search option
            printf("4.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 4: "); // Ask for a valid choice
            while (getchar() != '\n')//get the space characters
                ;
            find = 0;//reasign the find as 0  to avoid input buffer..
        }
        else if (find < 1 || find > 4)
        {
            printf("Invalid choice!!!\n"); // Display error for an out-of-range choice
            printf("How would you Search:\n"); // Display search menu again
            printf("1.By Name:\n"); // Show name search option
            printf("2.By Phone_Number:\n"); // Show phone search option
            printf("3.By Email:\n"); // Show email search option
            printf("4.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 4: "); // Ask for a valid choice
        }

    } while (find < 1 || find > 4);//check the user given option is valid or not.

    //confriming the user selected the name or phone or Email to edit...
    if (find == 1)
    {
        strcpy(value, "name"); // Set the search field to name
        printf("Enter the Name: "); // Ask for the name to search
    }
    else if (find == 2)
    {
        strcpy(value, "phone"); // Set the search field to phone
        printf("Enter the Phone: "); // Ask for the phone number to search
    }
    else if (find == 3)
    {
        strcpy(value, "email"); // Set the search field to email
        printf("Enter the Email: "); // Ask for the email to search
    }
    else
        return; // Return to the main menu

    scanf(" %[^\n]", input_data);//get the particular input detail from the user...

    int temp_edit[addressBook->contactCount];//This  array use for store the valid details index from the addressbook 
    j = 0; // Initialize the matching contact index counter
    for (i = 0; i < addressBook->contactCount; i++) // Traverse all stored contacts
    {
        if (strcmp(value, "name") == 0) // Check whether the search field is name
        {
            if (strcasestr(addressBook->contacts[i].name, input_data) != NULL) // Search for matching name text
            {
                found = 1; // Mark that a matching contact was found
                count++; // Increase the number of matching contacts
                temp_edit[j++] = i; // Store the matching contact index
            }
        }
        else if (strcmp(value, "phone") == 0) // Check whether the search field is phone
        {
            if (strcasestr(addressBook->contacts[i].phone, input_data) != NULL) // Search for matching phone text
            {
                found = 1; // Mark that a matching contact was found
                count++; // Increase the number of matching contacts
                temp_edit[j++] = i; // Store the matching contact index
            }
        }
        else if (strcmp(value, "email") == 0) // Check whether the search field is email
        {
            if (strcasestr(addressBook->contacts[i].email, input_data) != NULL) // Search for matching email text
            {
                found = 1; // Mark that a matching contact was found
                count++; // Increase the number of matching contacts
                temp_edit[j++] = i; // Store the matching contact index
            }
        }
    }
    if (found == 0) // Check whether any matching contact was found
    {
        printf("Contact Not found\n"); // Display message when no contact matches
        char call[4]; // Store the user's response
        printf("Do you want to edit more!![yes/No]: "); // Ask whether the user wants to edit again
        scanf(" %s", call); // Read the user's response
        if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0) // Check whether the user wants to continue
            return edit(addressBook); // Call edit again
        else
            return; // Exit the edit function
    }

    // print dupicate names
    for (i = 0; i < j; i++) // Loop through all matching contacts
    {
        k = temp_edit[i]; // Get the original contact index
        printf("%d  %-15s %-15s %5s\n",
               i + 1, // Display the matching contact number
               addressBook->contacts[k].name, // Display the contact name
               addressBook->contacts[k].phone, // Display the contact phone number
               addressBook->contacts[k].email); // Display the contact email
    }
    if (count > 1) // Check whether multiple contacts matched
    {
        do
        {
            printf("Which contact do you want to edit?: "); // Ask the user to select a contact
            scanf(" %d", &temp_index); // Read the selected contact number

        } while (temp_index < 1 || temp_index > j); // Repeat until a valid contact number is entered
        index = temp_edit[temp_index - 1]; // Get the selected contact's original index
    }
    else
    {
        temp_index = 0; // Set index to the first matching contact
        index = temp_edit[temp_index]; // Get the only matching contact's original index
    }

    char name[20], number[11], email[30]; // Declare arrays to store updated contact details

    printf("Which one you want to edit:\n"); // Display edit options
    printf("1.Name:\n"); // Option to edit name
    printf("2.Phone_Number:\n"); // Option to edit phone number
    printf("3.Email:\n"); // Option to edit email
    printf("4.Edit All:\n"); // Option to edit all details
    printf("5.Back to Main Menu:\n"); // Option to return to main menu
    printf("Please Enter the Number within 1 to 5: "); // Ask the user to select an option
    do
    {
        if (scanf(" %d", &input) != 1) // Check whether the input is an integer
        {
            printf("Invalid choice! Enter Numbers Only!!\n"); // Display error for non-integer input
            printf("1.Name:\n"); // Show name edit option
            printf("2.Phone_Number:\n"); // Show phone edit option
            printf("3.Email:\n"); // Show email edit option
            printf("4.Edit All:\n"); // Show edit all option
            printf("4.Edit All:\n"); // Display the option again as in the original code
            printf("5.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 5: "); // Ask for a valid choice
            while (getchar() != '\n') // Clear remaining input characters
                ;
            input = 0; // Reset input to an invalid value
        }
        else if (input < 1 || input > 5) // Check whether the choice is outside the valid range
        {
            printf("Invalid choice! Try again\n"); // Display invalid choice message
            printf("1.Name:\n"); // Show name edit option
            printf("2.Phone_Number:\n"); // Show phone edit option
            printf("3.Email:\n"); // Show email edit option
            printf("4.Edit All:\n"); // Show edit all option
            printf("5.Back to Main Menu:\n"); // Show return option
            printf("Please Enter the Number within 1 to 5: "); // Ask for a valid choice
        }
    } while (input < 1 || input > 5); // Repeat until a valid option is selected

    switch (input) // Select the editing operation
    {
    case 1:

        printf("Enter the Name: "); // Ask for the new name
        scanf(" %[^\n]", name); // Read the new name
        name[0] = toupper(name[0]); // Convert the first character to uppercase
        validate_name(addressBook, name); // Validate the entered name
        strcpy(addressBook->contacts[index].name, name); // Update the contact name
        break; // Exit the switch statement

    case 2:

        printf("Enter the Number: "); // Ask for the new phone number
        scanf(" %s", number); // Read the new phone number
        validate_phone(addressBook, number); // Validate the entered phone number
        strcpy(addressBook->contacts[index].phone, number); // Update the contact phone number
        break; // Exit the switch statement

    case 3:

        printf("Enter the Email: "); // Ask for the new email
        scanf(" %s", email); // Read the new email
        validate_email(addressBook, email); // Validate the entered email
        strcpy(addressBook->contacts[index].email, email); // Update the contact email
        break; // Exit the switch statement

    case 4:
        printf("Enter the Name: "); // Ask for the new name
        scanf(" %[^\n]", name); // Read the new name
        name[0] = toupper(name[0]); // Convert the first character to uppercase

        validate_name(addressBook, name); // Validate the entered name
        strcpy(addressBook->contacts[index].name, name); // Update the contact name

        printf("Enter the Number: "); // Ask for the new phone number
        scanf(" %s", number); // Read the new phone number
        validate_phone(addressBook, number); // Validate the entered phone number
        strcpy(addressBook->contacts[index].phone, number); // Update the contact phone number

        printf("Enter the Email: "); // Ask for the new email
        scanf(" %s", email); // Read the new email
        validate_email(addressBook, email); // Validate the entered email
        strcpy(addressBook->contacts[index].email, email); // Update the contact email
        break; // Exit the switch statement

    case 5:
        return; // Return to the main menu
    }

    printf("+----+------------------+---------------+--------------------------+\n"); // Print table top border
    printf("| %-2s | %-16s | %-13s | %-24s |\n",
           "#", "Name", "Phone", "Email"); // Print table column headings
    printf("+----+------------------+---------------+--------------------------+\n"); // Print table separator

    for (int i = 0; i < addressBook->contactCount; i++) // Loop through all contacts
    {
        printf("| %-2d | %-16s | %-13s | %-15s\n",
               i + 1, // Display contact serial number
               addressBook->contacts[i].name, // Display contact name
               addressBook->contacts[i].phone, // Display contact phone number
               addressBook->contacts[i].email); // Display contact email
        printf("+----+------------------+---------------+--------------------------+\n"); // Print table row border
    }
    printf("Total Contacts:%d\n", addressBook->contactCount); // Display total number of contacts

    order(addressBook); // Arrange contacts in the required order
    saveContactsToFile(addressBook); // Save updated contacts to the file
    char call[4]; // Store the user's response
    printf("Do you want to edit more!![yes/No]: "); // Ask whether the user wants to edit another contact
    scanf(" %s", call); // Read the user's response
    if (strcmp(call, "yes") == 0 || strcmp(call, "Yes") == 0 || strcmp(call, "YES") == 0) // Check whether the user wants to continue
        return edit(addressBook); // Call edit again
    else
        return; // Exit the edit function
}