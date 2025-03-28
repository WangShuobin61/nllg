/*************************************************************************
        > File Name: stack.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月17日 星期一 20时18分41秒
 ************************************************************************/

#ifndef _STACK_H
#define _STACK_H

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;


extern ListNode* createNode(int val);

extern ListNode* reverseListRecursive(ListNode* head);

extern void printList(ListNode* head);

#endif
