/*************************************************************************
        > File Name: 2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月15日 星期六 17时24分37秒
 ************************************************************************/
#include <stdio.h>

// 递归计算兔子数量的函数
int rabbit(int year) {
    if (year < 4) {
        return 1;
    }
    return rabbit(year - 1) + rabbit(year - 3); // 第四年开始生兔子
}

int main() {
    int year;
    printf("请输入年份:");
    scanf("%d", &year);
    printf("第%d年后,拥有的兔子数:%d\n", year, rabbit(year));
    return 0;
}

