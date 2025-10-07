/*NAME : P.SHANMUKH SRINIVAS
  DATE : 17-09-2025
  DESCRIPTION : ADDRESS BOOK (PROJECT)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>
// #include "populate.h"

void listContacts(AddressBook *addressBook)
{
    // Sort contacts based on the chosen criteria.
    if(addressBook->contactCount == 0)//To validate is there any contacts there or not.
    {
        printf("No contacts found");
        return;
    }
    //Bubble sort method to sort the contacts according to names.
    for(int i=0;i<addressBook->contactCount-1;i++)//Loop to check until last index-1.
    {
        for(int j=0;j<addressBook->contactCount - i - 1;j++)//Loop to check until last index-i-1.
        {
            //To validate present index and next index based on name criteria for ascending order.
            if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name) > 0)
            {
                Contact temp = addressBook->contacts[j];//swap the contents 
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
        
    }
    
    for(int i=0;i<addressBook->contactCount;i++)//After sorting Loop to print until contactCount index.
    {
        printf("-----------------------------------------\n");
        printf("%d)",i+1);
        printf("Name : %s\n",addressBook->contacts[i].name);//Display the contents in each index.
        printf("Mobile : %s\n",addressBook->contacts[i].phone);
        printf("Email : %s\n",addressBook->contacts[i].email);
        printf("-------------------------------------------\n");
    }
    printf("No.of contacts : %d\n",addressBook->contactCount);//Print total no of contacts.
    printf("---------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
     loadContactsFromFile(addressBook);//Calling the function to load contacts into structure
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    int flag;
    //Loop to take input from user atleast one time
    do 
    {
        flag = 0;
        printf("Enter the Name : ");
        getchar();
        scanf("%[^\n]",addressBook->contacts[addressBook->contactCount].name);
        flag = valid_name(addressBook->contacts[addressBook->contactCount].name);//Calling a function and storing return value in flag.

    } while(flag);//if return value is 1 then loop will continue.
     
    int count;
    do
    {
        count = 0;
        printf("Enter the Mobile Number : ");
        scanf("%s",addressBook->contacts[addressBook->contactCount].phone);
        count = valid_phone(addressBook->contacts[addressBook->contactCount].phone);//Calling a function.
        for(int i = 0;i<addressBook->contactCount;i++)//Loop to check mobile number is unique value or not.
        {
            //Compare value of each index with present input until contactCount, if it matches print error.
            if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[addressBook->contactCount].phone) == 0)
            {
                printf("Error : Mobile number already exist\n");
                count = 1;
                break;
            }
        }

    } while (count);//if return value is 1 then loop will continue
    
    int res;
    do
    {
        res=0;
        printf("Enter the E-Mail : ");
        scanf("%s",addressBook->contacts[addressBook->contactCount].email);
        res = valid_mail(addressBook->contacts[addressBook->contactCount].email);//Calling a function.
        for(int i = 0;i<addressBook->contactCount;i++)//Loop to check email is unique or not.
        {
            //Compare value of each index with present input until contactCount, if it matches print error.
            if(strcmp(addressBook->contacts[i].email,addressBook->contacts[addressBook->contactCount].email) == 0)
            {
                printf("Error : Email already exist\n");
                res = 1;
                break;
            }
        }
        
    }while(res);
    printf("Contact Created Successfully\n");
    addressBook->contactCount ++;//Increment the contactCount.
}

void searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    int choice,res;
    do
    {
        printf("1.By name\n");
        printf("2.By phone\n");
        printf("3.By mail\n");
        printf("4.Back\n");
        printf("Enter your choice : ");
        scanf("%d",&choice);
        if(choice <= 0 || choice >= 5)//To validate choice is between 1 to 4 or not.
        {
            printf("Error : Enter a valid choice\n");
            res = 1;
            continue;
        }
        /*If user Choice by name*/
        if(choice == 1)//If user enter chioce as 1(search by name).
        {
            char name[50];
            int flag = 1;
            printf("Enter the name: ");
            getchar();
            scanf("%[^\n]",name);//Taking name from user to search
            res = valid_name(name);
            if(res)//if user did not enter a valid name
            {
                continue;//Skip the next statements and check conndition
            }

            for(int i=0;i<addressBook->contactCount;i++)//Loop to search name until contactCount.
            {
                if(strcmp(addressBook->contacts[i].name,name) == 0)//To check if any name in structure equal to input.
                {
                    flag = 0;
                    printf("Contact found\n");
                    printf("%d).Name = %s\n",i,addressBook->contacts[i].name);//Display the details.
                    printf("  Mobile : %s\n",addressBook->contacts[i].phone);
                    printf("  Email : %s\n",addressBook->contacts[i].email);
                    res = 1;
                }
            }
            if(flag)//To validate whether contact found or not.
            {
                printf("contact not found\n");
                res = 1;
            }  
        }

        /*If User choice is by mobile number*/
        if(choice == 2)
        {
            char mobile[50];
            int flag = 1;
            printf("Enter Mobile Number: ");
            scanf("%s",mobile);
            res = valid_phone(mobile);
            if(res)//if user didnot enter a valid mobile number
            {
                continue;//Skip the next statements and check conndition.
            }
            for(int i=0;i<addressBook->contactCount;i++)//Loop to search name until contactCount.
            {
                if(strcmp(addressBook->contacts[i].phone,mobile) == 0)//To check if any mobile number in structure equal to input.
                {
                    flag = 0;
                    printf("Contact found\n");
                    printf("%d)Name : %s\n",i,addressBook->contacts[i].name);//Display the contents.
                    printf(" Mobile : %s\n",addressBook->contacts[i].phone);
                    printf(" Email : %s\n",addressBook->contacts[i].email);
                    res = 1;
                }
            }
            if(flag)//To validate whether contact found or not
            {
                printf("Conatct not found\n");
                res = 1;
            }

        }
        /*If User choice is by email*/
        if(choice == 3)
        {
            char email[50];
            int flag = 1;
            printf("Enter Email: ");
            scanf("%s",email);
            res = valid_mail(email);
            if(res)//if user didnot enter a valid email
            {
                continue;//Skip the next statements and check conndition.
            }
            for(int i=0;i<addressBook->contactCount;i++)//Loop to search email until contactCount.
            {
                if(strcmp(addressBook->contacts[i].email,email) == 0)//To check if any email in structure equal to input.
                {
                    flag = 0;
                    printf("Contact found\n");
                    printf("%d)Name : %s\n",i,addressBook->contacts[i].name);//Display the contents.
                    printf(" Mobile : %s\n",addressBook->contacts[i].phone);
                    printf(" Email : %s\n",addressBook->contacts[i].email);
                    res = 1;
                }
            }
            if(flag)//To validate whether contact found or not.
            {
                printf("Conatct not found\n");
                res = 1;
            }
        }

        if(choice == 4)//If choice is 4 then stop the loop(exit).
        {
            res = 0;
        }
        
    } while (res);
    
    
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    int res;
    searchContact(addressBook);//Calling searchfunction to search contact for editing.
    int choice;
    do
    {
        //int index = searchcontact(addressBook);
        printf("1.Edit By name\n");
        printf("2.Edit By mobile\n");
        printf("3.Edit By email\n");
        printf("4.Back\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        if(choice <= 0 || choice >= 5)//To validate chioce is equal to 1 to 4 or not.
        {
            printf("Error : Enter a valid choice\n");
            res = 1;
            continue;
        }
        /*If user choice is to edit name*/
        if(choice == 1)
        {
            char str1[50];
            int index;
            printf("Enter the name: ");
            getchar();
            scanf("%[^\n]",str1);
            res = valid_name(str1);//To validate whether the user entered name is valid or not.
            if(res == 0)//If it is a valid name.
            {
               printf("Enter the index value: ");
               scanf("%d",&index);
               strcpy(addressBook->contacts[index].name,str1);
               printf("Contact changed successfully\n");
            }
        }
         /*If user choice is to edit name*/
        if(choice == 2)
        {
            char str1[50];
            int index;
            printf("Enter the mobile: ");
            getchar();
            scanf("%s",str1);
            res = valid_phone(str1);//To validate whether the user entered number is valid or not.
            if(res == 0)
            {
                for(int i = 0;i<addressBook->contactCount;i++)//Loop to check mobile number is unique value or not.
                {
                //Compare value of each index with present input until contactCount, if it matches print error.
                    if(strcmp(addressBook->contacts[i].phone,str1) == 0)
                    {
                        printf("Error : Mobile number already exist\n");
                        res = 1;
                        break;
                    }
                }
            }
            if(res == 0)//If it is a valid and unique mobile number.
            {
               printf("Enter the index value: ");
               scanf("%d",&index);
               strcpy(addressBook->contacts[index].phone,str1);
               printf("Contact changed successfully\n");
            }
        }

        if(choice == 3)
        {
            char str1[50];
            int index;
            printf("Enter the mail: ");
            getchar();
            scanf("%s",str1);
            res = valid_mail(str1);//To validate whether the user entered mail is valid or not.
            if(res == 0)
            {
                for(int i = 0;i<addressBook->contactCount;i++)//Loop to check email is unique value or not.
                {
                    //Compare value of each index with present input until contactCount, if it matches print error.
                    if(strcmp(addressBook->contacts[i].email,str1) == 0)
                    {
                        printf("Error : Email already exist\n");
                        res = 1;
                        break;
                    }
                }
            }
            if(res == 0)////If it is a valid and unique email.
            {
                printf("Enter the index value: ");
                scanf("%d",&index);
                strcpy(addressBook->contacts[index].email,str1);
                printf("Contact changed successfully\n");

            }
        }

        if(choice == 4)//If choice is 4 then stop the loop(exit).
        {
            res = 0;
        }
        

    } while (res);
    
}

