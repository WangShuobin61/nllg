/*************************************************************************
        > File Name: mian01.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 18时47分43秒
 ************************************************************************/

#include <stdio.h>
#include "math01.h"
int main(void) 
{
    int a, b;
    printf("请输入两个数：");
    scanf("%d %d",&a, &b);
    printf("两数拼凑结果为：%d\n",fun01(a,b));
    return 0;
}
