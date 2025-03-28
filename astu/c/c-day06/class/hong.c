/*************************************************************************
        > File Name: hong.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月08日 星期三 16时40分35秒
 ************************************************************************/

#include <stdio.h>
#define MAX2NUM(a,b) (a) > (b) ? (a) : (b)
#define SQUARE(x) (x)*(x)
#define SWAP(a,b) \
    do {\
        typeof(a) t;\
        t = (a);    \
        (a)=(b);    \
        (b)=t;      \
    } while (0)
    
int main(void)
{
    int n1=10,n2=20;
    printf("%d\n",MAX2NUM(n1,n2));
    printf("%d\n",SQUARE(n1 + 1));
    SWAP(n1,n2);
    printf("n1:%d n2:%d",n1,n2);

    return 0;
}
