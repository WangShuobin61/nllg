/* ************************************ 
        > 文件名: Token_bucket.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-18
        > 创建时间: 21:06:14
 *********************************** */

#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>

#define BUFSIZE 32
#define CNT 10
#define CPS 10
#define BURST (CPS * 10)

static int token = BURST;
static pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t con = PTHREAD_COND_INITIALIZER;

static void* timer_thread(void* s)
{
    while (1) {
        sleep(1);
        pthread_testcancel();
        pthread_mutex_lock(&mut);
        token = (token + CPS) > BURST \
                ? BURST : (token + CPS);
        pthread_cond_broadcast(&con);
        pthread_mutex_unlock(&mut);
    }
    return NULL;
}

int mycpy_sysio(int rfd, int wfd);

int main(int argc, char* argv[])
{
    int fd1;
    int err;
    pthread_t tid;

    if (argc < 2) {
        fprintf(stderr, "用法: %s <文件名>\n", argv[0]);
        return 1;
    }

    if ((fd1 = open(argv[1], O_RDONLY)) == -1) {
        fprintf(stderr, "无法打开文件 %s: %s\n"\
                , argv[1], strerror(errno));
        return 1;
    }

    if ((err = pthread_create(&tid, NULL, \
                    timer_thread, NULL))) {
        fprintf(stderr, "线程创建失败: %s\n"\
                , strerror(err));
        close(fd1);
        return 1;
    }

    if (mycpy_sysio(fd1, STDOUT_FILENO) == -1) {
        fprintf(stderr, "文件复制失败\n");
    }

    pthread_cancel(tid);
    pthread_join(tid, NULL);
    close(fd1);
    
    return 0;
}

int mycpy_sysio(int rfd, int wfd)
{
    char buf[BUFSIZE];
    ssize_t bytes_read;

    while (1) {
        pthread_mutex_lock(&mut);
        while (token < CNT) {
            pthread_cond_wait(&con, &mut);
        }
        token -= CNT;
        pthread_mutex_unlock(&mut);

        if ((bytes_read = read\
                    (rfd, buf, CNT)) == -1) {
            if (errno == EINTR) continue;
            perror("读取错误");
            return -1;
        }

        if (bytes_read == 0) break;

        if (write(wfd, buf, bytes_read) != bytes_read) {
            perror("写入错误");
            return -1;
        }
    }
    
    return 0;
}

