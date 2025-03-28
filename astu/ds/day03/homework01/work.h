/*************************************************************************
        > File Name: work.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月09日 星期日 17时22分16秒
 ************************************************************************/

#ifndef _WORK_H
#define _WORK_H

#define MAX_SIZE 100

// 栈的定义
typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

// 初始化栈
void initStack(Stack *s);

// 判断栈是否为空
int isEmpty(Stack *s);

// 判断栈是否已满
int isFull(Stack *s);

// 入栈操作
void push(Stack *s, char c);

// 出栈操作
char pop(Stack *s);

// 获取栈顶元素
char peek(Stack *s);

// 获取运算符的优先级
int precedence(char c);

// 反转字符串
void reverse(char *str);

// 中缀表达式转前缀表达式
void infixToPrefix(char *infix, char *prefix);



#endif
