/*************************************************************************
        > 文件名: pointer.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月15日 星期六 10时09分51秒
 ************************************************************************/

#include <stdio.h>
int main() {
    int num = 10;
    int *ptr;

    // 指针指向变量
    ptr = &num;

    // 输出变量的值和指针指向的值
    printf("变量 num 的值: %d\n", num);
    printf("指针 ptr 指向的值: %d\n", *ptr);
    printf("指针指向的地址：%p\n",&num);
    printf("指针指向的地址：%p\n",ptr);
    // 修改指针指向的值
    *ptr = 20;
    printf("修改后变量 num 的值: %d\n", num);

    int arr[5] ={1,2,3,4,5};
    int *ptr2;
    ptr2 = arr;
    int i;
    for(i=0;i<5;i++){
        printf("arr[%d],=%d\n",i,*(ptr2 + i));
        B
    }

    return 0;
}








