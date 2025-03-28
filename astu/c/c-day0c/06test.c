/*************************************************************************
        > File Name: 06test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月16日 星期四 16时33分24秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    char arr[] = "9845613547";
    char* p = arr;

    printf("%c\n",*p);
    printf("%s\n",p);
    printf("%c\n",*(p++));
    printf("%s\n",p);
    printf("%c\n",*p++);
    printf("%s\n",p);
    printf("%c\n",++*p);
    printf("%s\n",p);
    printf("%c\n",*++p);
    printf("%s\n",p);
    printf("%c\n",(*p)++i);//有问题

    printf("%s\n",p);

    return 0;
}
