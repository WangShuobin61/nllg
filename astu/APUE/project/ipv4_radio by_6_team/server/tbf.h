#ifndef __TBF_THR_H
#define __TBF_THR_H

typedef struct{
	int token;
	int cps;
	int brust;
	pthread_mutex_t mutex;
	pthread_cond_t cond;
	int running;  //控制运行状态
}tbf_t;


//初始化
extern tbf_t* tbf_init(int cps, int burst);
//使用令牌
extern void tbf_fetch_token(tbf_t *bucket, int ntoken);
//归还令牌
extern void tbf_return_token(tbf_t *bucket, int ntoken);
//销毁
extern void tbf_destroy(tbf_t *bucket);

#endif
