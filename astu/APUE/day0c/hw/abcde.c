/* ************************************
        > 文件名: abcde.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-18
        > 创建时间: 20:49:37
 *********************************** */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#define NUM_THREADS 5

static char chars[NUM_THREADS] = {'a', 'b', 'c', 'd', 'e'};
static int current = 0;
static volatile sig_atomic_t exit_flag = 0;
static pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

static void alarm_handler(int signo);
static void *thr_job(void *s);

int main(void) 
{
    pthread_t tid[NUM_THREADS];
    int tid_ids[NUM_THREADS];
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = alarm_handler;
    sigaction(SIGALRM, &sa, NULL);
    
    alarm(5);

    for (int i = 0; i < NUM_THREADS; i++) {
        tid_ids[i] = i;
        if (pthread_create(&tid[i], NULL, thr_job, &tid_ids[i])) {
            perror("线程创建失败");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(tid[i], NULL);
    }

    pthread_mutex_destroy(&mut);
    pthread_cond_destroy(&cond);
    
    return 0;
}

static void *thr_job(void *s) 
{
    int id = *(int *)s;
    
    while (!exit_flag) {
        pthread_mutex_lock(&mut);
        while (current != id && !exit_flag) {
            pthread_cond_wait(&cond, &mut);
        }
        if (!exit_flag) {
            printf("%c", chars[id]);
            fflush(stdout);
            
            if (id == NUM_THREADS - 1) {
                current = (current + 1) % NUM_THREADS;
                pthread_cond_broadcast(&cond);
                pthread_mutex_unlock(&mut);  
                sleep(1);                   
                continue;           
            }
            
            current = (current + 1) % NUM_THREADS;
        }
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mut);
    }
    return NULL;
}

static void alarm_handler(int signo) 
{
    exit_flag = 1;
    pthread_cond_broadcast(&cond);
    printf("\n时间到！程序终止...\n");
}
