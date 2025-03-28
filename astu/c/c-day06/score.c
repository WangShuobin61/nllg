/*************************************************************************
        > File Name: score.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 10时50分12秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>  // 引入 stdlib.h 用于处理异常输入

int main() {
    int n;
    printf("请输入成绩的数量: ");
    if (scanf("%d", &n)!= 1 || n <= 0) {  // 检查输入是否合法
        printf("输入不合法，请输入一个正整数。\n");
        return 1;
    }
    float score, max_score, min_score;
    // 先读取第一个成绩
    if (scanf("%f", &score)!= 1) {  // 检查输入是否合法
        printf("输入不合法，请输入一个有效的分数。\n");
        return 1;
    }
    max_score = min_score = score;  // 初始化最大值和最小值
    for (int i = 1; i < n; i++) {  // 从第二个成绩开始读取
        if (scanf("%f", &score)!= 1) {  // 检查输入是否合法
            printf("输入不合法，请输入一个有效的分数。\n");
            return 1;
        }
        if (score > max_score) {  // 更新最大值
            max_score = score;
        }
        if (score < min_score) {  // 更新最小值
            min_score = score;
        }
    }
    float diff = max_score - min_score;  // 计算差值
    printf("最高分和最低分的差为: %.2f\n", diff);  // 输出差值，保留两位小数
    return 0;
}

