#ifndef CONTACT_H
#define CONTACT_H
#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);// Creates a new contact with name, phone number, and email.
int searchContact(AddressBook *addressBook);// Searches for a contact using name, phone number, or email
void editContact(AddressBook *addressBook);// Edits the details of an existing contact.
void deleteContact(AddressBook *addressBook);// Deletes a selected contact from the Address Book.
void listContacts(AddressBook *addressBook);// Loads previously saved contacts from the file into the Address Book.
void initialize(AddressBook *addressBook);// Initializes the Address Book and loads saved contacts.
void saveContactsToFile(AddressBook *AddressBook);// Saves all contacts from the Address Book into the file.

#endif
