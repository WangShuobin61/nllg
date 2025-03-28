/*************************************************************************
        > File Name: recursion.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 14时47分31秒
 ************************************************************************/

#include <stdio.h>
int s_num(int n);
int main(void)
{
    int i;
    for(i=0;i<=30;i++){
    printf("%d的前n项和为%d\n",i,s_num(i));
    }

    return 0;
}

int s_num(int n)
{
    if(n == 0)
        return 0;
    return n + s_num(n-1);
}
