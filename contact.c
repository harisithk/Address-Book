/* HARISITH.K
   26015B
   ADDRESS BOOK PROJECT
*/
#include <stdio.h>
#include <stdlib.h>
#include<ctype.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"
void create_name(char *name1,AddressBook *addressBook);
void create_number(char *number1,AddressBook *addressBook);
void create_mail(char *mail1,AddressBook *addressBook);
int search_by_name(AddressBook *addressBook);
int search_by_number(AddressBook *addressBook);
int search_by_Email(AddressBook *addressBook);
void editname(AddressBook *addressBook,int index);
void editnumber(AddressBook *addressBook,int index);
void editmail(AddressBook *addressBook,int index);

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    int i,j=0;
    printf(YELLOW"----------------------------------------------------------------------\n");
    printf("%-5s %-25s %-15s %-30s\n","S.No","NAME","PHONE","EMAIL ID");
    printf("----------------------------------------------------------------------\n");
    for(i=0;i<addressBook->contactCount;i++)
    {
        j++;
        printf("%-5d %-25s %-15s %-30s\n",j,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("----------------------------------------------------------------------\n"RESET);
    if(addressBook->contactCount==0)
    {
        printf(YELLOW"\nNo contacts Found!!\n"RESET);
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name1[50]={0};
    char number1[50]={0};
    char mail1[50]={0};


    create_name(name1,addressBook); //creating the name
    if(name1[0]!='\0')
    {
        create_number(number1,addressBook); //creating the number
        if(name1[0]!='\0')
        {
            create_mail(mail1,addressBook); //creating the Email
        }
        if(name1[0]!='\0' && number1[0]!='\0' && mail1[0]!='\0')
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name,name1);
            strcpy(addressBook->contacts[addressBook->contactCount].phone,number1);
            strcpy(addressBook->contacts[addressBook->contactCount].email,mail1);
            addressBook->contactCount++;

        }
    }    
    printf(YELLOW"\nContact created successfully...\n"RESET);
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice,index;
    
    do
    {
    printf(BLUE"\nEnter the valid option:");
    printf("\n1.Search by name");
    printf("\n2.Search by number");
    printf("\n3.Search by Email\n");
    printf("\nEnter the choice : "RESET);
    if (scanf("%d", &choice) != 1)
        {
            printf(RED "\nPlease enter numbers only!\n" RESET);
            while (getchar() != '\n');
            continue;

        }
    switch(choice)
    {
        case 1:
        index=search_by_name(addressBook);
        return index;
        break;
        case 2:
        index=search_by_number(addressBook);
        return index;
        break;
        case 3:
        index=search_by_Email(addressBook);
        return index;
        break;
        default:
        printf(RED"\nInvalid choice.Please Try Again.\n"RESET);
    }
}while(choice<1 || choice>=4);
}
int search_by_name(AddressBook *addressBook)
{
    /* Define the logic for searching name */
    char name[20];
    int i,flag=0,j=0,temp=0,count=0,index,choice,matchindex;
    printf(BLUE"\nEnter the name : "RESET);
    scanf(" %[^\n]",name);

    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            matchindex=i;
            j++;
            flag=1;
            if(temp==0)
            {
            printf(YELLOW"---------------------------------------------------------------------------\n");
            printf("%-5s %-25s %-15s %-30s\n","S.No","NAME","PHONE","EMAIL ID");
            printf("---------------------------------------------------------------------------\n");
            temp=1;
            }
            printf("%-5d %-25s %-15s %-30s\n",j,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
        }
        
    }
    if(temp==1)
    {
        printf("---------------------------------------------------------------------------\n"RESET);
    }
    if(flag==0)
    {
        printf(RED"\nNo contacts found\n"RESET);
        return -1;
    }
    /* Searching repeated Name by number and email*/
    if(count>1)
    {
         do
        {
            printf("\n1.Search by number");
            printf("\n2.Search by Email\n");
            printf("\nEnter the choice : "RESET);
            if (scanf("%d", &choice) != 1)
            {
                printf(RED "\nPlease enter numbers only!\n" RESET);
                while (getchar() != '\n');
                continue;

            }
            switch(choice)
            {
                case 1:
                index=search_by_number(addressBook);
                return index;
                break;
                case 2:
                index=search_by_Email(addressBook);
                return index;
                default:
                printf(RED"\nEnter the valid option\n"RESET);
            }
        }while (choice!=1 && choice!=2);
    }
    
    if(count==1)
    {
        return matchindex;
    }
}
int search_by_number(AddressBook *addressBook)
{
    /*Define the logic for searching number */
    char number[20];
    int i,j=0,flag=0;
    printf(BLUE"\nEnter the number : "RESET);
    scanf(" %[^\n]",number);

    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,number)==0)
        {
            j++;
            flag=1;
            printf(YELLOW"--------------------------------------------------------------------------\n");
            printf("%-5s %-25s %-15s %-30s\n","S.No","NAME","PHONE","EMAIL ID");
            printf("---------------------------------------------------------------------------\n");
             printf("%-5d %-25s %-15s %-30s\n",j,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("--------------------------------------------------------------------------\n"RESET);
            return i;
        }
    }
    if(flag==0)
    {
        printf(RED"\nNo contacts found\n"RESET);
        return -1;
    }
}
int search_by_Email(AddressBook *addressBook)
{
    /*Define the logic for searching Email*/
    char mail[20];
    int i,j=0,flag=0;
    printf(BLUE"\nEnter the Email : "RESET);
    scanf(" %[^\n]",mail);

    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail)==0)
        {
            j++;
            flag=1;
            printf(YELLOW"---------------------------------------------------------------------------\n");
            printf("%-5s %-25s %-15s %-30s\n","S.No","NAME","PHONE","EMAIL ID");
            printf("---------------------------------------------------------------------------\n");
             printf("%-5d %-25s %-15s %-30s\n",j,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("-----------------------------------------------------------------------------\n"RESET);
            return i;
        }
    }
    if(flag==0)
    {
        printf(RED"\nNo contacts found\n"RESET);
        return -1;
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice,index;
    index=searchContact(addressBook);
    if(index!=-1)
    {
    do
    {
        printf(BLUE"\n1.Edit name");
        printf("\n2.Edit number");
        printf("\n3.Edit email\n");
        printf("\nEnter the choice : "RESET);
        if (scanf("%d", &choice) != 1)
        {
            printf(RED "\nPlease enter numbers only!\n" RESET);
            while (getchar() != '\n');
            continue;

        }

        switch(choice)
        {
            case 1:
            editname(addressBook,index);
            break;
            case 2:
            editnumber(addressBook,index);
            break;
            case 3:
            editmail(addressBook,index);
            break;
            default:
            printf("Ivalid choice.Please Try Again");
        }
    }while(choice<1 || choice>=4);
    printf(YELLOW"\nContact Edited Successfullly\n"RESET);
}
    return;
}
void editname(AddressBook *addressBook,int index)
{
    /*Define the logic for edit Name*/
    char name1[50]={0};
    create_name(name1,addressBook);//calling the function to edit name
    if(name1[0]!='\0')
    {
        strcpy(addressBook->contacts[index].name,name1);
    }
    return;
}
void editnumber(AddressBook *addressBook,int index)
{
    /*Define the logic for edit Name*/
    char number1[50]={0};
    create_number(number1,addressBook);//calling the function to edit number
    if(number1[0]!='\0')
    {
        strcpy(addressBook->contacts[index].phone,number1);
    }
    return;
}
void editmail(AddressBook *addressBook,int index)
{
    /*Define the logic for edit Name*/
    char mail1[50]={0};
    create_mail(mail1,addressBook);//calling the function to edit email
    if(mail1[0]!='\0')
    {
        strcpy(addressBook->contacts[index].email,mail1);
    }
    return;
}   


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int i,flag;
    int index=searchContact(addressBook);//calling the function for search the contact to delete
    if(index!=-1)
    {
        printf(BLUE"Do you want to delete contact?\n1.YES\n0.N0");
        printf("\nEnter your choice : "RESET);
        scanf("%d",&flag);
        if(flag)
        {
        for(i=index;i<addressBook->contactCount;i++)
        {
            strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
            strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
            strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
            addressBook->contactCount--;
        }
        printf(YELLOW"\nContact deleted Successfully\n"RESET);
    }
    }
   
}

