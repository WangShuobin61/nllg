/*************************************************************************
        > File Name: lainxi2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 14时34分50秒
 ************************************************************************/
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

bool is_prime(int num) {
    sleep(1);  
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

int main() {
    const int start = 100;
    const int end = 300;
    for (int i = start; i <= end; i++) {
        pid_t pid = fork();  
        if (pid < 0) {
            perror("fork");  
            return 1;
        } else if (pid == 0) {
            if (is_prime(i)) {
                printf("%d 是质数\n", i);
            }
            return 0;  
        }
    }
    // 父进程等待所有子进程结束
    for (int i = start; i <= end; i++) {
        wait(NULL);
    }

    return 0;
}

