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
    PNODE temp = NULL;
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
        temp = *first;

        while(temp -> next != NULL)         //type 2 loop
        {
            temp = temp -> next;
        }
        temp -> next = newn;
    }

}

void DeleteFirst(PPNODE first)
{
    PNODE temp = NULL;

    if(*first == NULL)                      //When there in no 
    {
        return;
    }
    else if((*first) -> next == NULL)       //When there is one node
    {
        free(*first);
        *first = NULL;
    }
    else                        //When there are more than one node
    {
        temp = *first;          //In this we have 1st holded address of first node
        *first = (*first)->next;    
        free(temp);
    }
}

void DeleteLast(PPNODE first)
{
PNODE temp = NULL;

    if(*first == NULL)                      //When there in no 
    {
        return;
    }
    else if((*first) -> next == NULL)       //When there is one node
    {
        free(*first);
        *first = NULL;
    }
    else                        //When there are more than one node
    {
        temp = *first;

        while(temp -> next -> next != NULL)
        {
            temp = temp->next;
        }

        free(temp->next);
        temp -> next = NULL;
    }
}
void Display(PNODE first)
{
    printf("Elements of the linked list are : \n");
    
    while(first != NULL)
    {
        printf("| %d | -> ", first->data);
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

void InsertAtPos(PPNODE first, int iNo, int iPos)
{}

void DeleteAtPos(PPNODE first, int iPos)
{}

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

    
    InsertLast(&head,101);
    InsertLast(&head,111);
    InsertLast(&head,121);

    Display(head);

    iRet = Count(head);
    printf("Number of nodes are : %d\n", iRet);

    DeleteFirst(&head);
    Display(head);

    iRet = Count(head);
    printf("Number of nodes are : %d\n", iRet);

    DeleteLast(&head);
    Display(head);

    iRet = Count(head);
    printf("Number of nodes are : %d\n", iRet);
    
    return EXIT_SUCCESS;
}