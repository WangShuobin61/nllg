/* ************************************
        > 文件名: fsm.h
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-19
        > 创建时间: 16:37:08
 *********************************** */

#ifndef _FSM_H
#define _FSM_H

#define BUFSIZE 1024

enum {
    STATE_R, STATE_W, STATE_E, STATE_T
};

typedef struct {
    int rfd, wfd;
    int state;
    char buf[BUFSIZE];
    int read_cnt;
    int write_cnt;
    char *errmsg;
}fsm_t;

int fsm_init(fsm_t **my_fsm, int rfd, int wfd);
int fsm_drive(fsm_t *my_fsm);
void fsm_destroy(fsm_t **my_fsm);

#endif
