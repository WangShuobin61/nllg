#include "mlib.h"
#include <glob.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <libavformat/avformat.h>
#define PATHBUF 128
struct channel_contex_st{
	chnid_t chnid;
	int fd;
	glob_t mp3glob;
	int pos;
	off_t offset;
};
mp3_info_t info[MAX_CHN_DATA_ID + 1];
static struct channel_contex_st channel[MAX_CHN_DATA_ID + 1];
static void get_mp3_media_info(const char *filename, mp3_info_t *info) {
    AVFormatContext *fmt_ctx = NULL;
    int ret = 0;  // 用于检查 FFmpeg API 返回值

    // 初始化 info 结构体，避免野指针问题
    if (info == NULL) {
        fprintf(stderr, "错误：info 指针为 NULL\n");
        return;
    }
    memset(info, 0, sizeof(mp3_info_t));  // 清零结构体

    // 初始化 FFmpeg 网络库（非必须，但保留以防万一）
    avformat_network_init();

    // 打开文件并设置解析参数
    AVDictionary *options = NULL;
    av_dict_set(&options, "probesize", "10000000", 0);
    av_dict_set(&options, "analyzeduration", "100000000", 0);

    ret = avformat_open_input(&fmt_ctx, filename, NULL, &options);
    if (ret < 0) {
        fprintf(stderr, "无法打开文件: %s\n", filename);
        goto CLEANUP;
    }

    // 强制完整解析流信息
    ret = avformat_find_stream_info(fmt_ctx, NULL);
    if (ret < 0) {
        fprintf(stderr, "无法获取流信息\n");
        goto CLEANUP;
    }

    // 查找第一个音频流
    int audio_stream_index = -1;
    for (int i = 0; i < fmt_ctx->nb_streams; i++) {
        if (fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            audio_stream_index = i;
            break;
        }
    }

    if (audio_stream_index == -1) {
        fprintf(stderr, "未找到音频流\n");
        goto CLEANUP;
    }

    AVStream *audio_stream = fmt_ctx->streams[audio_stream_index];

    // 获取时长（优先使用容器层数据）
    if (fmt_ctx->duration != AV_NOPTS_VALUE) {
        info->time = (int)(fmt_ctx->duration / AV_TIME_BASE);  // 转换为秒
    } else if (audio_stream->duration != AV_NOPTS_VALUE) {
        info->time = (int)(audio_stream->duration * av_q2d(audio_stream->time_base));
    } else {
        fprintf(stderr, "无法获取时长\n");
    }

    // 获取码率（优先使用流层数据）
    if (audio_stream->codecpar->bit_rate > 0) {
        info->bps = audio_stream->codecpar->bit_rate;
    } else {
        info->bps = fmt_ctx->bit_rate;
    }
CLEANUP:
    // 清理资源（安全处理 NULL 指针）
    av_dict_free(&options);
    if (fmt_ctx) {
        avformat_close_input(&fmt_ctx);
    }
}

int get_chn_info(void)
{
	int i;
	glob_t globres;
	char path[PATHBUF] = {};	
	if(glob(MLIB_PATH, GLOB_TILDE, NULL, &globres))
	{
		fprintf(stderr, "glob failed \n");
		return -1;
	}
	//频道目录名的长度要一致	
	for(i = 0;i < globres.gl_pathc; i++)
	{
		channel[i + 1].chnid = i + 1;
		strcpy(path, globres.gl_pathv[i]);//path = "~/media/*"
		if(glob(strcat(path, "/*.mp3"), GLOB_TILDE, NULL, &channel[i + 1].mp3glob))
		{

			fprintf(stderr, "glob failed \n");
			return -1;
		}
		get_mp3_media_info(channel[i+1].mp3glob.gl_pathv[channel[i+1].pos], &info[i+1]);
		channel[i+1].pos = 0;
		channel[i+1].offset = 0;
		channel[i+1].fd = open(channel[i+1].mp3glob.gl_pathv[channel[i+1].pos], O_RDONLY);
		if(channel[i+1].fd == -1)
		{
			perror("open channel");
			return -1;
		}
	}
	return 0;
}

static struct list_entry_st *load_descr(const char *path, const chnid_t chnid)
{
	FILE *rfp;
	rfp = fopen(path, "r");
	if(rfp == NULL)
	{
		fprintf(stderr, "fopen failed\n");
		return NULL;
	}
	
	int size;
	int file_len;

	//计算文件长度
	fseek(rfp, 0, SEEK_END);
	file_len = ftell(rfp);
	fseek(rfp, 0, SEEK_SET);
	size = sizeof(struct list_entry_st) + file_len + 1;// 多一个'\0';
	struct list_entry_st *entry = malloc(size);
	//赋值
	entry->chnid = chnid;
	entry->len = file_len + 1;
	fread(entry->descr, 1, file_len, rfp);
	entry->descr[file_len] = '\0';


	fclose(rfp);
	return entry;
}
int mlib_get_chn_list(struct chn_list_st **mylist, int *size)
{
	glob_t globres;
	int offset;
	int i, count = 0;
	int ret;

	if(glob(DES_NAME, GLOB_TILDE, NULL, &globres))
	{
		fprintf(stderr, "glob failed \n");
		return -1;
	}

	offset = sizeof(struct chn_list_st);//计算list大小
	*mylist = malloc(offset);
	(*mylist)->chnid = CHN_LIST_ID;
	struct chn_list_st *p;
	int add_len;

	for(i = 0;i < globres.gl_pathc;i++)
	{
		struct list_entry_st *entry = load_descr(globres.gl_pathv[i], i + 1);
		add_len = sizeof(struct list_entry_st) + entry->len;
	
		if(entry){
			p = realloc(*mylist, offset + add_len);
	
			if(p == NULL)
			{
				free(entry);
				free(*mylist);
				*mylist = NULL;
				globfree(&globres);
				return -1;
			}

			(*mylist) = p;
			memcpy((char *)(*mylist) + offset, entry, add_len);
			offset += add_len;
			free(entry);
			count++;
		}
	}
	*size = count;
	globfree(&globres);
	return 0;
}

static int open_next(chnid_t chnid)
{
	int i;
	for(i = 0;i < channel[chnid].mp3glob.gl_pathc;i++){
		channel[chnid].pos++;
		if(channel[chnid].pos == channel[chnid].mp3glob.gl_pathc)
		{
			channel[chnid].pos = 0;
		}

		close(channel[chnid].fd);
		get_mp3_media_info(channel[chnid].mp3glob.gl_pathv[channel[chnid].pos], &info[chnid]);
		channel[chnid].fd = open(channel[chnid].mp3glob.gl_pathv[channel[chnid].pos], O_RDONLY);
		if(channel[chnid].fd == -1)
		{
			perror("open()");
			return -1;
		}
		channel[chnid].offset = 0;
		return 0;
	}
	return -1;
}


int mlib_read_chn_data(chnid_t chnid, void *buf, int size)
{
	int len;
	while(1)
	{
		len = pread(channel[chnid].fd, buf, size, channel[chnid].offset);
		if(len == -1)
		{
			perror("pread()");
			
			open_next(chnid);
		}
		else if(len == 0)
		{
			channel[chnid].offset = 0;
			open_next(chnid);	
		}	
		else if(len > 0)
		{
			channel[chnid].offset += len;
			break;
		}
	}	
	return len;	
}
