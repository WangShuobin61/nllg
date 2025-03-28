/*************************************************************************
  > File Name: test03.c
  > Author: 逆旅流光
  > Mail: wang2206419334@foxmail.com
  > Created Time: 2025年01月11日 星期六 14时55分08秒
 ************************************************************************/
#include<stdio.h>
int func(int a, int b)
{	
    int c;
    printf("a:%d,b:%d",a,b);
    c=a+b;
    return c;
}
int main(void)
{	
    int x=6,y=7,z=8,r;	
    r=func((x--, y++, x+y), z--);
        printf("%d\n", r);
    return 0;
}
