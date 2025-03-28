/*************************************************************************
        > File Name: sum.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月10日 星期一 11时04分48秒
 ************************************************************************/
#include <stdio.h>

/**
 * 计算整数的幂次方
 * @param base 底数
 * @param exponent 指数
 * @return 计算结果（base^exponent）
 */
int power(int base, int exponent) {
    int result = 1;
    for (int i = 0; i < exponent; i++) {
        result *= base;
    }
    return result;
}

int main() {
    int i, originalNumber, remainder, n, result;

    printf("1000以内的水仙花数有：\n");

    // 遍历1到999的所有数字
    for (i = 1; i < 1000; ++i) {
        originalNumber = i;  // 保存原始值用于比较
        n = 0;               // 记录数字的位数
        result = 0;          // 重置计算结果

        // 计算当前数字的位数（n）
        int temp = originalNumber;
        while (temp != 0) {
            temp /= 10;
            n++;
        }

        // 计算各位数字的n次方之和
        temp = originalNumber;
        while (temp != 0) {
            remainder = temp % 10;          // 获取最后一位数字
            result += power(remainder, n);  // 累加n次方
            temp /= 10;                     // 去掉最后一位
        }

        // 如果计算结果等于原始值，则为水仙花数
        if (result == originalNumber) {
            printf("%d ", originalNumber);
        }
    }

    printf("\n");
    return 0;
}
