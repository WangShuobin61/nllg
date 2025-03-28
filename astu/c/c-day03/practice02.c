/*************************************************************************
        > File Name: practice02.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 10时03分24秒
 ************************************************************************/

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
int main()
{
    int a,b,i,n=0;
    int num;
    srand(time(NULL));
    for(i=10;i>=1;i--){
        do { num = rand()%1000; } 
        while (num < 100);
        a = num / 100;
        b = num % 10;
        if (a == b ){
            printf("%d是对称数\n",num);
            n = n + 1;
        } else {
            printf("%d不是对称数\n",num);
        }

    }
    printf("共有%d个对称数\n",n);
    return 0;
}
