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

    if(*first == NULL)      //If LL is empty
    {
        *first = newn;
    }
    //Don't mix both the conditions because both of them are based on different conditions
    else                    //If LL contains atleast 1 node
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
    else                        //If LL contains atleast 1 node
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
    int iCount = 0;

    while(first != NULL)
    {
        iCount++;
        first = first -> next;
    }
    return iCount;

}

int main()
{
    PNODE head = NULL;
    int iRet = 0;

    InsertFirst(&head,51);
    InsertFirst(&head,21);
    InsertFirst(&head,11);
    
    Display(head);

    iRet = Count(head);
    printf("Number of nodes are : %d\n", iRet);

    /*
    InsertLast(&head,101);
    InsertLast(&head,111);
    InsertLast(&head,121);

    Display(head);

    iRet = Count(head);
    rintf("Number of nodes are : %d\n", iRet);
    */
 
    return EXIT_SUCCESS;
}