// Documentation
/*

Name       : Nivendhiran K
Student_ID : 26025_138
Batch_ID   : 26025
Start Date :
End Date   :


DESCRIPTION : The following functions are implemented in the Address Book project to manage contacts:

createContact()       : Collects a name, mobile number, and email from the user.
                      : Validates the entered details and checks for duplicate phone numbers or email addresses.
                      : Stores the valid contact in memory and saves the updated list to a file.

searchContact()       : Allows the user to search by name, mobile number, or email address.
                      : Displays all matching contacts with their index numbers.
                      : Returns to the menu when the user selects the back option or when a match is found.

editContact()         : Searches for a contact and displays all matching records.
                      : Lets the user select one contact by its displayed index.
                      : Allows editing of the name, phone number, or email and saves the updated details.

deleteContact()       : Searches for a contact and displays all matching records.
                      : Lets the user select one contact by its displayed index.
                      : Removes the selected contact, shifts the remaining contacts, and updates the saved file.

listContacts()        : Sorts and displays all saved contacts in a formatted table.
                      : The user can choose sorting by name, phone number, or email address.
                      : Uses bubble sort to arrange the contacts in ascending order.

saveContactsToFile()  : Writes all current contacts to "contacts.txt" in comma-separated format.
                      : Ensures that contact data remains available after the application is closed.

initialize()          : Sets the contact count to zero before starting the application.
                      : Loads previously saved contacts from "contacts.txt" into memory.

saveAndExit()         : Saves the latest contact list before closing the application.
                      : Terminates the program after the save operation is completed.
*/


#include <stdio.h>
#include <unistd.h>
#include <ctype.h>
#include "contact.h"

    int main()
{
    printf("================ADDRESS BOOK====================\n");
    int choice;
    int dash, space;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        do
        {
            printf("Enter your choice: ");
            if (scanf(" %d", &choice) != 1)
            {
                printf("Invalid input! Enter a number.\n");
                printf("\nAddress Book Menu:\n");
                printf("1. Create contact\n");
                printf("2. Search contact\n");
                printf("3. Edit contact\n");
                printf("4. Delete contact\n");
                printf("5. List all contacts\n");
                printf("6. Exit\n");
                while (getchar() != '\n')
                    ;
                choice = 0;
            }
            else if (choice < 1 || choice > 6)
            {
                printf("Invalid choice! Try again.\n");
                printf("\nAddress Book Menu:\n");
                printf("1. Create contact\n");
                printf("2. Search contact\n");
                printf("3. Edit contact\n");
                printf("4. Delete contact\n");
                printf("5. List all contacts\n");
                printf("6. Exit\n");
            }

        } while (choice < 1 || choice > 6);
        switch (choice)
        {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;
        case 4:
            deleteContact(&addressBook);
            break;
        case 5:
            printf("Select sort criteria:\n");
            printf("1. Sort by name\n");
            printf("2. Sort by phone\n");
            printf("3. Sort by email\n");
            printf("4.Back to Main Menu:\n");
            printf("Enter your choice: ");
            int sortChoice;
            do
            {
                if ((scanf("%d", &sortChoice) != 1))
                {
                    printf("Invalid choice! Enter Numbers Only!!\n");
                    printf("Select sort criteria:\n");
                    printf("1. Sort by name\n");
                    printf("2. Sort by phone\n");
                    printf("3. Sort by email\n");
                    printf("4.Back to Main Menu:\n");
                    printf("Enter your choice: ");
                    while (getchar() != '\n')
                        ;
                }
                else if (sortChoice < 1 || sortChoice > 4)
                {
                    printf("Invalid choice! Try again.\n");
                    printf("Select sort criteria:\n");
                    printf("1. Sort by name\n");
                    printf("2. Sort by phone\n");
                    printf("3. Sort by email\n");
                    printf("4.Back to Main Menu:\n");
                    printf("Enter your choice: ");
                }
            } while (sortChoice < 1 || sortChoice > 4);

            listContacts(&addressBook, sortChoice);
            break;
        case 6:
            for (int i = 0; i <= 10; i++)
            {
                printf("Saving and Exiting");
                for (dash = 0; dash <= i; dash++)
                    printf(".");
                for (space = 0; space <= 100 - i; space++)
                    printf(" ");
                printf("\r");
                fflush(stdout);
                sleep(1);
            }
            printf("\n");
            saveAndExit(&addressBook); // Save contacts to file

            // saveContactsToFile(&addressBook);
            break;
        }
    } while (choice != 6);

    return 0;
}
