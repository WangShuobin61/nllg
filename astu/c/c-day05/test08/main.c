/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 19时45分56秒
 ************************************************************************/

#include <stdio.h>
#include "sum.h"

int main(void)
{
    int m,n;
    do {
        printf("请由小到大输入两个大于0且不相等的数：");
        scanf("%d %d",&m,&n);
    } while (m >= n);
    printf("\n从%d加到%d的和为%d\n",m,n,fun01(m,n));
    return 0;
}
