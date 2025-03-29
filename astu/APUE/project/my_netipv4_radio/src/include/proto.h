#ifndef PROTO_H__
#define PROTO_H__

#include "site_type.h"

#define DEFAULT_MGROUP "224.2.2.2"
#define DEFAULT_RCVPORT "1989"
#define CHANNEL_NUM 100
#define LIST_CHANNEL_ID 0
#define MIN_CHANNEL_ID 1
#define MAX_CHANNEL_ID (MIN_CHANNEL_ID + CHANNEL_NUM - 1)
#define MSG_CHANNEL_MAX (65536 - 20 - 8)
#define MAX_DATA (MSG_CHANNEL_MAX - sizeof(chnid_t))
#define MSG_LIST_MAX (65536 - 20 - 8) 
#define MAX_ENTRY (MSG_LIST_MAX - sizeof(chnid_t)) 

struct msg_channel_st // 频道id && 发送/接收的数据
{
    chnid_t chnid; 
    uint8_t data[1]; 
}__attribute__((packed)); //不对齐

struct msg_list_entry_st // 节目信息：频道id && 结构体长度长度 && 节目描述
{
    chnid_t chnid;
    uint16_t len;
    uint8_t desc[1];
}__attribute__((packed));

struct msg_list_st// 节目单：频道id && 节目信息
{
    chnid_t chnid;
    struct msg_list_entry_st entry[1];// 结构体数组，结构体数组的长度是不确定的，所以不能定义长度为0的数组
}__attribute__((packed));//不对齐

#endif

