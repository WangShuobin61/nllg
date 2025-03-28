/*************************************************************************
        > File Name: test01.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 14时30分19秒
 ************************************************************************/

#include <stdio.h>

void test(void);
int mian(void)
{
    test();
    test();
    test();
    return 0;
}
void test(void)
{
    static int a =10;
  //  static int b;
    int c = 10;
  //  int d;

    a++;
   // b++;
    c++;
   // d++;

    printf("%d,%d",a,c);
}
