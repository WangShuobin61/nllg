/*************************************************************************
        > File Name: isChar.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 09时54分20秒
 ************************************************************************/

#ifndef _ISCHAR_H
#define _ISCHAR_H
/*
int is_upper(char c);

int is_lower(char c);

int is_digital(char c);

// 大写转小写
char upper_to_lower(char c);

// 小写转大写
char lower_to_upper(char c);

// 数字字符转化为对应的整型数
int digitalchar_to_int(char c);
*/


int isBig(char ch);

int isSmall(char ch);

int isSum(char ch);

// 大写转小写
char toSmall(char ch);

// 小写转大写
char toBig(char ch);

// 数字字符转化为对应的整型数
int toSum(char ch);

#endif
