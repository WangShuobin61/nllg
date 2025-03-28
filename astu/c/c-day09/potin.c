/*************************************************************************
        > File Name: potin.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月13日 星期一 14时40分56秒
 ************************************************************************/

#include <stdio.h>
int test(int *a,int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
int main(void)
{
    int n,m;
    n = 10;
    m = 20;
    printf("%d, %d\n",n,m);
    test(&n, &m);
    printf("%d, %d\n",n,m);
    return 0;
}
