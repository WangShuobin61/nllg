#ifndef __PROTO_H__
#define __PROTO_H__
#include <stdint.h>
#define GROUP_ADDR      "230.2.3.4"
#define GROUP_PORT      2421
#define CHN_NR          200
#define CHN_LIST_ID     0
#define MIN_CHN_DATA_ID 1
#define MAX_CHN_DATA_ID (CHN_NR + MIN_CHN_DATA_ID - 1)
#define MAX_DATA_MSG    512

typedef int8_t chnid_t;

struct list_entry_st{
	chnid_t chnid;       // 频道号
	uint16_t len;			//自述长度
	char descr[];		//频道描述
}__attribute__((packed));

struct chn_list_st{
	chnid_t chnid;          //must be CHN_LIST_ID
	struct list_entry_st lists[];
}__attribute__((packed));

struct chn_data_st{
	chnid_t chnid;  //MIN_CHN_DATA_ID ~ MAX_CHN_DATA_ID
	char data[MAX_DATA_MSG];
}__attribute__((packed));

typedef union msg_st{
	chnid_t chnid;
	struct chn_list_st ls;
	struct chn_data_st dt;
}msg_t;

#endif













