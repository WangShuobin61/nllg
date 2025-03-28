/*************************************************************************
        > File Name: sigsupend.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月13日 星期四 09时52分08秒
 ************************************************************************/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

static void handler1(int s);

int main(void) {
    int i, j;
    sigset_t set, oldset;
    struct sigaction act;

    // 使用 sigaction 函数设置信号处理
    act.sa_handler = handler1;
    act.sa_flags = 0;
    sigemptyset(&act.sa_mask);
    sigaction(SIGINT, &act, NULL);

    // 初始化信号集，添加要屏蔽的信号
    sigemptyset(&set);
    sigaddset(&set, SIGRTMIN);
    sigaddset(&set, SIGRTMIN + 5);

    // 屏蔽指定信号，并保存原信号掩码
    sigprocmask(SIG_BLOCK, &set, &oldset);

    // 外层循环控制整体输出轮数
    for (i = 0; i < 10; i++) {
        // 内层循环控制每轮输出星号的数量
        for (j = 0; j < 5; j++) {
            write(1, "*", 1);
            sleep(1);
        }
        printf("\n");
        // 暂时恢复原信号掩码，等待信号
        sigsuspend(&oldset);
    }

    return 0;
}

// 信号处理函数
static void handler1(int s) {
    write(1, "!", 1);
}

