/*************************************************************************
        > File Name: rabbit02.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 10时26分24秒
 ************************************************************************/

#include <stdio.h>

// 计算第 n 年拥有的兔子数量
int countRabbits(int n) {
    if (n <= 3) {  // 前 3 年兔子数量不变
        return 1;
    }
    int prev1 = 1, prev2 = 1, prev3 = 1, prev4 = 1;  // 分别存储前 4 年的兔子数量
    int current;  // 当前年的兔子数量
    for (int i = 4; i <= n; i++) {
        current = prev1 + prev4;  // 第 i 年的兔子数量等于前一年的数量加上 i-4 年的兔子数量
        prev4 = prev3;
        prev3 = prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return prev1;
}

int main() {
    int year;
    printf("请输入拥有母兔后的第几年: ");
    scanf("%d", &year);
    int numRabbits = countRabbits(year);
    printf("第 %d 年拥有的兔子数量为: %d\n", year, numRabbits);
    return 0;
}

