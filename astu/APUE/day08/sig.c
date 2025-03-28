/*************************************************************************
        > File Name: sig.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月12日 星期三 11时38分26秒
 ************************************************************************/
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sys/wait.h>
pid_t child_pid;

static void parent_handler(int s) {
    printf("[%d]父进程world\n", getpid());
    kill(child_pid, SIGUSR2);
}

static void child_handler(int s) {
    printf("[%d]子进程byebye\n", getpid());
    exit(0);
}

int main(void) {
    pid_t pid;
    pid = fork();
    if (-1 == pid) {
        perror("fork()");
        return -1;
    }
    if (0 == pid) {
        child_pid = getpid();
        signal(SIGUSR2, child_handler);
        printf("[%d]子进程hello\n", getpid());
        kill(getppid(), SIGUSR1);
        pause();
    } else {
        child_pid = pid;
        signal(SIGUSR1, parent_handler);
        pause();
    }
    wait(NULL);
 
    return 0;
}

