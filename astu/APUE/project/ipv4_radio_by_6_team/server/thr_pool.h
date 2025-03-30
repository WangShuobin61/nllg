#ifndef __THR_POOL_H__
#define __THR_POOL_H__
typedef struct Task {
	void *(*thr_task)(void *);	//任务函数指针
	void *arg;		//函数参数
	struct Task *next;	//下一个任务
}task_t;

typedef struct ThreadPool {
	pthread_mutex_t mut;
	pthread_cond_t cond;

	pthread_t *threads;  //工作线程数组
	pthread_t manager;	//管理线程
	task_t *task_queue;

	int min_thr_num;
	int max_thr_num;
	int live_thr_num;
	int busy_thr_num;
	//pthread_mutex_t busy_mut;
	int wait_exit_thr_num;
	int queue_size;  //任务量
	int shutdown;   //关闭状态

}thrpool_t;

//初始化
int thread_pool_init(thrpool_t **mypool, int min_thr_num, int max_thr_num);


//添加任务
int thread_pool_add_task(thrpool_t *mypool, const task_t *mytask);


//销毁
void thread_pool_destroy(thrpool_t **mypool);

#endif
