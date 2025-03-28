#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pthread.h>

#include "thr_pool.h"

static void *worker_thread(void *arg);
static void *manager_thread(void *arg);
//初始化
int thread_pool_init(thrpool_t **mypool, int min_thr_num, int max_thr_num)
{
	*mypool = malloc(sizeof(thrpool_t));
	if(*mypool == NULL) return -1;

	(*mypool)->min_thr_num = min_thr_num;
	(*mypool)->max_thr_num = max_thr_num;
	(*mypool)->live_thr_num = min_thr_num;
	(*mypool)->busy_thr_num = 0;
	(*mypool)->shutdown = 0;
	(*mypool)->queue_size = 0;
	(*mypool)->task_queue = NULL;

	pthread_mutex_init(&(*mypool)->mut, NULL);
	pthread_cond_init(&(*mypool)->cond, NULL);
//	pthread_mutex_init(&(mypool)->busy_mut, NULL);

	(*mypool)->threads = malloc(sizeof(pthread_t) * max_thr_num);
	if((*mypool)->threads == NULL)  return -1;
	for(int i = 0; i < min_thr_num; i++){
		pthread_create(&(*mypool)->threads[i], NULL, worker_thread, *mypool);
	}

	pthread_create(&(*mypool)->manager, NULL, manager_thread, *mypool);


	return 0;


	

}

static void *worker_thread(void *arg) 
{
	thrpool_t *pool = (thrpool_t *)arg;
	while(1){
		pthread_mutex_lock(&pool->mut);

		//等待任务或者关闭信号
		while(pool->queue_size == 0 && !pool->shutdown){
			pthread_cond_wait(&pool->cond, &pool->mut);
		}

		if(pool->shutdown){
			pthread_mutex_unlock(&pool->mut);
			pthread_exit(NULL);
		}

		task_t *task = pool->task_queue;
		if(task){
			pool->task_queue = task->next;
			pool->queue_size--;
			pool->busy_thr_num++;
			pthread_mutex_unlock(&pool->mut);

			task->thr_task(task->arg);
	//		free(task->arg);
			free(task);

			pthread_mutex_lock(&pool->mut);
			pool->busy_thr_num--;
			pthread_mutex_unlock(&pool->mut);
		
		}
	}

	return NULL;

}

static void *manager_thread(void *arg) {
	thrpool_t *pool = (thrpool_t *)arg;
	while(!pool->shutdown) {
		sleep(3);

		pthread_mutex_lock(&pool->mut);
		int queue_size = pool->queue_size;
		int live_thr_num = pool->live_thr_num;
		pthread_mutex_unlock(&pool->mut);  //读取和写入都要加互斥量

//扩容策略
		if(pool->queue_size > pool->live_thr_num * 2) {
			pthread_mutex_lock(&pool->mut);
			if(pool->live_thr_num < pool->max_thr_num){
				for(int i = 0; i < pool->max_thr_num && live_thr_num < pool->max_thr_num; i++){
					if(pool->threads[i] == 0) {

						pthread_create(&pool -> threads[i], NULL, worker_thread, pool);
						pool->live_thr_num++;
					}
				}

				pthread_mutex_unlock(&pool->mut);
			}
//缩容策略
		}
		if(pool->busy_thr_num * 2 < pool->live_thr_num && pool->live_thr_num > pool->min_thr_num) {
			pthread_mutex_lock(&pool->mut);
			pool->wait_exit_thr_num = 2;
			pthread_mutex_unlock(&pool->mut);

//唤醒两个线程让它检查标志退出
			for(int i = 0; i < 2; i++) {
				pthread_cond_signal(&pool->cond);
			}
		}
	}
	return NULL;
}


//添加任务
int thread_pool_add_task(thrpool_t *mypool, const task_t *mytask)
{
	if(mypool->shutdown) return -1;

	task_t *new_task = malloc(sizeof(task_t));
	if(mytask == NULL)  return -1;
	new_task->thr_task = mytask->thr_task;
	new_task->arg = mytask->arg;
	new_task->next = NULL;

	pthread_mutex_lock(&mypool->mut);

	if(!mypool->task_queue) {
		mypool->task_queue = new_task;
	}else {
		task_t *task = mypool->task_queue;
		while(task->next) task = task->next;
		task->next = new_task;
	}

	mypool->queue_size++;
	pthread_mutex_unlock(&mypool->mut);

	pthread_cond_signal(&mypool->cond);
	return 0;

}


//销毁
void thread_pool_destroy(thrpool_t **mypool)
{
	if (!(*mypool)) return ;

	(*mypool)->shutdown = 1;
	pthread_join((*mypool)->manager, NULL);

	pthread_cond_broadcast(&(*mypool)->cond);
	for(int i = 0; i < (*mypool)->max_thr_num; i++){
		pthread_join((*mypool)->threads[i], NULL);
	}

	free((*mypool)->threads);
	(*mypool)->threads = NULL;

	task_t *task = (*mypool)->task_queue;
	while(task) {
		task_t *next = task->next;
		free(task);
		task = next;
	}

	pthread_mutex_destroy(&(*mypool)->mut);
	pthread_cond_destroy(&(*mypool)->cond);

	free(*mypool);
}
