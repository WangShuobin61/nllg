#ifndef __MLIB_H__
#define __MLIB_H__
#include "../include/proto.h"
#define MLIB_PATH "~/media/*"
#define DES_NAME  "~/media/*/descr.txt"
typedef struct {
    long long bps; // 比特率 (bps)
    int time;      // 时长 (秒)
} mp3_info_t;
extern mp3_info_t info[MAX_CHN_DATA_ID + 1];

extern int mlib_get_chn_list(struct chn_list_st **mylist, int *size);
extern int get_chn_info(void);
extern int mlib_read_chn_data(chnid_t chnid, void *buf, int size);
//读取文件返回读取长度
#endif
