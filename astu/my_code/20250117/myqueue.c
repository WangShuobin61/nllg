/*************************************************************************
        > File Name: myqueue.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月17日 星期一 20时48分33秒
 ************************************************************************/

#include "myqueue.h"
int main() {
    MyQueue* queue = myQueueCreate();
    myQueuePush(queue, 1);
    myQueuePush(queue, 2);
    myQueuePush(queue, 3);

    printf("队首元素: %d\n", myQueuePeek(queue));
    printf("出队元素: %d\n", myQueuePop(queue));
    printf("队首元素: %d\n", myQueuePeek(queue));

    myQueueFree(queue);
    return 0;
}
// 初始化栈
void initStack(Stack* s) {
    s->top = NULL;
}

// 判断栈是否为空
int isEmpty(Stack* s) {
    return s->top == NULL;
}

// 入栈操作
void push(Stack* s, int data) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

// 出栈操作
int pop(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    StackNode* temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    return data;
}

// 查看栈顶元素
int peek(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->top->data;
}

// 初始化队列
MyQueue* myQueueCreate() {
    MyQueue* queue = (MyQueue*)malloc(sizeof(MyQueue));
    initStack(&queue->stack_in);
    initStack(&queue->stack_out);
    return queue;
}

// 入队操作
void myQueuePush(MyQueue* obj, int x) {
    push(&obj->stack_in, x);
}

// 将输入栈元素转移到输出栈
void transfer(MyQueue* obj) {
    if (isEmpty(&obj->stack_out)) {
        while (!isEmpty(&obj->stack_in)) {
            push(&obj->stack_out, pop(&obj->stack_in));
        }
    }
}

// 出队操作
int myQueuePop(MyQueue* obj) {
    transfer(obj);
    return pop(&obj->stack_out);
}

// 查看队首元素
int myQueuePeek(MyQueue* obj) {
    transfer(obj);
    return peek(&obj->stack_out);
}

// 判断队列是否为空
int myQueueEmpty(MyQueue* obj) {
    return isEmpty(&obj->stack_in) && isEmpty(&obj->stack_out);
}

// 释放队列内存
void myQueueFree(MyQueue* obj) {
    while (!isEmpty(&obj->stack_in)) {
        pop(&obj->stack_in);
    }
    while (!isEmpty(&obj->stack_out)) {
        pop(&obj->stack_out);
    }
    free(obj);
}