void create_name(char *name1,AddressBook *addressBook)
{
    /*Define the logic for Creating Name*/
    int flag=3;
while(flag!=0)
{
int temp=0,i,count=0,countspace=0,countdot=0;
char name[20];
printf(BLUE"Enter the name : "RESET);
scanf(" %[^\n]",name);
/*Validations for creating Name*/
if(strlen(name)>=3)
{
   for(i=0;name[i]!='\0';i++)
   {
        if(isalpha(name[i]))
        {
            count++;
        }
        if(isalpha(name[i])==0 && name[i]!=' ' && name[i]!='.')
        {
            temp=1;
            printf(RED"Name should contain only alphabets, one dot and spaces.");
            printf("\nRemaing chances left %d\n"RESET"",--flag);
            break;
        }
   }
   if(temp==0)
   {
    if(count>=3)
    {
        for(i=0;name[i]!='\0';i++)
        {
            if(name[i]==' ')
            {
                countspace++;
            }
            if(name[i]=='.')
            {
                countdot++;
            }
        }
        if(countdot<=1 && countspace<=3)
        {
            strcpy(name1,name);
            return;
        }
        
        else
        {
            printf(RED"Name should conatain one dot and space must be less than or equal to three.");
            printf("\nRemaining chanve left %d\n"RESET"",--flag);
        }
    }
else
{
    printf(RED"Name must contain at least 3 alphabets. ");
    printf("\nRemaing chances left %d\n"RESET"",--flag);
}
}
}
else
{
    printf(RED"Name must contain at least 3 characters. ");
    printf("\nRemaing chances left %d\n"RESET"",--flag);
}
}
}
void create_number(char *number1,AddressBook *addressBook)
{
    /*Define the logic for Creating Number*/
    int flag=3;
    while(flag!=0)
    {
    char number[20];
    int i,temp=0,temp2=0;
    printf(BLUE"Enter the number : "RESET);
    scanf(" %[^\n]",number);
    /*Validations for creating Number*/
    if(strlen(number)==10)
    {
        for(i=0;number[i]!='\0';i++)
        {
        if(isdigit(number[i]))
        continue;
        else
        {
            temp=1;
            printf(RED"Phone numbers should be only in digits.");
            printf("\nRemaining chance left %d\n"RESET"",--flag);
            break;
        }
       }
        if(temp==0)
        {
            if(number[0]>='6' && number[0]<='9')
            {
                for(i=0;i<addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].phone,number)==0)
                    {
                        temp2=1;
                        break;
                    }
                }
                if(temp2==0)
                {
                    strcpy(number1,number);
                    return;
                }
                else
                {
                    printf(RED"Number is already exist, Enter new number.");
                    printf("\nRemaining chance left %d\n"RESET"",--flag);
                }
            }
            else
            {
                printf(RED"Number should start from 6 to 9.");
                printf("\nRemaining chance left %d\n"RESET"",--flag);
            }
        }
    }
    else
    {
        printf(RED"Number should contains ten digits.\n");
        printf("Remaining chance left %d\n"RESET"",--flag);
    }
}
}
void create_mail(char *mail1,AddressBook *addressBook)
{
    /*Define the logic for Creating mail*/
    int flag=3;
    while(flag!=0)
    {
    char mail[50];
    int i,count=0,temp=1,count2=0,temp2=0;
    printf(BLUE"Enter the mail id: "RESET);
    scanf(" %[^\n]",mail);
    /*Validations for creating mail*/
    for(i=0;mail[i]!='\0';i++)
    {
        if(mail[i]=='@')
        {
            count++;
        } 
        else if(mail[i]=='.')
        {
            count2++;
        }   
    }
    if(count!=1 || count2!=1)
    {
        printf(RED"Email must contain only one @ and one dot.");
        printf("\nRemaining chance left %d\n"RESET"",--flag);
        temp=0;
    }
    if(temp)
    {
        int at_position=0;
        int dot_position=0;
        for(i=0;mail[i]!='\0';i++)
        {
            if(mail[i]=='.')
            {
                dot_position=i;
            }
            if(mail[i]=='@')
            {
                at_position=i;
            }
        }
        if(dot_position<at_position)
        {
            printf(RED"Dot must appear after @ symbol.");
            printf("\nRemaining chance left %d\n"RESET"",--flag);
            temp=0;
        }
        else if(dot_position==at_position+1)
        {
            printf(RED"Atleast one character contain between @ and .");
            printf("\nRemaining chance left %d\n"RESET"",--flag);
            temp=0;
        }
    }
    if(temp)
    {
    for(i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].email,mail)==0)
                {
                    temp2=1;
                    break;
                }
        }
            if(temp2==0)
                {
                    strcpy(mail1,mail);
                    return;
                }
            else
                {
                    printf(RED"Email is already exist, Enter a new Email.");
                    printf("\nRemaining chance left %d\n"RESET"",--flag);
                    temp=0;
                }
     }
  }
}

    

