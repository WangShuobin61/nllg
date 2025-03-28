/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月10日 星期一 09时46分28秒
 ************************************************************************/

#include <stdio.h>
#include <add.h>
int main(void)
{
    int a,b;
    printf("请输入两个数：");
    scanf("%d %d",&a,&b);
    printf("两数只和为%d\n",add(a,b));

    return 0;
}
