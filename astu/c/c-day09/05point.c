/*************************************************************************
        > File Name: 05point.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月13日 星期一 16时32分37秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    char str[] = "abcde";
    
    //常亮指针
    const char *p;
    char const *q;//通常不这样定义

    //指针常量 必须赋初始值
    char *const r = str;

    p = str;
    str[0] = 'm';
    q =str;
    putchar(*q);

    q = str + 2;
    putchar(*q);

    *r = 'z';
    putchar(*r);
//    r++;
    printf("\n");
    puts(str);
    return 0;
}
