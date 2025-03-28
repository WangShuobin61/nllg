/*************************************************************************
        > File Name: 07if.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月02日 星期四 19时22分54秒
 ************************************************************************/

#include <stdio.h>

int main(void)
{
	int num;

	scanf("%d", &num);

	// 奇数还是偶数
	num % 2 == 0 ? printf("偶数\n") : printf("奇数\n");

	return 0;
}

