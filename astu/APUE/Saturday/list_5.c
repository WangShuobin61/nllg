/*************************************************************************
        > File Name: list_5.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 11时23分33秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
typedef int datatype;
typedef struct node{
    datatype data;
    struct node* next;
}linknode,*linklist;

linklist listhead(){
    linklist head = malloc(sizeof(*head));
    if(!head){
        perror("内存分配失败！");
        exit(EXIT_FAILURE);
    }
    head -> next = NULL;
    return head;
}
void listnode(linklist head,datatype data){
    linklist newnode = malloc(sizeof(*newnode));
    if(!newnode){
        perror("内存分配失败!");
        exit(1);
    }
    newnode->data = data;
    newnode->next = NULL;

    linklist p = head;
    while(p->next) 
        p = p -> next;
    p->next = newnode;
}
void printlist(linklist head){
    linklist p = head->next;
    while(p){
        printf("%d",p->data);
        if(p->next)
            printf("->");
        p = p->next;
    }
    printf("\n");
}
void prev(linklist head){
    linklist prev = NULL,curr = head -> next;
    while(curr){
        linklist next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head->next=prev;
}
int main(int argc,char **argv){
    if(argc < 2){
        printf("请输入只有一个元素");
        return 1;
    }
    linklist list = listhead();
    int i;
    for(i = 1;i<argc;i++)
        listnode(list,atoi(argv[i]));
    printf("原链表顺序为：");
    printlist(list);
    printf("逆序后顺序为：");
    prev(list);
    printlist(list);
    return 0;
}
