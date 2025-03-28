/*************************************************************************
        > File Name: fibonacci_Sequence.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 14时56分04秒
 ************************************************************************/

#include <stdio.h>
int fib(int n);

int main(void)
{
    int tag,n;
    do {
        tag = 1;
        printf("请输入一个正整数 n：");
        if (scanf("%d", &n)!= 1) {  // 检查是否成功读取一个整数
                                    // 清除输入缓冲区
            while (getchar()!= '\n');
            tag = 0;
            printf("您输入的不是一个数字，请重新输入：");
        } else {
            if (n <= 0) {  // 检查输入是否为负数或零
                tag = 0;
                printf("您输入的是一个负数或零，请输入一个正整数：");
            } else {
                char nextChar = getchar();
                if (nextChar!= '\n' && nextChar!= EOF) {  // 检查输入是否完整，避免浮点数输入
                                                          // 清除输入缓冲区
                    while (getchar()!= '\n');
                    tag = 0;
                    printf("输入不能包含小数，请输入一个正整数：");
                }
            }
        }
    } while (!tag);
    printf("第%d项的斐波那契数列为%d\n",n,fib(n));

    return 0;
}


int fib(int n)
{
    if (n < 1)
        return -1;
    if (n == 1 || n == 2)
        return 1;
    return fib(n-1) +fib(n-2);
}
