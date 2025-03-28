/*************************************************************************
        > File Name: slow_cat.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月13日 星期四 15时17分20秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/time.h>

#define BUFSIZE 32
#define CNT     10

static int flag;

static void sig_handler(int s){
    flag = 1;
}
int mycpy_sysio(int rfd, int wfd);
int main(int argc, char** argv){
    int fd1;
    if(argc <2){
        return -1;
    }
    fd1 = open(argv[1], O_RDONLY);
    if(-1 == fd1){
        printf("error:%d,err_string:%s\n",errno,strerror(errno));
        perror("open()函数调用失败");
        return 1;
    }
    mycpy_sysio(fd1,1);
    close(fd1);
    return 0;
}
int mycpy_sysio(int rfd, int wfd){
    char buf[BUFSIZE] = {0};
    int cnt;
    struct sigaction act = { };
    struct sigaction oldact;
    struct itimerval itv, old_itv;

    act.sa_handler = sig_handler;
    sigaction(SIGALRM,&act,&oldact);
    itv.it_interval.tv_sec = 1;
    itv.it_interval.tv_usec = 0;
    itv.it_value.tv_sec = 1;
    itv.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &itv, &old_itv);

    while(1){
        while (!flag){
            pause();
        }
        flag = 0;
        memset(buf, 0 ,BUFSIZE);
        cnt = read(rfd, buf, CNT);
        if(0 == cnt){
            break;
        }else if(-1 == cnt){
            perror("read()");
            return -1;
        }
        write(wfd,buf,cnt);
    }
    sigaction(SIGALRM,&oldact, NULL);
    setitimer(ITIMER_REAL, &old_itv, NULL);
    return 0;
}

