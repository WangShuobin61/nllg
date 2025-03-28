/*************************************************************************
        > File Name: list_0.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 09时00分20秒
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
    head->next = NULL;
    return head;
}

// 向链表尾部插入元素
void insertTail(LinkList head, DataType data) {
    LinkList newNode = (LinkList)malloc(sizeof(LinkNode));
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

    // 先把头结点的 next 置为 NULL
    head->next = NULL;

    while (curr != NULL) {
        next = curr->next;  // 保存当前节点的下一个节点
        curr->next = prev;  // 当前节点指向前一个节点
        prev = curr;        // 前一个节点后移
        curr = next;        // 当前节点后移
    }

    // 最后把头结点指向逆序后的第一个节点
    head->next = prev;
}

int main() {
    LinkList list = createList();
    // 插入元素 3, 6, 2, 5, 7, 8
    insertTail(list, 3);
    insertTail(list, 6);
    insertTail(list, 2);
    insertTail(list, 5);
    insertTail(list, 7);
    insertTail(list, 8);

    printf("原链表顺序: ");
    printList(list);

    reverse(list);

    printf("逆序后链表顺序: ");
    printList(list);

    return 0;
}
