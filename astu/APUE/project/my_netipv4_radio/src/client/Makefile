CFLAGS += -I../include/ -Wall # 指定头文件寻找路径
all:client # 目标文件
client:client.o # 依赖文件
	gcc $^ -o $@ $(CFLAGS) # $@--目标文件，$^--所有的依赖文件
clean: # 清除目标文件
	rm -rf *.o client # 删除所有的.o文件和client文件