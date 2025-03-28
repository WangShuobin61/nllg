/*************************************************************************
        > File Name: myqueue.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月17日 星期一 20时48分33秒
 ************************************************************************/

#ifndef _MYQUEUE_H
#define _MYQUEUE_H

#ifndef MYQUEUE_H
#define MYQUEUE_H

#include <stdio.h>
#include <stdlib.h>

// 定义栈的节点结构
typedef struct StackNode {
    int data;
    struct StackNode* next;
} StackNode;

// 定义栈结构
typedef struct Stack {
    StackNode* top;
} Stack;

// 初始化栈
void initStack(Stack* s);

// 判断栈是否为空
int isEmpty(Stack* s);

// 入栈操作
void push(Stack* s, int data);

// 出栈操作
int pop(Stack* s);

// 查看栈顶元素
int peek(Stack* s);

// 定义队列结构
typedef struct {
    Stack stack_in;
    Stack stack_out;
} MyQueue;

// 初始化队列
MyQueue* myQueueCreate();

// 入队操作
void myQueuePush(MyQueue* obj, int x);

// 将输入栈元素转移到输出栈
void transfer(MyQueue* obj);

// 出队操作
int myQueuePop(MyQueue* obj);

// 查看队首元素
int myQueuePeek(MyQueue* obj);

// 判断队列是否为空
int myQueueEmpty(MyQueue* obj);

// 释放队列内存
void myQueueFree(MyQueue* obj);

#endif // MYQUEUE_H

#endif
