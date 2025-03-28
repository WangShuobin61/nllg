/*************************************************************************
        > File Name: lianxi.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 14时14分56秒
 ************************************************************************/

#include <stdio.h>

#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

bool is_prime(int num) {
    //usleep(1000000); 
    if (num <= 1) {
        return false;
    }
    if (num == 2) {
        return true;
    }
    if (num % 2 == 0) {
        return false;
    }
    for (int i = 3; i * i <= num; i += 2) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// 线程函数，用于检查指定范围内的数是否为质数
void* check_primes(void* arg) {
    int* range = (int*)arg;
    int start = range[0];
    int end = range[1];

    for (int i = start; i <= end; i++) {
        if (is_prime(i)) {
            printf("%d\n", i);
        }
    }

    return NULL;
}

int main() {
    // 线程数量
    const int num_threads = 4;
    pthread_t threads[num_threads];
    int ranges[num_threads][2];

    // 划分范围
    int start = 100;
    int end = 300;
    int step = (end - start + 1) / num_threads;

    for (int i = 0; i < num_threads; i++) {
        ranges[i][0] = start + i * step;
        if (i == num_threads - 1) {
            ranges[i][1] = end;
        } else {
            ranges[i][1] = start + (i + 1) * step - 1;
        }
    }

    // 创建线程
    for (int i = 0; i < num_threads; i++) {
        if (pthread_create(&threads[i], NULL, check_primes, (void*)ranges[i]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    // 等待所有线程完成
    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return 1;
        }
    }

    return 0;
}

