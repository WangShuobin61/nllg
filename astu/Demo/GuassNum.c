/*************************************************************************
        > File Name: GuassNum.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 19时56分03秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int secretNumber;  // 存储要猜的秘密数字
    int guess;  // 存储用户的猜测
    int attempts = 0;  // 存储用户猜测的次数

    srand(time(NULL));  // 使用当前时间作为随机数种子
    secretNumber = rand() % 100 + 1;  // 生成 1 到 100 之间的随机数

    printf("欢迎来到猜数字游戏！\n");
    printf("我已经选好了一个 1 到 100 之间的数字。\n");
    printf("你需要尽可能少的次数猜出这个数字。\n");

    // 游戏循环，直到猜对为止
    do {
        printf("请输入你的猜测: ");
        if (scanf("%d", &guess)!= 1) {  // 检查输入是否合法
            printf("输入不合法，请输入一个整数。\n");
            while (getchar()!= '\n');  // 清除输入缓冲区
            continue;
        }
        attempts++;  // 猜测次数加 1

        if (guess < secretNumber) {
            printf("太小了，再试一次！\n");
        } else if (guess > secretNumber) {
            printf("太大了，再试一次！\n");
        } else {
            printf("恭喜你，猜对了！你用了 %d 次猜出了正确数字。\n", attempts);
        }
    } while (guess!= secretNumber);

    return 0;
}
