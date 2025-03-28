/*************************************************************************
        > File Name: add.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 19时41分42秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
int add_elm(int **p, int *n, int val)
{
    int *new_p;
    if(*p == NULL){
        *n = 1;
        *p = (int*)malloc(sizeof(int));
        if (*p == NULL){
            return -1;
        }
        (*p)[0] = val;
        return 0;
    }
    *n = *n + 1;
    new_p = (int *)realloc(*p,(*n)*sizeof(int));
    if (new_p == NULL){
        return -1;
    }
    *p = new_p;
    (*p)[(*n) - 1] = val;
    return 0 ;
}
