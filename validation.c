#include <stdio.h>       // Standard input and output functions
#include <string.h>      // String handling functions
#include "contact.h"     // Include contact structure and function declarations

void validate_name(AddressBook addressBook[], char temp_name[])
{
    int i, correct = 0, count = 0; // Declare loop counter, validation status, and name length counter
    while (temp_name[count]) // Loop until the end of the name
    {
        count++; // Increase the name length counter
    }

    if (count >= 3) // Check whether the name contains at least 3 characters
    {
        for (i = 0; temp_name[i] != '\0'; i++) // Traverse each character of the name
        {
            if ((temp_name[i] >= 'a' && temp_name[i] <= 'z') || (temp_name[i] >= 'A' && temp_name[i] <= 'Z') || temp_name[i] == ' ') // Check whether the character is an alphabet or space
            {
                correct = 1; // Mark the character as valid
            }
            else
            {
                printf("Name not in correct format\n"); // Display invalid name format message
                correct = 0; // Mark the name as invalid
                printf("Enter the Name: "); // Ask the user to enter the name again
                scanf(" %[^\n]", temp_name); // Read the updated name
                validate_name(addressBook, temp_name); // Validate the updated name recursively
            }
        }
    }
    else
    {
        printf("Name length is less than 3\n"); // Display message when the name is too short
        correct = 0; // Mark the name as invalid
        printf("Enter the Name: "); // Ask the user to enter the name again
        scanf(" %[^\n]", temp_name); // Read the updated name
        validate_name(addressBook, temp_name); // Validate the updated name recursively
    }


}

void validate_phone(AddressBook addressBook[], char temp_phone[])
{

    int i, j, count = 0; // Declare loop counters and phone number length counter
    while (temp_phone[count]) // Loop until the end of the phone number
    {
        count++; // Increase the phone number length counter
    }

    while (1) // Repeat until no duplicate phone number is found
    {
        for (i = 0; i < addressBook->contactCount; i++) // Traverse all existing contacts
        {
            if (strcmp(temp_phone, addressBook->contacts[i].phone) == 0) // Check whether the phone number already exists
            {
                printf("phone already exists!\n"); // Display duplicate phone number message
                printf("Enter the Phone Number: "); // Ask the user to enter another phone number
                scanf(" %s", temp_phone); // Read the new phone number
                validate_phone(addressBook, temp_phone); // Validate the new phone number recursively
                break; // Exit the current loop
            }
        }

        if (i == addressBook->contactCount) // Check whether no duplicate phone number was found
            break; // Exit the duplicate checking loop
    }

    if ((temp_phone[0] >= '6' || temp_phone[0] <= '9') && count ==10) // Check the first digit condition and phone number length
    {
        for (i = 0; temp_phone[i] != '\0'; i++) // Traverse each digit of the phone number
        {
            if (temp_phone[i] >= '0' && temp_phone[i] <= '9') // Check whether the character is a digit
            {
                continue; // Continue checking the next character
            }
            else
            {
                printf("Phone number not in correct format\n"); // Display invalid phone number format message
                printf("Enter the Phone Number: "); // Ask the user to enter the phone number again
                scanf(" %s", temp_phone); // Read the updated phone number
                validate_phone(addressBook, temp_phone); // Validate the updated phone number recursively
            }
        }
    }
    else
    {
        printf("Phone number not in correct format\n"); // Display invalid phone number format message
        printf("Enter the Phone Number: "); // Ask the user to enter the phone number again
        scanf(" %s", temp_phone); // Read the updated phone number
        validate_phone(addressBook, temp_phone); // Validate the updated phone number recursively
    }
}

void validate_email(AddressBook addressBook[], char temp_email[])
{
    int i, upper = 0, count = 0; // Declare loop counter, uppercase counter, and email length counter
    for (i = 0; temp_email[i] != '\0'; i++) // Traverse each character of the email
    {
        if (temp_email[i] >= 'A' && temp_email[i] <= 'Z') // Check whether the character is uppercase
        {
            temp_email[i] += 32; // Convert the uppercase character to lowercase
        }
    }
    while (1) // Repeat until no duplicate email is found
    {
        for (i = 0; i < addressBook->contactCount; i++) // Traverse all existing contacts
        {
            if (strcmp(temp_email, addressBook->contacts[i].email) == 0) // Check whether the email already exists
            {
                printf("Email already exists!\n"); // Display duplicate email message
                printf("Enter the Email: "); // Ask the user to enter another email
                scanf(" %s", temp_email); // Read the new email
                validate_email(addressBook, temp_email); // Validate the new email recursively
                break; // Exit the current loop
            }
        }

        if (i == addressBook->contactCount) // Check whether no duplicate email was found
            break; // Exit the duplicate checking loop
    }

    com(addressBook, temp_email); // Validate the email's .com ending
}

