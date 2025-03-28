/*************************************************************************
        > File Name: goto.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 09时28分44秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int num ;
    printf("请输入一个0-100之间的数字：");
LOOP:
    scanf("%d",&num);
    if (num < 0 || num >100){
    printf("请重新输入：\n");
    goto LOOP;
    } else {
    printf("你输入的num:%d\n",num);}
    return 0;
}
