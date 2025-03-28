#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "tbf.h"

static void *thr_job(void *s);

tbf_t* tbf_init(int cps, int brust)
{
	tbf_t *bucket = malloc(sizeof(tbf_t));
	if(!bucket) return NULL;
	bucket->token = 0;
	bucket->cps = cps;
	bucket->brust = brust;
	bucket->running = 1;

	pthread_mutex_init(&bucket->mutex, NULL);
	pthread_cond_init(&bucket->cond, NULL);

	pthread_t tid;
	if(pthread_create(&tid, NULL, thr_job, bucket)){
		free(bucket);
		return NULL;
	}

	pthread_detach(tid);	// 分离线程，无需主线程等待
	return bucket;
}

void tbf_fetch_token(tbf_t *bucket, int ntoken)
{
	pthread_mutex_lock(&bucket->mutex);
	while(bucket->token < ntoken && bucket->running)
	{
		pthread_cond_wait(&bucket->cond, &bucket->mutex);
	}

	if(bucket->running){
		bucket->token -= ntoken;
	}
	pthread_mutex_unlock(&bucket->mutex);

}

void tbf_return_token(tbf_t *bucket, int ntoken)
{
	pthread_mutex_lock(&bucket->mutex);
	if(bucket->token + ntoken > bucket->brust){
		bucket->token = bucket->brust;
	}else{
		bucket->token += ntoken;
	}
	pthread_cond_broadcast(&bucket->cond);
	pthread_mutex_unlock(&bucket->mutex);
}

void tbf_destroy(tbf_t *bucket)
{
	if(!bucket)  return;

	pthread_mutex_lock(&bucket->mutex);
	bucket->running = 0;
	pthread_cond_broadcast(&bucket->cond);
	pthread_mutex_unlock(&bucket->mutex);

	pthread_mutex_destroy(&bucket->mutex);
	pthread_cond_destroy(&bucket->cond);

	free(bucket);
}

static void *thr_job(void *s)
{
	tbf_t *tb = (tbf_t *)s;
	struct timespec tm;
	clock_gettime(CLOCK_MONOTONIC, &tm);
	while(1){
		struct timespec now;
		clock_gettime(CLOCK_MONOTONIC, &now);

		pthread_mutex_lock(&tb->mutex);
		if(!tb->running){
			pthread_mutex_unlock(&tb->mutex);
			break;
		}
		tb->token += (now.tv_sec - tm.tv_sec) * tb->cps;
		if(tb->token > tb->brust)
			tb->token = tb->brust;
		pthread_cond_broadcast(&tb->cond);
		tm = now;
		pthread_mutex_unlock(&tb->mutex);

	}

	return NULL;
}
