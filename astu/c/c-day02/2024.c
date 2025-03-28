/*************************************************************************
        > File Name: 2024.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 14时27分40秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int years,m,d,sum;
    printf("请输入一个年份\n");
    scanf("%d",&years);
    printf("请输入一个月份\n");
    scanf("%d",&m);
    printf("请输入一个日期\n");
    scanf("%d",&d);

    switch (m-1) {
        case 11: sum+=30;
        case 10: sum+=31;
        case 9:
            sum+=30;
        case 8:
            sum+=31;
        case 7:
            sum+=30;
        case 6:
            sum+=30;
        case 5:
            sum+=31;
        case 4:
            sum+=30;
        case 3:
            sum+=31;
        case 2:
            sum+=((years/4 == 0 && years/100 !=0 && years/400 == 0)?29:28);
        case 1:
            sum+=31;
        default:
            break;
    }   sum+=d;
    printf("这是这年的第%d天\n",sum);

    return 0;
}
