/*************************************************************************
        > File Name: homework_arrstr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月15日 星期三 18时25分54秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>

int main(int argc, char** argv)
{
    char arr[] = "hello world";
    char* p = arr;
    
    // 使用 strlen 函数计算字符串的长度
    size_t len = strlen(arr);
    printf("字符串的长度是: %zu\n", len);
    
    // 使用 strcmp 函数比较两个字符串
    char str1[] = "hello";
    char str2[] = "world";
    int cmp_result = strcmp(str1, str2);
    if (cmp_result < 0) {
        printf("str1 小于 str2\n");
    } else if (cmp_result == 0) {
        printf("str1 等于 str2\n");
    } else {
        printf("str1 大于 str2\n");
    }
    
    // 使用 strncpy 函数复制字符串的一部分
    char dest[20];
    strncpy(dest, arr, 5);
    dest[5] = '\0';  // 确保复制后的字符串以 '\0' 结尾
    printf("复制的字符串: %s\n", dest);
    
    // 使用 strncat 函数追加字符串的一部分
    char dest2[20] = "hello";
    strncat(dest2, arr, 6);
    printf("连接后的字符串: %s\n", dest2);
    
    // 使用 strchr 函数查找字符
    char* found_char = strchr(arr, 'l');
    if (found_char!= NULL) {
        printf("字符 'l' 的位置是: %ld\n", found_char - arr);
    } else {
        printf("未找到字符 'l'\n");
    }
    
    // 使用 strstr 函数查找子字符串
    char* found_substr = strstr(arr, "world");
    if (found_substr!= NULL) {
        printf("子字符串 'world' 的位置是: %ld\n", found_substr - arr);
    } else {
        printf("未找到子字符串 'world'\n");
    }
    
    return 0;
}
