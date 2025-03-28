/*************************************************************************
        > File Name: test01.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月07日 星期五 20时32分22秒
 ************************************************************************/

#ifndef _TEST01_H
#define _TEST01_H

// 定义链表节点结构
typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

ListNode* createNode(int val);
ListNode* findMiddleNode(ListNode* head);
void printList(ListNode* head);
ListNode* reverseList(ListNode* head);
#endif
