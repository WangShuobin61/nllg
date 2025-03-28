/*************************************************************************
        > File Name: height.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 14时02分32秒
 ************************************************************************/

#include <stdio.h>

int main() {
    double height = 100.0;  // 初始高度为 100 米
    double totalDistance = 100.0;  // 初始总路程为 100 米（第一次下落）
    int n;  // 落地次数

    // 输入检查
    do {
        printf("请输入落地次数：");
        if (scanf("%d", &n)!= 1 || n <= 0) {
            printf("输入不合法，请输入一个正整数。\n");
            while (getchar()!= '\n');  // 清除输入缓冲区
        }
    } while (scanf("%d", &n)!= 1 || n <= 0);

    // 从第 2 次落地开始计算
    for (int i = 2; i <= n; i++) {
        height /= 2.0;  // 反弹高度为上一次高度的一半
        totalDistance += 2 * height;  // 每次落地经过的路程为反弹高度的 2 倍（上去和下来）
    }

    printf("第 %d 次落地时，共经过 %.2f 米。\n", n, totalDistance);
    printf("第 %d 次反弹 %.2f 米。\n", n, height / 2.0);
    return 0;
}

