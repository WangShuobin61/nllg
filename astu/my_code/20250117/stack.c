/*************************************************************************
        > File Name: stack.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月17日 星期一 20时18分41秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("请在命令行输入至少一个整数作为链表节点的值。\n");
        return 1;
    }

    // 创建链表
    ListNode* head = createNode(atoi(argv[1]));
    ListNode* current = head;
    for (int i = 2; i < argc; i++) {
        current->next = createNode(atoi(argv[i]));
        current = current->next;
    }
    printf("原始链表: ");
    printList(head);

    head = reverseListRecursive(head);

    printf("反转后的链表: ");
    printList(head);

    return 0;
}
ListNode* createNode(int val) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

ListNode* reverseListRecursive(ListNode* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    ListNode* newHead = reverseListRecursive(head->next);
    head->next->next = head;
    head->next = NULL;

    return newHead;
}
void printList(ListNode* head) {
    ListNode* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->val);
        temp = temp->next;
    }
    printf("\n");
}

