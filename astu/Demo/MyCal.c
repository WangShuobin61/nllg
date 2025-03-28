/*************************************************************************
        > File Name: MyCal.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 16时29分47秒
 ************************************************************************/

#include <stdio.h>
#define BASE_YEAR   1970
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
        sumdays += (i%4==0 && i %100 !=0 || i%400==0) +365;
    }

    for (i=1;i<month;i++) {
        if (1==i||3==i||5==i||7==i||8==i||10==i||12==i) {
            sumdays += 31;
        } else if (2==i) {
            sumdays += (year %4 ==0&&year%100!=0||year%400==0?29:28);
        } else {
            sumdays += 30;
        }
    }
    sumdays +=1;
    printf("%d/%d/1距离1970/1/1过去了%d天\n",year,month,sumdays);

    first_day = (sumdays+3)%7;
    printf("这天是星期%d\n",first_day);

    if (1==month||3==month||5==month||7==month||8==month||10==month||12==month) {
        monthdays = 31;
    } else if (4==month||6==month||9==month||11==month) {
        monthdays += 30;
    } else {
        if (year%4==0&&year%100!=0||year%400==0) {
            monthdays = 29;
        } else {
            monthdays = 28;
        }
    }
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
