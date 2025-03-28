/*************************************************************************
        > File Name: mystrstr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 18时38分03秒
 ************************************************************************/

#include <stdio.h>
//查找字符子串在字符串中第一次出现的位置
char *mystrstr(const char *a,const char *b)
{
    while(*a != '\0'){
        const char *h = a;
        const char *n = b;
        while (*h == *n && *n!='\0'){
            h++;
            n++;
        }
        if(*n == '\0'){
            return (char *)a;
        }
        a++;
    }
    return NULL;
}










