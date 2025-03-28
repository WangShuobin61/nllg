/*:************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月07日 星期五 09时59分54秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include "lstack.h"

int main(int argc, char *argv[])
{
	lstack_t *mystack;
	int i;
	int n;

	// 命令行参数转化为整型数插入到栈中
	if (argc < 2)
		return 1;

	lstack_init(&mystack, sizeof(int));

	for (i = 1; i < argc; i++) {
		n = atoi(argv[i]);
		lstack_push(mystack, &n);
	}

	while (!lstack_empty(mystack)) {
		lstack_pop(mystack, &n);
		printf("%d ", n);
	}
	printf("\n");

	lstack_destroy(&mystack);

	return 0;
}
/*
static void show_char(const void *data)
{
	char *d = (char *)data;
	printf("%c", *d);
}

static int char_cmp(const void *data, const void *key)
{
	char *d = (char *)data;
	char *k = (char *)key;
	return *k - *d;
}
*/
