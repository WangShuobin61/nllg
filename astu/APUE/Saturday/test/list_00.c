/*************************************************************************
        > File Name: list_00.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 09时48分04秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int DataType;
typedef struct node {
    DataType data;
    struct node *next;
} LinkNode, *LinkList;

// 创建一个带头结点的单链表
LinkList createList() {
    LinkList head = (LinkList)malloc(sizeof(LinkNode));
    if (head == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    head->next = NULL;
    return head;
}

// 向链表尾部插入元素
void insertTail(LinkList head, DataType data) {
    LinkList newNode = (LinkList)malloc(sizeof(LinkNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;

    LinkList p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = newNode;
}

// 打印链表
void printList(LinkList head) {
    LinkList p = head->next;
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}

// 实现带头结点的单链表逆序操作
void reverse(LinkList head) {
    LinkList prev = NULL;
    LinkList curr = head->next;
    LinkList next = NULL;

    head->next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    head->next = prev;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("请至少输入一个链表元素。\n");
        return 1;
    }

    LinkList list = createList();

    // 从命令行参数中读取元素并插入链表
    for (int i = 1; i < argc; i++) {
        int num = atoi(argv[i]);
        insertTail(list, num);
    }

    printf("原链表顺序: ");
    printList(list);

    reverse(list);

    printf("逆序后链表顺序: ");
    printList(list);

    return 0;
}

