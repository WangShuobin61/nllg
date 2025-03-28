/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月13日 星期一 18时30分27秒
 ************************************************************************/

#include <stdio.h>

int mystrlen(char *p);
void mystrncpy(char *n,char *m);
void mystrncat(char *n,char *m, int max_length);
int main(void)
{
    char str[20] = "hello world!";
    char str2[] = "Ara,mifen";
    printf("%d\n",mystrlen(str));
    mystrncpy(str,str2);
    puts(str);    
    mystrncat(str,str2,5);
    puts(str);
    return 0;
}
void mystrncpy(char *n, char *m)
{
    int i;
    int n_length = mystrlen(n);
    for (i = 0; i < n_length && *(m + i)!= '\0'; i++) {
        *(n + i) = *(m + i);
    }
    // 确保复制后的字符串以 '\0' 结尾
    *(n + i) = '\0';
}
void mystrncat(char *n, char *m, int max_length)
{
    int n_length = mystrlen(n);
    int i;
    for (i = 0; i < max_length && *(m + i)!= '\0'; i++) {
        *(n + n_length + i) = *(m + i);
    }
    // 确保连接后的字符串以 '\0' 结尾
    *(n + n_length + i) = '\0';
}
int mystrlen(char *p)
{
    int len = 0;
    while (*p!= '\0') {
        len++;
        p++;
    }
    return len;
}
