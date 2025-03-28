/*************************************************************************
        > File Name: mymath.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 15时14分09秒
 ************************************************************************/

#include <stdio.h>
#include "01math.h"

int main()
{
    int a;
    do {
        printf("请输入一个1~5位的整数:\n");
        scanf("%d",&a);
    } while (a < 1 || a > 99999);

    fun01(a);
    do {
        printf("请输入一个数:\n");
        scanf("%d",&a);
    } while (a < 1 || a > 99);

    printf("非伯纳骑术类：%d\n",fun02(a));
    
    return 0;
}
