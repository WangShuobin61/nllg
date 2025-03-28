/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月13日 星期四 20时12分06秒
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
#include "tbf.h"

#define BUFSIZE 32
#define CPS 10     // 速率
#define BURST ((CPS) * 10) // 上限
#define CNT 10

int mycpy_sysio(int rfd, int wfd, int td);

int main(int argc, char *argv[]) {
    int fd1;
    int td;  // 令牌桶描述符

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fd1 = open(argv[1], O_RDONLY);
    if (fd1 == -1) {
        perror("open");
        return 1;
    }

    // 初始化令牌桶
    td = tbf_init(CPS, BURST);
    if (td == -1) {
        perror("tbf_init");
        close(fd1);
        return 1;
    }

    // 调用复制函数
    if (mycpy_sysio(fd1, 1, td) == -1) {
        perror("mycpy_sysio");
    }

    // 销毁令牌桶
    tbf_destroy(td);

    close(fd1);

    return 0;
}

int mycpy_sysio(int rfd, int wfd, int td) {
    char buf[BUFSIZE] = {0};
    int cnt;

    while (1) {
        // 获取令牌
        int fetched = tbf_fetch_token(td, CNT);
        if (fetched <= 0) {
            continue;
        }

        memset(buf, 0, BUFSIZE);
        cnt = read(rfd, buf, fetched);
        if (cnt == 0) {
            break;
        } else if (cnt == -1) {
            perror("read");
            return -1;
        }

        // 写入数据
        if (write(wfd, buf, cnt) != cnt) {
            perror("write");
            return -1;
        }
    }

    return 0;
}

