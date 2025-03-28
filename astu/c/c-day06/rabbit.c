/*************************************************************************
        > File Name: rabbit.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 09时57分53秒
 ************************************************************************/

#include <stdio.h>

// 计算第 n 年拥有的兔子数量
int countRabbits(int n) {
    if (n <= 3) {
        return 1;
    }
    int a = 1, b = 1, c = 1, d = 1; // 分别代表第 n-3, n-2, n-1, n 年的兔子数量
    int temp;
    for (int i = 4; i <= n; ++i) {
        temp = d; // 保存当前 d 的值
        d = d + a; // 第 n 年的兔子数量等于前一年的数量加上 n-4 年的数量
        a = b; // 更新 a 的值
        b = c; // 更新 b 的值
        c = temp; // 更新 c 的值
    }
    return d;
}

int main() {
    int year;
    printf("请输入拥有母兔后的第几年: ");
    scanf("%d", &year);
    int numRabbits = countRabbits(year);
    printf("第 %d 年拥有的兔子数量为: %d\n", year, numRabbits);
    return 0;
}
