#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct
{
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
void saveAndExit(AddressBook *addressBook);
void order(AddressBook *addressBook);

void validate_name(AddressBook[],char[]);
void  validate_phone(AddressBook[],char[]);
void  validate_email(AddressBook[],char[]);

void com(AddressBook[],char[]);
void at(AddressBook[],char[], int);
void format(AddressBook[],char[], int);


void search(AddressBook []);
void edit(AddressBook[]);
void delete(AddressBook[]);

#endif

