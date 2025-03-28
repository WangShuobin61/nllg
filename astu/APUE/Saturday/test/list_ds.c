/*************************************************************************
        > File Name: list_ds.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月08日 星期六 10时19分55秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>

typedef int DataType;
typedef struct node {
    DataType data;
    struct node *next;
} LinkNode, *LinkList;

LinkList createList() {
    LinkList head = malloc(sizeof(*head)); // 使用 sizeof(*head) 避免类型重复
    if (!head) {
        perror("内存分配失败！");
        exit(EXIT_FAILURE);
    }
    head->next = NULL;
    return head;
}

void insertTail(LinkList head, DataType data) {
    LinkList newNode = malloc(sizeof(*newNode));
    if (!newNode) {
        perror("内存分配失败！");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;

    LinkList p = head;
    while (p->next) p = p->next; // 简化的循环条件
    p->next = newNode;
}

void printList(LinkList head) {
    LinkList p = head->next;
    while (p) {
        printf("%d", p->data);
        if (p->next) printf("->"); // 直接判断 p->next 是否存在
        p = p->next;
    }
    printf("\n");
}

void reverse(LinkList head) {
    LinkList prev = NULL, curr = head->next;
    while (curr) {
        LinkList next = curr->next; // 将 next 声明在循环内部
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head->next = prev; // 直接更新头结点的 next
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("请至少输入一个链表元素。\n");
        return 1;
    }

    LinkList list = createList();
    for (int i = 1; i < argc; i++) {
        insertTail(list, atoi(argv[i]));
    }

    printf("原链表顺序: ");
    printList(list);

    reverse(list);

    printf("逆序后链表顺序: ");
    printList(list);

    return 0;
}

