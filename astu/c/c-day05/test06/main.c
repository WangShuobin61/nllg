/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 19时02分52秒
 ************************************************************************/

#include <stdio.h>
#include "min.h"
int main(void)
{
    int a,b;
    do{printf("请输入两个不相等的数：");
        
    scanf("%d %d",&a,&b);
    } while(a==b); 
    printf("较小的数是：%d\n",fun(a,b));
    return 0;
}
