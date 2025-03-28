/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月06日 星期一 17时11分30秒
 ************************************************************************/
#include <stdio.h>
#include "01math.h"
#include "isChar.h"
//a.水仙花数首先是一个三位数，这个数每一位的立方和等于这个数本身。要求得到所有的水仙花数打印输出。
int main()
{
    int i,num,count=0;
    char ch;
    for (i=100;i<1000;i++){
        num = fun01(i);
        if (num > 0){
            printf ("%d ",num);
            count++;
        }
    }
    printf("\n共有%d个三位水鲜花数\n",count);

    while (1) {
		scanf("%c", &ch);	
		if ('\n' == ch)
			break;
		if (isBig(ch)) {
			printf("%c", toSmall(ch));
		} else if (isSmall(ch)) {
			printf("%c", toBig(ch));
		} else if (isSum(ch)) {
			printf("%d", toSum(ch));
		} else {
			printf("%c", ch);
        }
        }
    printf("\n");


    return  0;
}

