/*************************************************************************
        > File Name: 01math.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 15时14分09秒
 ************************************************************************/

#include <stdio.h>
//判断是否为水仙花数
int fun01(int i)
{
    int t,num,sum=0,count=0;
    num = i;
    while (num>0){
        t = num%10;
        sum += t*t*t;
        num = num/10;
    }
    if (i == sum) 
        return i;
    else
        return 0;
}
