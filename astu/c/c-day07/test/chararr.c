/*************************************************************************
        > File Name: chararr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 18时37分42秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    char arr[] = "hello Java";
    int i=0;
    while (arr[i]!= '\0'){
        i++;
    }
    printf("这个数组的长度是%d\n",i);
    return 0;
}
