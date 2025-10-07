#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("contacts.csv","w");
    if(fp == NULL)
    {
        printf(".CSV File not found\n");
        return;
    }
    fprintf(fp,"%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("contacts.csv","r+");//Send the address of file to pointer fp.
    if(fp == NULL)
    {
        printf(".CSV File not found\n");
        return;
    }
    fscanf(fp,"%d\n",&addressBook->contactCount);//read the value of integer from file and store it in contactCount.
    for(int i=0;i<addressBook->contactCount;i++)//Loop to load contents into structure from file
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);//Close the file
}
