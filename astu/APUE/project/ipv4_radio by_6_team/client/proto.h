#ifndef __PROTO_H__
#define __PROTO_H__

#include <stdint.h>

typedef int8_t chnid_t;

#define GROUP_ADDR	"230.2.3.4"
#define RCV_PORT	"2421"
#define CHN_NR		100
#define CHN_LIST_ID	0
#define	MIN_CHN_DATA_ID	1
#define MAX_CHN_DATA_ID	(CHN_NR + MIN_CHN_DATA_ID - 1)

#define MSG_CHN_MAX 1024
#define MAX_DATA 1024

#define MSG_LIST_MAX 1024
#define MAX_ENTRY 1024

// 列表
// 单个频道列表的结构
struct list_entry_st {
	chnid_t chnid; // 频道号
	uint16_t len; // 自述长度
	char desrc[1]; // 频道描述
}__attribute__((packed));
// 整个列表
struct chn_list_st {
	chnid_t chnid; /*must be CHN_LIST_ID*/
	struct list_entry_st lists[1];
}__attribute__((packed));

// 数据
struct chn_data_st {
	chnid_t chnid; /*MIN_CHN_DATA_ID ~ MAX_CHN_DATA_ID*/
	char data[MAX_DATA];
};

// 公用体
typedef union msg_st {
	chnid_t chnid;
	struct chn_list_st ls;
	struct chn_data_st dt;
}msg_st;

#endif