void delete_by_index(AddressBook *addressBook)
{
    int index =0;
    /* Define the logic for search */
    int choice,res;
    do
    {
        int obtained_index = -1;
        printf("1.By name\n");
        printf("2.By phone\n");
        printf("3.By mail\n");
        printf("4.Back\n");
        printf("Enter your choice : ");
        scanf("%d",&choice);
        if(choice <= 0 || choice >= 5)//To validate choice is between 1 to 4 or not.
        {
            printf("Error : Enter a valid choice\n");
            res = 1;
            continue;
        }
        /*If user Choice by name*/
        if(choice == 1)//If user enter chioce as 1(search by name).
        {
            char name[50];
            int flag = 1;
            printf("Enter the name: ");
            getchar();
            scanf("%[^\n]",name);//Taking name from user to search
            res = valid_name(name);
            if(res)//if user did not enter a valid name
            {
                continue;//Skip the next statements and check conndition
            }

            for(int i=0;i<addressBook->contactCount;i++)//Loop to search name until contactCount.
            {
                if(strcmp(addressBook->contacts[i].name,name) == 0)//To check if any name in structure equal to input.
                {
                    flag = 0;
                    printf("%d).Name = %s\n",i,addressBook->contacts[i].name);//Display the details.
                    printf("  Mobile : %s\n",addressBook->contacts[i].phone);
                    printf("  Email : %s\n",addressBook->contacts[i].email);
                    obtained_index = i;
                    res = 1;
                }
            }

            if(flag)//To validate whether contact found or not.
            {
                printf("Entered contact details not found\n");
                res = 1;
            }  
        }
        
        /*If User choice is by mobile number*/
        if(choice == 2)
        {
            char mobile[50];
            int flag = 1;
            printf("Enter Mobile Number: ");
            scanf("%s",mobile);
            res = valid_phone(mobile);
            if(res)//if user didnot enter a valid mobile number
            {
                continue;//Skip the next statements and check conndition.
            }
            for(int i=0;i<addressBook->contactCount;i++)//Loop to search name until contactCount.
            {
                if(strcmp(addressBook->contacts[i].phone,mobile) == 0)//To check if any mobile number in structure equal to input.
                {
                    flag = 0;
                    printf("%d)Name : %s\n",i,addressBook->contacts[i].name);//Display the contents.
                    printf(" Mobile : %s\n",addressBook->contacts[i].phone);
                    printf(" Email : %s\n",addressBook->contacts[i].email);
                    res = 1;
                    obtained_index = i;
                    break;
                }
            }
            if(flag)//To validate whether contact found or not
            {
                printf("Entered contact details not found\n");
                // printf("Conatct not found\n");
                res = 1;
            }
            
        }
        /*If User choice is by email*/
        if(choice == 3)
        {
            char email[50];
            int flag = 1;
            printf("Enter Email: ");
            scanf("%s",email);
            res = valid_mail(email);
            if(res)//if user didnot enter a valid email
            {
                continue;//Skip the next statements and check conndition.
            }
            for(int i=0;i<addressBook->contactCount;i++)//Loop to search email until contactCount.
            {
                if(strcmp(addressBook->contacts[i].email,email) == 0)//To check if any email in structure equal to input.
                {
                    flag = 0;
                    // printf("Contact found\n");
                    printf("%d)Name : %s\n",i,addressBook->contacts[i].name);//Display the contents.
                    printf(" Mobile : %s\n",addressBook->contacts[i].phone);
                    printf(" Email : %s\n",addressBook->contacts[i].email);
                    res = 1;
                    obtained_index = i;
                    break;
                }
            }
            if(flag)//To validate whether contact found or not.
            {
                printf("Entered contact details not found\n");
                // printf("Conatct not found\n");
                res = 1;
            }
        }

        if(choice == 4)//If choice is 4 then stop the loop(exit).
        {
            res = 0;
        }
        
        if(obtained_index != -1)
        {
            printf("Enter the index value: ");
            scanf("%d",&index);
            //validate the enetered user index value with obtained index value
            if(index < 0 || index > addressBook->contactCount || index != obtained_index)
            {
                
                printf("-------------------------------\n");
                printf("Enter valid index and try again\n");
                printf("-------------------------------\n");
                
            }
            else
            {   
                for(int i=index;i<addressBook->contactCount;i++)
                {
                    addressBook->contacts[i] = addressBook->contacts[i+1];
                }
                addressBook->contactCount--;
                printf("contact deleted successfully\n");
            }
        }
    } while (res);
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    //int res,index;
    delete_by_index(addressBook);
    // printf("Enter the index value: ");
    // scanf("%d",&index);
    
    // for(int i=index;i<addressBook->contactCount;i++)
    // {
    //     addressBook->contacts[i] = addressBook->contacts[i+1];
    // }
    // addressBook->contactCount--;
    // printf("contact deleted successfully\n");
}

