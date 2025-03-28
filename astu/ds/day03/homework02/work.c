/*************************************************************************
        > File Name: work.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月09日 星期日 17时45分10秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "work.h"

// 初始化队列
void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

// 判断队列是否为空
int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

// 入队操作
void enqueue(Queue* q, int value) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->data = value;
    newNode->next = NULL;

    if (isQueueEmpty(q)) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

// 出队操作
int dequeue(Queue* q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty\n");
        exit(1);
    }

    QueueNode* temp = q->front;
    int value = temp->data;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return value;
}

// 获取队列的第一个元素
int front(Queue* q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty\n");
        exit(1);
    }
    return q->front->data;
}

// 初始化栈
void initStack(Stack* s) {
    initQueue(&s->q1);
    initQueue(&s->q2);
}

// 判断栈是否为空
int isStackEmpty(Stack* s) {
    return isQueueEmpty(&s->q1) && isQueueEmpty(&s->q2);
}

// 入栈操作
void push(Stack* s, int value) {
    if (isQueueEmpty(&s->q1)) {
        enqueue(&s->q2, value);
    } else {
        enqueue(&s->q1, value);
    }
}

// 出栈操作
int pop(Stack* s) {
    if (isStackEmpty(s)) {
        printf("Stack is empty\n");
        exit(1);
    }

    Queue* nonEmptyQueue;
    Queue* emptyQueue;

    if (isQueueEmpty(&s->q1)) {
        nonEmptyQueue = &s->q2;
        emptyQueue = &s->q1;
    } else {
        nonEmptyQueue = &s->q1;
        emptyQueue = &s->q2;
    }

    while (nonEmptyQueue->front != nonEmptyQueue->rear) {
        enqueue(emptyQueue, dequeue(nonEmptyQueue));
    }

    int topValue = dequeue(nonEmptyQueue);
    return topValue;
}

// 获取栈顶元素
int top(Stack* s) {
    if (isStackEmpty(s)) {
        printf("Stack is empty\n");
        exit(1);
    }

    Queue* nonEmptyQueue;
    Queue* emptyQueue;

    if (isQueueEmpty(&s->q1)) {
        nonEmptyQueue = &s->q2;
        emptyQueue = &s->q1;
    } else {
        nonEmptyQueue = &s->q1;
        emptyQueue = &s->q2;
    }

    while (nonEmptyQueue->front != nonEmptyQueue->rear) {
        enqueue(emptyQueue, dequeue(nonEmptyQueue));
    }

    int topValue = front(nonEmptyQueue);
    enqueue(emptyQueue, dequeue(nonEmptyQueue));
    return topValue;
}
