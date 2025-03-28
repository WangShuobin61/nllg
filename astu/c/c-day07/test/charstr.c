/*************************************************************************
        > File Name: charstr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 18时52分19秒
 ************************************************************************/
#include <stdio.h>
#define N 10
int main(void)
{
    printf("=======题1=============\n");
    char str[N];
    int m = 0,n = 0,i=0;
    printf("请输入一个字符串：\n");
    do{
        scanf("%c",&str[m]);
    } while(str[m++] != '\n' && m < N);
    puts(str);
    m = 0;
    while(str[m]!='\0'){
        m++;
    }
    printf("str字符数组的长度是%d\n",m);
    printf("======题2.1=============\n");
    char arr[100] = "hello Java:";
    char arr2[] = "I Love python!";
    i = 0;
    int len2 = 0;
    while (arr2[len2]!= '\0') {
        len2++;
    }
    for (i = 0; i < len2; i++) {
        arr[i] = arr2[i];}
    arr[i] = '\0'; 
    puts(arr);
    printf("========题2.2============\n");
    char arr3[100] = "hello Java:";
    char arr4[] = "I Love python!";
    int j = 0, k = 0;
    while (arr3[j]!= '\0') {
        j++;
    }
    while (arr4[k]!= '\0') {
        arr3[j] = arr4[k];
        j++;
        k++;
    }
    arr3[j] = '\0'; 
    puts(arr3);

    return 0;
}
