/*************************************************************************
        > File Name: test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 09时47分03秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    unsigned int a = 0, c = 0;
    do{
        --c;
        a = a-1;
    }while(a > 0);
    printf("%d",c);
    return 0 ;
}
