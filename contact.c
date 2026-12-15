#include <stdio.h>       // Standard input and output functions
#include <stdlib.h>      // Standard library functions like exit()
#include <ctype.h>       // Character handling functions
#include <string.h>      // String handling functions
#include "contact.h"     // Include contact structure and function declarations
#include "file.h"        // Include file handling function declarations
#include "populate.h"    // Include address book population function declarations

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    if (addressBook->contactCount > 0) // Check whether contacts are available
    {
        int i, j; // Declare loop counters
        if (sortCriteria == 1) // Sort contacts based on name
        {
            for (i = 0; i < addressBook->contactCount - 1; i++) // Outer loop for sorting passes
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++) // Inner loop to compare adjacent contacts
                {
                    if (addressBook->contacts[j].name[0] > addressBook->contacts[j + 1].name[0]) // Compare the first characters of adjacent names
                    {
                        Contact temp = addressBook->contacts[j]; // Store the current contact temporarily
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; // Move the next contact to the current position
                        addressBook->contacts[j + 1] = temp; // Place the temporary contact in the next position
                    }
                }
            }
        }
        else if (sortCriteria == 2) // Sort contacts based on phone number
        {
            for (i = 0; i < addressBook->contactCount - 1; i++) // Outer loop for sorting passes
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++) // Inner loop to compare adjacent contacts
                {
                    if (addressBook->contacts[j].phone[0] > addressBook->contacts[j + 1].phone[0]) // Compare the first characters of adjacent phone numbers
                    {
                        Contact temp = addressBook->contacts[j]; // Store the current contact temporarily
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; // Move the next contact to the current position
                        addressBook->contacts[j + 1] = temp; // Place the temporary contact in the next position
                    }
                }
            }
        }
        else if (sortCriteria == 3) // Sort contacts based on email
        {
            for (i = 0; i < addressBook->contactCount - 1; i++) // Outer loop for sorting passes
            {
                for (j = 0; j < addressBook->contactCount - i - 1; j++) // Inner loop to compare adjacent contacts
                {
                    if (addressBook->contacts[j].email[0] > addressBook->contacts[j + 1].email[0]) // Compare the first characters of adjacent emails
                    {
                        Contact temp = addressBook->contacts[j]; // Store the current contact temporarily
                        addressBook->contacts[j] = addressBook->contacts[j + 1]; // Move the next contact to the current position
                        addressBook->contacts[j + 1] = temp; // Place the temporary contact in the next position
                    }
                }
            }
        }

        printf("+----+------------------+---------------+--------------------------+\n"); // Print table top border
        printf("| %-2s | %-16s | %-13s | %-24s |\n",
               "#", "Name", "Phone", "Email"); // Print table column headings
        printf("+----+------------------+---------------+--------------------------+\n"); // Print table separator

        for (int i = 0; i < addressBook->contactCount; i++) // Loop through all stored contacts
        {
            printf("| %-2d | %-16s | %-13s | %-15s\n",
                   i + 1, // Display contact serial number
                   addressBook->contacts[i].name, // Display contact name
                   addressBook->contacts[i].phone, // Display contact phone number
                   addressBook->contacts[i].email); // Display contact email
            printf("+----+------------------+---------------+--------------------------+\n"); // Print table row border
        }

        saveContactsToFile(addressBook); // Save the contact list to the file

        printf("Total contacts: %d / %d\n",
               addressBook->contactCount, MAX_CONTACTS); // Display current and maximum contact counts
    }
    else
        printf("contact count is 0!!\n"); // Display message when no contacts are available

    // printf("========================================================\n"); // Commented-out separator line
    // printf("%-22s %-20s %-30s\n", "Name", "Phone", "Email"); // Commented-out table headings
    // printf("========================================================\n"); // Commented-out separator line
    // for (i = 0; i < addressBook->contactCount; i++) // Commented-out loop for displaying contacts
    //     printf("%-20s %-15s %-30s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Commented-out contact display

    // printf("========================================================\n"); // Commented-out separator line
    // printf("Total Contacts:%d\n", addressBook->contactCount); // Commented-out total contact display
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; // Initialize the contact count to zero
    // populateAddressBook(addressBook); // Commented-out function call to populate the address book
    loadContactsFromFile(addressBook); // Load saved contacts from the file

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook); // Commented-out duplicate file loading call
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save all contacts before exiting the program
    exit(EXIT_SUCCESS); // Exit the program successfully
}

void createContact(AddressBook *addressBook)
{
    printf("================CREATE CONTACT====================\n"); // Display create contact heading
    int i, j; // Declare integer variables

    // Check whether maximum contact limit is reached
    if (addressBook->contactCount >= 100) // Check whether the address book has reached its contact limit
    {
        printf("CONTACT COUNT REACHED!!!:"); // Display maximum contact limit message
        return; // Exit the function
    }

    // Get name from the user into temporary storage
    char temp_name[20]; // Declare temporary storage for the contact name
    printf("Enter the Temporary name: "); // Ask the user to enter a name

    scanf(" %[^\n]", temp_name); // Read the name entered by the user
    temp_name[0] = toupper(temp_name[0]); // Convert the first character of the name to uppercase

    // Validate the name
    validate_name(addressBook, temp_name); // Check whether the entered name is valid

    // Get phone number from the user into temporary storage
    char temp_phone[20]; // Declare temporary storage for the phone number
    printf("Enter the Temporary number: "); // Ask the user to enter a phone number
    scanf("%s", temp_phone); // Read the phone number entered by the user

    // Validate the phone number
    validate_phone(addressBook, temp_phone); // Check whether the entered phone number is valid

    // Get email ID from the user into temporary storage
    char temp_email[20]; // Declare temporary storage for the email address
    printf("Enter the Temporary email:"); // Ask the user to enter an email address
    scanf("%s", temp_email); // Read the email address entered by the user

    // Validate the email ID
    validate_email(addressBook, temp_email); // Check whether the entered email is valid
    temp_name[0] = toupper(temp_name[0]); // Convert the first character of the name to uppercase again

    // Add the validated name, phone number and email ID
    // to the current contact in the address book
    strcpy(addressBook->contacts[addressBook->contactCount].name, temp_name); // Copy the name into the new contact
    strcpy(addressBook->contacts[addressBook->contactCount].phone, temp_phone); // Copy the phone number into the new contact
    strcpy(addressBook->contacts[addressBook->contactCount].email, temp_email); // Copy the email address into the new contact

    // Display "Contact Created Successfully"
    printf("Contact Created Successfully!"); // Display contact creation success message

    // Increment contact count
    addressBook->contactCount++; // Increase the total number of contacts
    order(addressBook); // Arrange contacts in the required order

    // STOP
}

void searchContact(AddressBook *addressBook)
{
    printf("================SEARCH CONTACT====================\n"); // Display search contact heading

    /* Define the logic for search */
    if (addressBook->contactCount > 0) // Check whether contacts are available
    {
        search(addressBook); // Call the search function
    }
    else
        printf("contact count is 0!!\n"); // Display message when no contacts are available
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    printf("================EDIT CONTACT====================\n"); // Display edit contact heading
    if (addressBook->contactCount > 0) // Check whether contacts are available
    {
        edit(addressBook); // Call the edit function
    }
    else
        printf("contact count is 0!!\n"); // Display message when no contacts are available
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    printf("================DELETE CONTACT====================\n"); // Display delete contact heading
    if (addressBook->contactCount > 0) // Check whether contacts are available
    {
        delete(addressBook); // Call the delete function
    }
    else
        printf("contact count is 0!!\n"); // Display message when no contacts are available
}