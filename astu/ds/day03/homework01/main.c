/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月09日 星期日 17时22分16秒
 ************************************************************************/

#include <stdio.h>
#include "work.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <infix_expression>\n", argv[0]);
        return 1;
    }

    char *infix = argv[1];
    char prefix[MAX_SIZE];

    infixToPrefix(infix, prefix);
    printf("转换后: %s\n", prefix);

    return 0;
}
