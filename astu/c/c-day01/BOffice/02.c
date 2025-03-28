/*************************************************************************
        > File Name: 02.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月02日 星期四 19时39分13秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int a=2, b=3;	
    float x=3.5, y=2.5, sum;
    sum = (float)(a+b)/2+(int)x%(int)y;
    printf("(float)(a+b)/2+(int)x%(int)y运算结果为：%f\n",sum);
    
    return 0;
}
