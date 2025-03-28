/*******************************************************************
        > File Name: student_score.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月16日 星期四 19时22分14秒
 ************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#define NAMESIZE    30
#define N   20
#define SWAP(a, b) do { int temp = (a); (a) = (b); (b)\
    = temp; } while (0)

// 排序函数
int sort(int arr[], size_t n);

// 学生结构体
struct Student {
    int id;
    char name[NAMESIZE];
    float score;
};

int main(void)
{
    int i, j;
    struct Student students[N];
    // 标记数组，用于标记已经输出的学生
    int printed[N] = {0};
    for (i = 0; i < N; i++) {
        printf("请输入第%d个学生的ID 姓名 分数：", i + 1);
        if (scanf("%d %s %f", &students[i].id, students[i].\
                    name, &students[i].score)!= 3) {
            printf("输入不合法请重新输入：\n");
            i--;
            continue;
        }
    }
    int scores[N];
    for (i = 0; i < N; i++) {
        scores[i] = students[i].score;
    }
    // 对成绩数组进行排序
    sort(scores, N);
    printf("成绩排序如下：\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (students[j].score == scores[i] && printed[j] == 0) {
                // 输出学生信息
                printf("ID:%d,Name:%s,Score:%.2f\n", students[j].id, students[j].name, students[j].score);
                printed[j] = 1;
                break;
            }
        }
    }
    return 0;
}
int sort(int arr[], size_t n)
{
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                SWAP(arr[j], arr[j + 1]);
            }
        }
    }
    return 0;
}
