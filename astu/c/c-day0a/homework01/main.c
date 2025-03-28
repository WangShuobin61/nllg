/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 18时38分03秒
 ************************************************************************/

#include <stdio.h>
#include "str.h"
int main(void)
{
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = mygetline(&line, &len, stdin))!= -1) {
        printf("Read line: %s\n", line);
        char *found = mystrstr(line, "test");
        if (found) {
            printf("Found 'test' at position: %ld\n", found - line);
        }
        char *ch = mystrchr(line, 'a');
    // 测试 mygetline 函数
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    printf("请输入一行文本：\n");
    read = mygetline(&line, &len, stdin);
    if (read!= -1) {
        printf("读取到的行：%s\n", line);
        free(line);
        line = NULL;
        len = 0;
    } else {
        printf("读取行时出错。\n");
    }

    // 测试 mystrchr 函数
    char str[] = "Hello, World!";
    char *result_chr = mystrchr(str, 'o');
    if (result_chr) {
        printf("在字符串 \"%s\" 中找到字符 'o' 的位置：%ld\n", str, result_chr - str);
    } else {
        printf("在字符串 \"%s\" 中未找到字符 'o'。\n", str);
    }

    // 测试 mystrstr 函数
    char haystack[] = "This is a test string.";
    char needle[] = "test";
    char *result_str = mystrstr(haystack, needle);
    if (result_str) {
        printf("在字符串 \"%s\" 中找到子串 \"%s\" 的位置：%ld\n", haystack, needle, result_str - haystack);
    } else {
        printf("在字符串 \"%s\" 中未找到子串 \"%s\"。\n", haystack, needle);
    }

    return 0;        if (ch) {
            printf("Found 'a' at position: %ld\n", ch - line);
        }
        free(line);  // 释放分配的内存
        line = NULL;
        len = 0;
    }
    return 0;
}
