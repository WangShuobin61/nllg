/* ************************************
        > 文件名: primer_muxtex.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-18
        > 创建时间: 14:11:06
 *********************************** */

#include <stdio.h>
#include <stdlib,h>
#include <pthread.h>
#include <string.h>

#define START 100
#define END 300
#define N 4

static int cnt;
static pthread_mutex_t cnt_mut = PTHREAD_MUTEX_INITIALIZER;
