/*************************************************************************
        > File Name: MyCal.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 16时29分47秒
 ************************************************************************/

#include <stdio.h>
#define BASE_YEAR   1970
#include "02fun.h"
//函数的声明
//  声明要与函数的定义一直，只是不需要函数的实现，
//      但一定要有分号，参数可以只写类型
//
//int is_leap(int year);
//int days_month(int month,int year);

int main()
{
    int year,month;
    int sumdays =0;
    int i;
    int first_day;
    int monthdays;

    do {
        printf("请输入日期（month/year）:");
        scanf("%d %d",&month,&year);
    } while (!(month >= 1 && month <= 12) || !(year >= BASE_YEAR));
    

    for (i = BASE_YEAR;i<year;i++) {
        sumdays += is_leap(i) +365;
    }

    for (i=1;i<month;i++) {
        sumdays += days_month(i,year);
    }
    sumdays +=1;
    printf("%d/%d/1距离1970/1/1过去了%d天\n",year,month,sumdays);

    first_day = (sumdays+3)%7;
    printf("这天是星期%d\n",first_day);
    monthdays = days_month(month,year);
    printf("      %d年%d月\n",year,month);
    printf("日 一 二 三 四 五 六\n");
    for (i=0;i<first_day;i++){
        printf("   ");
    }
    for (i=1;i<= monthdays;i++){
        printf("%2d%c",i,(i+first_day)%7 ==0?'\n':' ');
    }
    printf("\n");
    

    return 0;
}

/*
 *判断是否为闰年
 *  结果返回值 函数名 is_leap（已知条件参数int year, ...）；
 *  
 * */
/*
int is_leap (int year)
{
        //函数的实现
        if (  year % 4 == 0 && year %100 != 0 || year %400 ==0)
            return 1;
        else 
            return 0;

}

 *计算月份的天数
 year是当month为2时所必要的,()内表示形参列表
 days_month(int month,int year)
 * */
/*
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
*/






