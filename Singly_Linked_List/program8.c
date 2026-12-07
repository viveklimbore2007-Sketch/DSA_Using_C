#include<stdlib.h>
#include<stdio.h>

#pragma pack(1)
struct node 
{
    int data;
    struct node *next;
};

int main()
{
    struct node obj1, obj2, obj3;
    struct node *head = NULL;
    struct node *temp = NULL;
    int iCount = 0;

    obj1.data = 11;
    obj2.data = 21;
    obj3.data = 51;

    obj1.next = &obj2;
    obj2.next = &obj3;
    obj3.next = NULL;

    head = &obj1;
    temp = head;

    while(temp != NULL)
    {
    iCount++;                       //It will count the number of nodes 
    temp = temp->next;
    }

    printf("Number of nodes are : %d\n",iCount);

    return EXIT_SUCCESS;
}