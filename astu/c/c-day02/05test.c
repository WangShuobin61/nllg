/*************************************************************************
        > File Name: 05test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 14时08分14秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int num,a,b,c;
    printf("请输入一个三位整数：\n");
    scanf("%d",&num);
    a = num / 100;
    printf("百位：%d\n",a);
    c = num % 10;
    printf("个位：%d\n",c);
    if(a == c)
        printf("这是一个对称数\n");
    else {
        printf("这不是一个对称数\n");
    }
    return 0;
}
