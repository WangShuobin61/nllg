/*************************************************************************
        > File Name: tbf.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月13日 星期四 20时12分06秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include "tbf.h"

typedef struct {
    int token;
    int cps;
    int burst;
    struct itimerval itv;
} tbf_t;

static tbf_t *libs[MAXTBF];
static int inited;

// 定时器信号处理函数
static void sig_handler(int signo) {
    for (int i = 0; i < MAXTBF; i++) {
        if (libs[i] != NULL) {
            libs[i]->token += libs[i]->cps;
            if (libs[i]->token > libs[i]->burst) {
                libs[i]->token = libs[i]->burst;
            }
        }
    }
}

static void moduler_load() {
    struct sigaction sa;
    struct itimerval itv;

    // 注册信号处理函数
    sa.sa_handler = sig_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGALRM, &sa, NULL) < 0) {
        perror("sigaction");
        exit(1);
    }

    // 设置定时器
    itv.it_interval.tv_sec = 1;
    itv.it_interval.tv_usec = 0;
    itv.it_value.tv_sec = 1;
    itv.it_value.tv_usec = 0;
    if (setitimer(ITIMER_REAL, &itv, NULL) < 0) {
        perror("setitimer");
        exit(1);
    }
}

int tbf_init(int cps, int burst) {
    // 当第一次调用初始化令牌桶，启动信号
    if (inited == 0) {
        moduler_load();
        inited = 1;
    }

    // 查找空闲位置
    for (int i = 0; i < MAXTBF; i++) {
        if (libs[i] == NULL) {
            // 开辟存储空间
            libs[i] = (tbf_t *)malloc(sizeof(tbf_t));
            if (libs[i] == NULL) {
                perror("malloc");
                return -1;
            }
            // 成员初始化
            libs[i]->token = 0;
            libs[i]->cps = cps;
            libs[i]->burst = burst;
            return i;
        }
    }
    return -1; // 没有空闲位置
}

int tbf_fetch_token(int td, int ntoken) {
    if (td < 0 || td >= MAXTBF || libs[td] == NULL) {
        return -1;
    }
    if (libs[td]->token >= ntoken) {
        libs[td]->token -= ntoken;
        return ntoken;
    } else {
        int ret = libs[td]->token;
        libs[td]->token = 0;
        return ret;
    }
}

int tbf_return_token(int td, int ntoken) {
    if (td < 0 || td >= MAXTBF || libs[td] == NULL) {
        return -1;
    }
    libs[td]->token += ntoken;
    if (libs[td]->token > libs[td]->burst) {
        libs[td]->token = libs[td]->burst;
    }
    return 0;
}

void tbf_destroy(int td) {
    if (td < 0 || td >= MAXTBF || libs[td] == NULL) {
        return;
    }
    free(libs[td]);
    libs[td] = NULL;
}

void tbf_destroy_all(void) {
    for (int i = 0; i < MAXTBF; i++) {
        if (libs[i] != NULL) {
            free(libs[i]);
            libs[i] = NULL;
        }
    }
}

