/*************************************************************************
        > File Name: test01.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月07日 星期五 20时32分22秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "test01.h"
// 创建新节点
ListNode* createNode(int val) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}
// 找到链表的中间节点
ListNode* findMiddleNode(ListNode* head) {
    if (head == NULL) return NULL;
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
// 打印链表
void printList(ListNode* head) {
    ListNode* current = head;
    while (current != NULL) {
        printf("%d ", current->val);
        current = current->next;
    }
    printf("\n");
}
//转置
ListNode* reverseList(ListNode* head) {
    ListNode *prev = NULL;
    ListNode *current = head;
    ListNode *nextNode;
    while (current != NULL) {
        nextNode = current->next; // 保存下一个节点
        current->next = prev;     // 当前节点指向前一个节点
        prev = current;           // 前一个节点移动到当前节点
        current = nextNode;       // 当前节点移动到下一个节点
    }
    return prev; // 返回新的头节点
}
