/*************************************************************************
        > File Name: 01dowhile.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 09时13分21秒
 ************************************************************************/

#include <stdio.h>
int main()
{
    int score;
    do{
        printf("请输入学生成绩：");
        scanf("%d",&score);
    } while (!(score >= 0 && score <= 100));
    switch(score/10){
        case 10:
        case 9:
            printf("您得到了90多分，NB!!!\n");
            break;
        case 8:
        case 7:
        case 6:
            printf("你及格了，NB!!!!\n");
            break;
        default:
            printf("你他妈的没及格，老铁~！！！\n");
            break;
    }
    return 0;
}
