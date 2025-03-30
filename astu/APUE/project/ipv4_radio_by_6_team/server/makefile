LDFLAGS += -pthread
LIBS    = -lavformat -lavcodec -lavutil

all:server

server: mlib.c thr_job.c thr_pool.c main.c
	gcc -o $@ $^ $(LDFLAGS) $(LIBS)

