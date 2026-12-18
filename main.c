/* HARISITH.K
   26015B
   ADDRESS BOOK PROJECT
*/
#include <stdio.h>
#include "contact.h"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
        printf(YELLOW"----------------------------------------------------------------------\n");
        printf("----------------------------------------------------------------------");
        printf("\n                      Address Book Menu\n");
        printf("----------------------------------------------------------------------\n");
        printf("----------------------------------------------------------------------\n"RESET);

    do {
        
        printf(GREEN"1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n"RESET);
        printf(BLUE"\nEnter your choice : "RESET);
    
        if (scanf("%d", &choice) != 1)
        {
            printf(RED "\nPlease enter numbers only!\n" RESET);
            while (getchar() != '\n');
            continue;
        }
        switch (choice) {
            case 1:
                createContact(&addressBook); //For Creating a contact
                break;
            case 2:
                searchContact(&addressBook);//For Searching the contact
                break;
            case 3:
                editContact(&addressBook);//For editing the contact
                break;
            case 4:
                deleteContact(&addressBook);//For deleting the contact
                break;
            case 5:
                listContacts(&addressBook);// Sort contacts based on the chosen criteria
                break;
            case 6:
                printf(YELLOW"\nSaving and Exiting...\n"RESET);
                saveContactsToFile(&addressBook);// Save contacts to file
                break;
            default:
                printf(RED"\nInvalid choice. Please try again.\n"RESET);
        }
    } while (choice != 6);
    
       return 0;
}
