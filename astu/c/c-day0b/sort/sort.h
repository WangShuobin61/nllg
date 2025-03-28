/*************************************************************************
        > File Name: sort.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月15日 星期三 19时22分54秒
 ************************************************************************/

#ifndef _SORT_H
#define _SORT_H

int compare_ints(const void* a, const void* b);
int compare_floats(const void* a, const void* b);
int compare_strings(const void* a, const void* b);
void sort(void* arr, size_t n, size_t elem_size, CompareFunc compare);

#endif
