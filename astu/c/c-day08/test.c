/*************************************************************************
        > File Name: test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月10日 星期五 20时47分52秒
 ************************************************************************/

#include <stdio.h>

int main() {
    char str[] = "Hello0world";
    int i;

    // 错误示例，使用 str[i] 作为循环条件
    for (i = 0; str[i]; i++) {
        putchar(str[i]);
    }
    printf("\n");

    // 正确示例，使用 str[i]!= '\0' 作为循环条件
    for (i = 0; str[i]!= '\0'; i++) {
        putchar(str[i]);
    }
    printf("\n");

    return 0;
}

