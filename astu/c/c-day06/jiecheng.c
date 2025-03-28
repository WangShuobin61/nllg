/*************************************************************************
        > File Name: jiecheng.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 11时14分26秒
 ************************************************************************/

#include <stdio.h>
int jiecheng(){
    long sum;
    long sum2 = 0;
    int n,i;
    int validInput;
    do{
        validInput = 1;
        printf("请输入一个正整数n=");
        if(scanf("%d",&n)!=1){
            printf("输入不合法；请重新输入一个正整数n=");
            validInput = 0;
        } else {
            char nextChar = getchar();
            if (nextChar!= '\n' && nextChar!= EOF) {  // 检查输入是否完整，避免浮点数输入
                                                      // 清除输入缓冲区
                while (getchar()!= '\n');
                validInput = 0;
                printf("输入不合法，请输入一个正整数n=");
            }
        }
    } while (!validInput);//输入合法性校验
    for(n;n>0;n--){
        sum = 1;
        for(i=n;i>0;i--){
            sum *= i; 
        }
        sum2 += sum;
    }
    printf("1!+2!+3!+...+n!=%ld\n",sum2);
    return 0;
}
int main(void)
{
    long getsum;
    jiecheng();
    return 0;
}
