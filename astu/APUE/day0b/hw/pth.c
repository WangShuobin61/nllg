/* ************************************
        > 文件名: pth.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-17
        > 创建时间: 18:57:32
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_NUM 300
#define MIN_NUM 100
#define THREAD_COUNT 4

int is_Pri(int num);
void* check_primes(void* arg);

int main() {
    pthread_t threads[THREAD_COUNT];
    int ranges[THREAD_COUNT][2];

    int chunk = (MAX_NUM - MIN_NUM + 1) / THREAD_COUNT;
    for (int i = 0; i < THREAD_COUNT; i++) {
        ranges[i][0] = MIN_NUM + i * chunk;
        ranges[i][1] = (i == THREAD_COUNT - 1) ? MAX_NUM : ranges[i][0] + chunk - 1;
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, check_primes, ranges[i]) != 0) {
            perror("线程创建失败");
            return 1;
        }
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("线程等待失败");
            return 1;
        }
    }

    return 0;
}

int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

void* check_primes(void* arg) {
    int* range = (int*)arg;
    int start = range[0];
    int end = range[1];
    for (int i = start; i <= end; i++) {
        if (is_prime(i)) {
            printf("%d 是质数\n", i);
            sleep(1);
        }
    }
    return NULL;
}
