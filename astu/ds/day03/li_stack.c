/*************************************************************************
        > File Name: li_stack.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月08日 星期六 14时10分40秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// 定义栈结构
typedef struct {
    int data[MAX_SIZE];
    int top;  // 栈顶指针
} Stack;

// 初始化栈
void initStack(Stack *s) {
    s->top = -1;
}

// 判断栈是否为空
int isEmpty(Stack *s) {
    return s->top == -1;
}

// 判断栈是否已满
int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

// 入栈操作
int push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack is full, cannot push %d.\n", value);
        return 0;
    }
    s->data[++(s->top)] = value;
    return 1;
}

// 出栈操作
int pop(Stack *s, int *value) {
    if (isEmpty(s)) {
        printf("Stack is empty, cannot pop.\n");
        return 0;
    }
    *value = s->data[(s->top)--];
    return 1;
}

// 获取栈顶元素
int peek(Stack *s, int *value) {
    if (isEmpty(s)) {
        printf("Stack is empty, cannot peek.\n");
        return 0;
    }
    *value = s->data[s->top];
    return 1;
}

// 打印栈中的元素
void printStack(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i <= s->top; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    Stack s;
    initStack(&s);

    // 入栈操作
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);

    // 打印栈
    printStack(&s);

    // 获取栈顶元素
    int topValue;
    if (peek(&s, &topValue)) {
        printf("Top element: %d\n", topValue);
    }
    // 出栈操作
    int poppedValue;
    if (pop(&s, &poppedValue)) {
        printf("Popped element: %d\n", poppedValue);
    }
    // 再次打印栈
    printStack(&s);

    return 0;
}

