// Documentation
/*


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
            }while (sortChoice < 1|| sortChoice >4);
            
            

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
        }
        while (choice != 6)
            ;

        return 0;
    }
