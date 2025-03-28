/*************************************************************************
        > File Name: work.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月09日 星期日 17时45分10秒
 ************************************************************************/

#ifndef _WORK_H
#define _WORK_H

// 定义队列节点结构体
typedef struct QueueNode {
    int data;
    struct QueueNode* next;
} QueueNode;

// 定义队列结构体
typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

// 初始化队列
void initQueue(Queue* q);

// 判断队列是否为空
int isQueueEmpty(Queue* q);

// 入队操作
void enqueue(Queue* q, int value);

// 出队操作
int dequeue(Queue* q);

// 获取队列的第一个元素
int front(Queue* q);

// 定义栈结构体，包含两个队列
typedef struct {
    Queue q1;
    Queue q2;
} Stack;

// 初始化栈
void initStack(Stack* s);

// 判断栈是否为空
int isStackEmpty(Stack* s);

// 入栈操作
void push(Stack* s, int value);

// 出栈操作
int pop(Stack* s);

// 获取栈顶元素
int top(Stack* s);

#endif
