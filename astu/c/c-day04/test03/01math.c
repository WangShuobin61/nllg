/*************************************************************************
        > File Name: 01math.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 15时14分09秒
 ************************************************************************/

#include <stdio.h>
int fun01(int a)
{
    int i,num,sum=0,count=0;
    num = a;
    while (num > 0) { 
        num /= 10;
        count++;
    }
    for (i=1;i<=count;i++){
        sum += (a % 10)*(a % 10)*(a % 10);
        a = a / 10;
    }
    printf("您输入的这个数的每位立方和为：%d\n",sum);
    return 0;
}
int fun02(int m)
{
    int sum;
    if(m <= 2){
        return 1;
    } else {
        sum = fun02(m-1) + fun02(m-2);;
        return sum;
    }
    
    return 0;
}
