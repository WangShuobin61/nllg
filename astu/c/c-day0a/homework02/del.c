/*************************************************************************
        > File Name: del.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 19时41分42秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
int del_eml(int **p, int *n, int key)
{
    int i,j,found = 0;
    for (i = 0;i < *n; i++){
        if((*p)[i] == key){
            found = 1;
            break;
        }
    }
    if(!found){
        return -1;
    }
    for(j = i ; j< (*n) -1 ; j++){
        (*p)[j] = (*p)[j+1];
    }
    *n = *n - 1;
    int *new_p = (int *)realloc(*p,(*n) * sizeof(int));
    if(new_p == NULL && *n > 0){
        return -1;
    }
    *p = new_p;
    return 0;
}
