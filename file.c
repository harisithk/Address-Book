#include <stdio.h>
#include "file.h"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"
#define RED     "\033[31m"

void saveContactsToFile(AddressBook *addressBook) { //Save the contact to file
    FILE *fp=fopen("contacts.txt","w");
    if(fp==NULL)
    {
        printf(CYAN"Unable to open file\n"RESET);
        return;
    }
    fwrite(addressBook,sizeof(AddressBook),1,fp);
    fclose(fp);
  
}

void loadContactsFromFile(AddressBook *addressBook) {//Sort contacts based on the chosen criteria
    FILE *fp=fopen("contacts.txt","r");
    if(fp==NULL)
    {
        printf(RED"No contacs found\n"RESET);
        return;
    }
    while(fread(&addressBook->contacts[addressBook->contactCount],sizeof(Contact),1,fp)==1)
    {
        addressBook->contactCount++;
    }
    fclose(fp);
}
