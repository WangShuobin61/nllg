/*************************************************************************
        > File Name: 02fun.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 14时09分06秒
 ************************************************************************/

#include <stdio.h>
int add(int a,int b)
{
    int sum = a+b;
    return sum;
}


int is_leap (int year)
{
        //函数的实现
        if (  year % 4 == 0 && year %100 != 0 || year %400 ==0)
            return 1;
        else 
            return 0;

}
/*
 *计算月份的天数
 year是当month为2时所必要的,()内表示形参列表
 days_month(int month,int year)
 * */
int days_month(int month,int year)
{
    int ret;

    if(1 == month || 3 ==month || 5== month ||7 == month||8==month||10==month||12==month )
        ret = 31;
    else if (4==month||6==month||9==month||11==month)
        ret = 30;
    else if(2==month){
       ret = 28 + is_leap(year);
    } else {
        ret = -1;
    }
    return ret;
}
