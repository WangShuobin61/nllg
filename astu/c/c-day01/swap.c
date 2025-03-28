/*************************************************************************
        > File Name: swap.c
        > Author: username
        > Mail: 111111111@qq.com
        > Created Time: 2025年01月02日 星期四 15时35分50秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
int a,b;
a = 50;
b =  33;
printf("a=%d,b=%d",a,b);
a = a ^ b;
b = a ^ b;
a = a ^ b;
printf("a=%d,b=%d",a,b);
return 0;
}
