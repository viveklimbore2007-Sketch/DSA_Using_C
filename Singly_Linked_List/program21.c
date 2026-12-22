#include<stdio.h>
#include<stdlib.h>

#pragma pack(1)
typedef struct node
{
    int data;
    struct node *next;
}NODE, *PNODE, **PPNODE;

void InsertFirst(PPNODE first, int iNo)
{
    PNODE newn = NULL;
    newn = (PNODE)malloc(sizeof(NODE));

    newn->data = iNo;
    newn->next = NULL;

    if(*first == NULL)
    {
        *first = newn;
    }
    //Don't mix both the conditions because both of them are based on different conditions
    else
    {
        newn->next = *first;
        *first = newn;
    }
}

void InsertLast(PPNODE first, int iNo)
{
    int temp = 0;
    PNODE newn = NULL;
    newn = (PNODE)malloc(sizeof(NODE));

    newn->data = iNo;
    newn->next = NULL;

    if(*first == NULL)          //if LL is empty
    {
        *first = newn;
    }
    else
    {

    }

}

void Display(PNODE first)
{
    printf("Elements of the linked list are : \n");
    
    while(first != NULL)
    {
        printf("%d\n", first->data);
        first = first -> next;
    }
}

int Count(PNODE first)
{
    //Logic
    return 0;
}

int main()
{
    PNODE head = NULL;
    int iRet = 0;

    InsertFirst(&head,51);
    InsertFirst(&head,21);
    InsertFirst(&head,11);
    Display(head);

    /*
    InsertLast(&head,101);
    InsertLast(&head,111);
    InsertLast(&head,121);
    */
 
    return EXIT_SUCCESS;
}