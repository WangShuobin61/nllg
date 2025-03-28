/*************************************************************************
        > File Name: 02var2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 11时54分48秒
 ************************************************************************/

#include <stdio.h>

// 外部（全局变量）声明
extern int glob, glob2;

void getGlob(void)
{
	// 全局变量，整个进程都可以访问
	printf("glob:%d, glob2:%d\n", glob, glob2);
	// printf("a:%d, b:%d\n", a, b); main的局部变量，只能在main中用
}

