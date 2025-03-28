/*************************************************************************
        > File Name: calloc.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 14时52分13秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
int main(void)
{
    int *p = NULL;
    int n = 0;
    int i;
    
    n = 10;
    p = calloc(n,sizeof(int));
    for(i=0;i<n;i++){
        p[i] = i+1;
    }

    n=100;
    p = (int *)realloc(p,n * sizeof(int));
    for(i= 0;i<30;i++){
        printf("%d ",p[i]);
    }
    printf("\n");

    free(p);
    p = NULL;

    return 0;
}
