/*************************************************************************
        > File Name: mystr.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 19时41分42秒
 ************************************************************************/

#ifndef _MYSTR_H
#define _MYSTR_H

#include <stdlib.h>
int add_elm(int **p, int *n, int val);
int del_eml(int **p, int *n, int key);
void traval(const int *p, int n);
int find_elm(const int *p, int n, int key);

#endif
