/*************************************************************************
        > File Name: mystrchr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 18时38分03秒
 ************************************************************************/

#include <stdio.h>
//查找字符在字符串中第一次出现的位置
char *mystrchr(const char *s,int c)
{
    while (*s != '\0'){
        if(*s == c){
            return (char *)s;
        }
        s++;
    }
    if(c=='\0'){
        return (char *)s;
    }
    return NULL;
}













