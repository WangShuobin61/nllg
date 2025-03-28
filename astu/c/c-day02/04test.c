/*************************************************************************
        > File Name: 04test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 11时51分12秒
 ************************************************************************/

#include <stdio.h>
int main()

{
    int sc;
    printf("请输入一个整数成绩0-100之间：");
    scanf("%d",&sc);
    if(sc>=90 && sc <=100){
        printf("逆天，你太棒了！！");
        printf("你的评分是A级");
    } else if (sc >= 80 && sc <90)
        printf("你的评分是B");
     else if (sc >= 70 && sc <80)
        printf("你的评分是C");
     else if (sc >= 60 && sc <70)
        printf("你的评分是D");
     else 
        printf("你的评分是E,不及格！！！");
     

    return 0 ;
}
