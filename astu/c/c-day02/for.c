/*************************************************************************
        > File Name: for.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 15时21分20秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int i;
    for(i=0;i<=5;i++){
        printf("我是for循环：%d\n",i);
    }

    for(;;){
        if(i % 2 == 0){
            i++;
            continue;//终止本次循环，继续下一次
            printf("我是死循环第if：%d\n",i);
        }
        if(i>20){
            break;
            i++;
            printf("我是死循环的iff%d\n",i);
        }
    }

    while(i<8){
        printf("我是while循环%d\n",i);
    }
    return 0;
}
