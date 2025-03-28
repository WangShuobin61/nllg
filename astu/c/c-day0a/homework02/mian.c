/*************************************************************************
        > File Name: mian.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 19时41分31秒
 ************************************************************************/

#include <stdio.h>
#include "mystr.h"
int main(void)
{
        int *arr = NULL;
    int size = 0;
    add_elm(&arr, &size, 1);
    add_elm(&arr, &size, 2);
    add_elm(&arr, &size, 3);
    traval(arr, size);
    del_eml(&arr, &size, 2);
    traval(arr, size);
    int index = find_elm(arr, size, 3);
    if (index!= -1) {
        printf("元素 3 的位置是：%d\n", index);
    } else {
        printf("未找到元素 3。\n");
    }
    free(arr);  // 释放内存
    return 0;
}
