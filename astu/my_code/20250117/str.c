/*************************************************************************
        > File Name: str.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月17日 星期一 20时01分49秒
 ************************************************************************/

#include <stdio.h>
#include "str.h"

int main() {
    char str1[] = "Java";
    char str2[] = "C";
    printf("str1:");
    puts(str1);
    printf("str2:");
    puts(str2);
    int result = my_strcmp(str1, str2);
    if (result < 0) {
        printf("%s 小于 %s\n", str1, str2);
    } else if (result == 0) {
        printf("%s 等于 %s\n", str1, str2);
    } else {
        printf("%s 大于 %s\n", str1, str2);
    }
    
    char src[] = "Hello, World!";
    char dest[20];
    my_strcpy(dest, src);
    printf("复制后的字符串: %s\n", dest);
    return 0;
}
// 自定义 strcpy 函数
char *my_strcpy(char *dest, const char *src) {
    char *original_dest = dest;
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
    return original_dest;
}
int my_strcmp(const char *s1, const char *s2) {
    while (*s1 != '\0' && *s2 != '\0' && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

