/*************************************************************************
        > File Name: 2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月02日 星期四 15时50分59秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    int num,var;
    
    num=0;
    var=100;

    //num>0为假，直接判定整个&&逻辑为假，var++不执行
    printf("%d",num > 0 && var++);
    printf("num:%d var:%d\n",num,var);

    //num>=0为真，直接判定整个||逻辑为真，var++不执行
    printf("%d",num >= 0 || var++);
    printf("num:%d var:%d\n",num,var);

return 0;
}
