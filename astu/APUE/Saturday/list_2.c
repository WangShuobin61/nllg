/*************************************************************************
        > File Name: list_2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 09时46分16秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int datatype;
typedef struct node{
    datatype data;
    struct node *next;
}linknode,*linklist;

linklist createlist(){
    linklist head = (linklist)malloc(sizeof(linknode));
    if(head == NULL){
        printf("内存分配失败");
        exit(1);
    }
    head -> next = NULL;
    return head;
}
void inserttail(linklist head,datatype data){
    linklist newnode = (linklist)malloc(sizeof(linknode));
    if(newnode == NULL){
        printf("内存分配失败");
        exit(1);
    }
    newnode -> data = data;
    newnode -> next = NULL;

    linklist p = head;
    while(p->next != NULL){
        p = p->next;
    }
    p -> next = newnode;
}

void printlist(linklist head){
    linklist p = head->next;
    while(p != NULL){
        printf("%d",p->data);
        if(p->next != NULL)
            printf("->");
        p = p->next;
    }
    printf("\n");
}
void reverse(linklist head){
    linklist prev = NULL;
    linklist curr = head->next;
    linklist next = NULL;
    head -> next = NULL;
    while(curr != NULL){
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head -> next = prev;
}
int main(int argc, char **argv){
    if(argc < 2){
        printf("请至少输入一个链表元素。\n");
        return 1;
    }
    linklist list = createlist();
    int i;
    for(i=1;i<argc;i++){
        int num = atoi(argv[i]);
        inserttail(list,num);
    }
    printf("原链表：");
    printlist(list);

    reverse(list);

    printf("逆序后");
    printlist(list);

    return 0;
}
