/*************************************************************************
        > File Name: 02hello.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 14时09分05秒
 ************************************************************************/

#include <stdio.h>
#include "02fun.h"
int main()
{
    int ret;
    printf("hello world\n");
    ret = add(5,10);
    printf("%d\n",ret);
    return 0;
}
