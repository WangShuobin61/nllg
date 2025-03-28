/*************************************************************************
        > File Name: sum.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 10时57分42秒
 ************************************************************************/
#include <stdio.h>

// 计算两个整数的和并输出结果的函数
void sumOfTwoIntegers() {
    int num1, num2;
    int validInput;  // 用于标记输入是否合法

    // 输入第一个整数
    do {
        validInput = 1;  // 假设输入合法
        printf("请输入第一个整数：");
        if (scanf("%d", &num1)!= 1) {  // 检查输入是否合法
            // 清除输入缓冲区
            while (getchar()!= '\n');
            validInput = 0;  // 标记输入不合法
            printf("输入不合法，请输入一个整数。\n");
        } else {
            char nextChar = getchar();
            if (nextChar!= '\n' && nextChar!= EOF) {  // 检查输入是否完整，避免浮点数输入
                // 清除输入缓冲区
                while (getchar()!= '\n');
                validInput = 0;
                printf("输入不合法，请输入一个整数。\n");
            }
        }
    } while (!validInput);

    // 输入第二个整数
    do {
        validInput = 1;  // 假设输入合法
        printf("请输入第二个整数：");
        if (scanf("%d", &num2)!= 1) {  // 检查输入是否合法
            // 清除输入缓冲区
            while (getchar()!= '\n');
            validInput = 0;  // 标记输入不合法
            printf("输入不合法，请输入一个整数。\n");
        } else {
            char nextChar = getchar();
            if (nextChar!= '\n' && nextChar!= EOF) {  // 检查输入是否完整，避免浮点数输入
                // 清除输入缓冲区
                while (getchar()!= '\n');
                validInput = 0;
                printf("输入不合法，请输入一个整数。\n");
            }
        }
    } while (!validInput);

    int sum = num1 + num2;  // 计算两数之和
    // 输出结果
    printf("两数之和为：%d\n", sum);
}

int main() {
    sumOfTwoIntegers();  // 调用计算和的函数
    return 0;
}
