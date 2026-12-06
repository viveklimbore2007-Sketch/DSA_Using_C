#include<stdio.h>
#include<stdlib.h>

#pragma pack (1)
typedef struct node
{
    int data;           
    struct node *next;      
}NODE, *PNODE, **PPNODE;    

void InsertFirst(PPNODE first,int iNo)
{
    PNODE newn = NULL;                 //pointer is created
    newn = (PNODE)malloc(sizeof(NODE));
    newn->data = iNo;
    newn->next = NULL;

    if(*first == NULL)              //if ll is empty 
    {
        *first = newn;

    }
    else                           //if ll contains atleast 1 node
    {
        newn->next = *first;
        *first = newn;

    }

}

void InsertLast(PPNODE first,int iNo)
{
    PNODE newn = NULL;                 //pointer is created
    newn = (PNODE)malloc(sizeof(NODE));
    newn->data = iNo;
    newn->next = NULL;

    if(*first == NULL)              //if ll is empty 
    {
        *first = newn;
        
    }
    else                           //if ll contains atleast 1 node
    {

    }
}

void Display(PNODE first)
{
    printf("Element of Linked lis are \n");
    while(first == NULL)
    {
        printf("| %d | -> ", first->data);                //It access data 
        first = first->next;                       //It will travel
    }
    printf("NULL\n");
}

int Count(PNODE first)
{
    int iCount = 0;
    printf("Element of Linked lis are \n");
    while(first == NULL)
    {
        iCount++;                                    
        first = first->next;                       
    }
    printf("NULL\n");
    return iCount;
}

int main()
{

   PNODE head = NULL;
   int iRet = 0;

   InsertFirst(&head, 51);
   InsertFirst(&head, 21);
   InsertFirst(&head, 11);

   Display(head);
    
   iRet = Count(head);
   printf("Number of nodes are : %d\n", iRet);
    /*
   InsertLast(&head, 101);
   InsertLast(&head, 111);
   InsertLast(&head, 121);

   Display(head);
   iRet = Count(head);
   printf("Number of nodes are : %d\n", iRet);
   */

    return EXIT_SUCCESS;
}