void com(AddressBook addressBook[], char temp_email[])
{

    int count = 0, i, j = 0; // Declare email length counter, loop counter, and matching character counter
    char last[10] = ".com"; // Store the required email ending

    while (temp_email[count]) // Loop until the end of the email
    {
        count++; // Increase the email length counter
    }
    for (i = count - 4; temp_email[i] != '\0'; i++) // Check the last four characters of the email
    {
        if (temp_email[i] == last[j]) // Compare the current character with the required .com character
        {
            j++; // Move to the next character in the required ending
        }
        else
        {
            printf(".com Not in Correct foramt or Not found!!\n"); // Display invalid .com ending message
            printf("Enter the Email: "); // Ask the user to enter the email again
            scanf(" %s", temp_email); // Read the updated email
            return validate_email(addressBook, temp_email); // Validate the updated email again

            // return 0; // Commented-out return statement
        }
    }
    if (j == 4) // Check whether all four characters of .com matched
        at(addressBook, temp_email, count); // Validate the @ symbol and its position
}

void at(AddressBook addressBook[], char temp_email[], int length)
{
    int i, j = 0, last=0; // Declare loop counters and position of the @ symbol
    while(temp_email[last]!='@') // Find the position of the @ symbol
    {
        last++; // Move to the next character
    }

    // printf("%d\n",length-10); // Commented-out statement to display email length information
    if(temp_email[last]=='@' &&temp_email[last+1]=='.' ) // Check whether @ is immediately followed by a dot
        {
            printf("Need a Character in between @ and .\n"); // Display missing character message
            printf("Enter the Email: "); // Ask the user to enter the email again
            scanf(" %s", temp_email); // Read the updated email
            return validate_email(addressBook, temp_email); // Validate the updated email again
        }
    for (i = 0; i < last; i++) // Check the characters before the @ symbol
        if (temp_email[i] == '@') // Check whether another @ symbol exists
        {
            printf("@ occured more times:\n"); // Display multiple @ symbol message
            printf("Invalid Email....\n"); // Display invalid email message
            printf("Enter the Email: "); // Ask the user to enter the email again
            scanf(" %s", temp_email); // Read the updated email
            return validate_email(addressBook, temp_email); // Validate the updated email again
        }
    format(addressBook, temp_email, length); // Validate the email format

    // if (ret == 1) // Commented-out condition
    //     if (j == length - last) // Commented-out length comparison
    //     {
    //         printf("temp_email: %s\n", temp_email); // Commented-out email display
    //     }
}

void format(AddressBook addressBook[], char temp_email[], int length)
{
    int i, j, check=0, found = 0; // Declare loop counters and email validation variables
     while(temp_email[check]!='@') // Find the position of the @ symbol
    {
        check++; // Move to the next character
    }

    for (i = 0; i < check; i++) // Traverse characters before the @ symbol
    {
        if ((temp_email[i] >= 'a' && temp_email[i] <= 'z') || (temp_email[i] >= '0' && temp_email[i] <= '9')) // Check whether the character is a lowercase letter or digit
        {
            continue; // Continue checking the next character
        }
        else
        {
            printf("Invalid Email....\n"); // Display invalid email message
            printf("Enter the Email:"); // Ask the user to enter the email again
            scanf("%s", temp_email); // Read the updated email
            validate_email(addressBook, temp_email); // Validate the updated email again
        }
    }
    if (strlen(temp_email) <= 10) // Check whether the email length is 10 characters or less
    {
        printf("Gmail Length is too low!!\n"); // Display email length error message

        printf("Enter the Temporary Email:"); // Ask the user to enter the email again
        scanf("%s", temp_email); // Read the updated email
        validate_email(addressBook, temp_email); // Validate the updated email again
    }
}