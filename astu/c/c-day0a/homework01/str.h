/*************************************************************************
        > File Name: str.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 18时38分03秒
 ************************************************************************/

#ifndef _STR_H
#define _STR_H
#include <stdlib.h>
//查找字符在字符串中第一次出现的位置
char *mystrchr(const char *s,int c);
//查找字符子串在字符串中第一次出现的位置
char *mystrstr(const char *a,const char *b);
//从标准输入中读取一行
ssize_t mygetline(char **linptr, size_t *n, FILE *stream);


#endif




















