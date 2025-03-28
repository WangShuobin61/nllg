/*************************************************************************
        > File Name: mian.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 19时25分57秒
 ************************************************************************/

#include <stdio.h>
#include "sign.h"
int main(void)
{
    int num;
    
    printf("请输入一个整形数：");
    scanf("%d",&num);
    
    printf("返回结果为：%d\n",sign(num));
    return 0;
}
