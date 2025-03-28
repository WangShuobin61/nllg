/*************************************************************************
        > File Name: str.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月10日 星期五 14时43分34秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>
#define N   20

int main(void)
{   
    int i;
    char str[N];

    i = 0;
    printf("请输入一些大小写字母：");
    do{
        scanf("%c",&str[i]);
    } while (str[i++] !='\n' && i < N - 1);
    if(str[i-1] == '\n' )
        str[i-1] = '\0';
    else
        str[i] = '\0';
    printf("您输入的原字符数组是：");
    puts(str);
    
    long len = strlen(str);
    int end = (i==N-1)?i:i-1;
    i = end -1;
    printf("倒序输出：");
    do{
        putchar(str[i]);
    } while(i-- >= 0);
    printf("\n");

    printf("大小写转换：");
    for(i = 0;str[i];i++){
        if(str[i]>='A'&&str[i]<='Z')
            str[i] = str[i] + ('a'-'A');
        else if(str[i]>='a'&&str[i]<='z')
            str[i] = str[i] - ('a'-'A');
    }
    puts(str);

    return 0;
}
