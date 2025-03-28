/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月09日 星期日 17时45分10秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "work.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("用法: %s <数字1> <数字2> ...\n", argv[0]);
        return 1;
    }

    Stack s;
    initStack(&s);

    // 将命令行参数中的整数依次入栈
    for (int i = 1; i < argc; i++) {
        int num = atoi(argv[i]);
        push(&s, num);
    }

    printf("栈顶元素: %d\n", top(&s));
    printf("弹出的元素: %d\n", pop(&s));
    printf("弹出元素后栈顶元素: %d\n", top(&s));

    return 0;
}