int valid_name(char str1[])
{
    /*Define Logic to validate name*/
    int i = 0,res=0;
    while(str1[i] != '\0')//Loop to check until null character.
    {
        //To validate whether the given name is alphabet or not and also exclude for space. 
        if(!isalpha(str1[i]) && str1[i] != ' ')
        {
            res = 1;
            printf("Error : Name should not be numbers or special characters\n");
            break;
        }
        else
        {
            res = 0;
        }
        i++;
    }
    return res;
}

int valid_phone(char str2[])
{
    /*Define Logic to validate phone number*/
    int i=0,res=0;
    while(str2[i] != '\0')//Loop to check until null character
    {
        //To validate whether given string have all numbers or not.
        if(str2[i] >= '0' && str2[i] <= '9')
        {
            res = 0;
        }
        else
        {
            printf("Error : Characters must be numbers only\n");
            res = 1;
            return res;
        }
        i++;
    }
    //To validate whether number should be 10 characters or not
    if(strlen(str2) != 10)
    {
        res = 1;
        printf("Error : Numbers should be 10 only\n");
        return res;
    }
    return res;
}

int valid_mail(char str3[])
{
    /*Define Logic to validate mail*/
    char *ptr1 = strchr(str3,'@');
    char *ptr2 = strstr(str3,".com");
    int res = 0,i=0,result=0;
    if(ptr1 == NULL)//To validate @ is present or not.
    {
        res = 1;
        printf("Error : @ not found\n");
        return res;
    }
    if(ptr2 == NULL)//To validate .com is present or not.
    {
        res = 1;
        printf("Error : .com not found\n");
        return res;
    }
    if(ptr2 - ptr1 <= 1)//To validate @ and .com is present one after one or not.
    {
        res = 1;
        printf("Any Character must be present between @ and .com\n");
        return res;
    }
    if(str3[0] == '@')//To validate that @ must not be at first
    {
        res = 1;
        printf("Error : Mail should not start with @\n");
        return res;
    }
    int n = strlen(str3) - 1;
    char *ptr = &str3[n - 3];
    if(strcmp(ptr,".com") != 0)//To validate that .com must be present last or not.
    {
        res = 1;
        printf("Error : .com should be in last\n");
        return res;
    }
    
    while(str3[i] != '\0')//Loop until null character.
    {
     
        if(str3[i] == '@')//To validate @ must not there for more than one time
        {
            result = result + 1;
        }
        if(str3[i] != '.')//To  validate that all characters are in lower case or not
        {
            if((str3[i] < 96  || str3[i] > 123) && str3[i] != 64)
            {
                res = 1;
                printf("Error : Mail should be in lower case\n");
                return res;
            }
        }
        i++;
    }
    if(result > 1)//If result is greater than 1 then @ must be there more than one time.
    {
        res = 1;
        printf("Error : @ must be present only one time\n");
        return res;
    }
    return res;
}
