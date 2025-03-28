/*************************************************************************
        > File Name: calendar.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 14时21分21秒
 ************************************************************************/

#include <stdio.h>
int main ()
{
    int i,years,month,day,runyear=0,n=0;
    printf("请输入一个 年 月 日：");
    scanf("%d %d %d",&years,&month,&day);
    for (i=1970;years>=i;i++){
    if(i % 4 == 0 && i % 100 != 0 || i % 400 ==0 ){
        runyear = runyear + 1  ;
    } 
    }
    n = (years-1970) * 365 + runyear;
    switch (month-1){
        case 11: n = n + 30;
        case 10: n = n + 31;
        case 9 : n = n + 30;
        case 8: n = n + 31;
        case 7: n = n + 31;
        case 6: n = n + 30;
        case 5: n = n + 31;
        case 4: n = n + 30;
        case 3: n = n + 31;
        case 2: 
            if(i % 4 == 0 && i % 100 != 0 || i % 400 ==0 ) n=n+29;
                else  n=n+28;     
        case 1: n = n+31;
        default: n += day;
                 break;    
    }   
    printf("%d年%d月%d日距离1970年1月1日过去了%d天\n",years,month,day,n);
    return 0;
}
