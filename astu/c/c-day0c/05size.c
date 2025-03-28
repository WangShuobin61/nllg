/*************************************************************************
        > File Name: 05size.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月16日 星期四 14时20分39秒
 ************************************************************************/

#include <stdio.h>
struct test2_st {
    char m;//4
    float n;//4
};
struct test_st {
    char a;//4
    struct test2_st d;//8
    short b;//4
    long c;//4
};
struct test_1 {
    char a;//4
    int c;//8
    long d;//8 
    long double e;//20
};
struct test_2 {
    long double a;//16
    int c;//4
    short d;//2
    char e;//8
};
int main(void)
{
    struct test_st t;
    struct test_1 a1;
    struct test_2 a2;
    printf("%ld\n",sizeof(t));
    printf("%p %p %p %p\n", &t.a, &t.d, &t.b, &t.c);
    printf("%ld\n",sizeof(float));
    printf("%ld\n",sizeof(double));
    printf("long:%ld\n",sizeof(long));
    printf("%ld\n",sizeof(long double));
    printf("%ld\n",sizeof(a1));
    printf("%p %p %p %p\n", &a1.a,  &a1.c, &a1.d, &a1.e);
    printf("%ld\n",sizeof(a2));
    printf("%p %p %p %p\n", &a2.a,  &a2.c, &a2.d, &a2.e);

    return 0;
}
