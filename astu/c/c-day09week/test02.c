/*************************************************************************
        > File Name: test02.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月11日 星期六 10时33分07秒
 ************************************************************************/

#include <stdio.h>
	int main()
	{
	        int arr[]={11,12,13,14,15};
	        int *ptr = arr;
	        *(ptr++) += 100;
	        printf("%d %d\n",*ptr,*(++ptr));

            int	a = 1;
	printf("%d %d %d\n", a++, a++, a = 3);
	        return 0;	}
