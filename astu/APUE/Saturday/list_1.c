/*************************************************************************
        > File Name: list_1.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 08时59分28秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int DataType;
typedef struct node {
    DataType data;
    struct node *next;
} LinkNode, *LinkList;

LinkList createList(){
    LinkList head = (LinkList)malloc(sizeof(LinkNode));
    head -> next = NULL;
    return head;
}

void insertTail(LinkList head, DataType data){
    LinkList newNode = (LinkList)malloc(sizeof(LinkNode));
    newNode -> data = data;
    newNode -> next = NULL;

    LinkList p = head;
    while (p->next != NULL){
        p = p->next;
    }
    p -> next = newNode;
}

void printList(LinkList head){
    LinkList p = head -> next;
    while(p != NULL){
        printf("%d",p->data);
        if(p->next != NULL){
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}
void reverse(LinkList head){
    LinkList prev = NULL;
    LinkList curr = head->next;
    LinkList next = NULL;
    head->next=NULL;
    while(curr!=NULL){
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head->next = prev;
}
int main(void){
    LinkList list = createList();
    insertTail(list,3);
    insertTail(list,6);
    insertTail(list,2);
    insertTail(list,1);
    insertTail(list,7);
    insertTail(list,5);
    insertTail(list,7);
    insertTail(list,6);

    printf("原链表：");
    printList(list);

    reverse(list);

    printf("逆序后：");
    printList(list);

    return 0;
}
