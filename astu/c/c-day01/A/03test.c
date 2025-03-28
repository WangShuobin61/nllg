/*************************************************************************
        > File Name: 03test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月02日 星期四 18时50分00秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    int num, a, b, c;
    num = 789;
    c = num/100;
    b = num/10%10;
    a = num%10;
    printf("%d的逆序数是%d\n",num, a*100+b*10+c);

    return 0;
}
