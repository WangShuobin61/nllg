/*************************************************************************
        > File Name: 03var.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 11时49分08秒
 ************************************************************************/

#include <stdio.h>
//未做初始化的全局变量 bss区 值一定为0
int golb;
// 初始化的全局变量 data段
int glob2 = 100;

int test(int num);
void getGlob(void);

int main()
{
    int a,b;
    glob = 200;
    test(100);
    getGlob();
    return 0;
}
int test(int num)
{
    int m, n;
}
