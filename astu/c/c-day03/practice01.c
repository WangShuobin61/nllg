/*************************************************************************
        > File Name: 01practice.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 09时42分29秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(){
    srand(time(NULL));
    int num,i,n=0;
    for (num = 1; num < 100; num++)
    {
        if(1 == num)
            continue;
        for(i=1;i<=num;i++){
            if(num % i == 0){
                break;
            }
        } 
        if(i == num){
            n++;
            printf("%d是一个质数",num);
        }
    }
    printf("100以内共有%d个质数",n);
    return 0;
}
