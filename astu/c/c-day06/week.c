/*************************************************************************
        > File Name: week.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 14时07分49秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>  // 用于 exit 函数

int main() {
    char firstLetter;
    char secondLetter;

    printf("请输入星期几的第一个字母：");
    if (scanf(" %c", &firstLetter)!= 1) {  // 注意在 %c 前添加空格，用于跳过空白字符
        printf("输入错误，请输入一个字母。\n");
        exit(1);
    }

    switch (firstLetter) {
        case 'M':
            printf("Monday\n");
            break;
        case 'T':
            printf("请输入第二个字母：");
            if (scanf(" %c", &secondLetter)!= 1) {  // 注意在 %c 前添加空格，用于跳过空白字符
                printf("输入错误，请输入一个字母。\n");
                exit(1);
            }
            if (secondLetter == 'u') {
                printf("Tuesday\n");
            } else if (secondLetter == 'h') {
                printf("Thursday\n");
            } else {
                printf("输入错误，无法确定星期几。\n");
            }
            break;
        case 'W':
            printf("Wednesday\n");
            break;
        case 'F':
            printf("Friday\n");
            break;
        case 'S':
            printf("请输入第二个字母：");
            if (scanf(" %c", &secondLetter)!= 1) {  // 注意在 %c 前添加空格，用于跳过空白字符
                printf("输入错误，请输入一个字母。\n");
                exit(1);
            }
            if (secondLetter == 'a') {
                printf("Saturday\n");
            } else if (secondLetter == 'u') {
                printf("Sunday\n");
            } else {
                printf("输入错误，无法确定星期几。\n");
            }
            break;
        default:
            printf("输入错误，无法确定星期几。\n");
    }

    return 0;
}
