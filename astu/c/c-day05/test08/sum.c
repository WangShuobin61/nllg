/*************************************************************************
        > File Name: sum.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 19时46分02秒
 ************************************************************************/

#include <stdio.h>

int fun01(int m, int n)
{
    int i;
    int sum = 0;
    for(i=m;i<=n;i++){
        sum += i;
    }
    return sum;
}
