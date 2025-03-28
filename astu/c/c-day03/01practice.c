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
    int i;
    int num = rand() % 100 ;//0-99的随机数
    for (i = (num-1); i > 1; i--)
    {
        if(num % i == 0 ){
            printf("%d不是质数\n",num);
            return 0;
        }  
    }
    printf("%d是质数",num);
    return 0;
}
