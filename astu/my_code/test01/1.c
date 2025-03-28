/*************************************************************************
  > File Name: 1.c
  > Author: 逆旅流光
  > Mail: wang2206419334@foxmail.com
  > Created Time: 2025年02月15日 星期六 15时00分59秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    unsigned int a = 0, c = 0;

    do {
        --c;
        a = a - 1;
    } while (a > 0);
    printf("a = %u, c = %u\n", a, c);
    return 0;
}
