/*************************************************************************
        > File Name: main01.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月07日 星期五 20时32分22秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "test01.h"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("请至少提供一个节点值。\n");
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

    ListNode* middle = findMiddleNode(head);
    if (middle != NULL) {
        printf("中间节点的值: %d\n", middle->val);
    } else {
        printf("链表为空。\n");
    }
        // 转置链表
    head = reverseList(head);
    printf("转置后的链表: ");
    printList(head);
    // 释放链表内存
    while (head != NULL) {
        ListNode* temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
