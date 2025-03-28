/*************************************************************************
        > File Name: mystrlen.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月13日 星期一 18时32分43秒
 ************************************************************************/

#include <stdio.h>
int mystrlen(char *p)
{
    return sizeof(p)/sizeof(p[0]);
}
