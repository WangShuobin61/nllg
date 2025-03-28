/*************************************************************************
        > File Name: potinarr03.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月15日 星期三 14时23分10秒
 ************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    int i;
    for(i = 0;i<argc;i++){
        puts(argv[i]);
    }
    int num1, num2;
    num1 = atoi(argv[1]);
    num2 = atoi(argv[3]);
    if(0 == strcmp(argv[2],"+"))
        printf("%d+%d=%d\n",num1,num2,num1+num2);
    if(0 == strcmp(argv[2],"-"))
        printf("%d-%d=%d\n",num1,num2,num1-num2);
    if(0 == strcmp(argv[2],"x"))
        printf("%dx%d=%d\n",num1,num2,num1*num2);
    if(0 == strcmp(argv[2],"/"))
        printf("%d/%d=%d\n",num1,num2,num1/num2);
    return 0;
}
