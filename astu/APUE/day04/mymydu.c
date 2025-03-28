#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>

#define BUFSIZE	256

/*
	./a.out filepath
   	打印filepath所占磁盘空间大小
	filepath是目录文件，需要统计总大小
		目录本身大小一般4k，目录存储文件结构
		累加目录下每一个文件所占磁盘大小
			目录打开
				目录中还有目录？
	filepath是非目录,stat的结构体st_blocks(512bytes)	
 */
long mydu(const char *path);

int main(int argc, char *argv[])
{
	if(argc != 2)
	{
		printf("Usage: %s filepath\n", argv[0]);
		return 1;
	}

	long size = mydu(argv[1]);
	printf("%s size: %ld\n", argv[1], size);

	return 0;
}
static long __blocks(const char *path)
{
    struct stat res;
    long sum;
    DIR *dp = NULL;
    struct dirent *entry = NULL;
    char buf[BUFSIZE] = {0};

    if(-1 == lstat(path, &res)){
        printf("lstat error: %s\n", strerror(errno));
        return -1;
    }
    if(!S_ISDIR(res.st_mode))
        return res.st_blocks;
    sum = res.st_blocks;

    dp = opendir(path);
    if(NULL == dp){
        printf("opendir error: %s\n", strerror(errno));
        return -1;
    }
    while(1){
        errno = 0;
        entry = readdir(dp);
        if(NULL == entry){
            if(errno != 0){
                printf("readdir error: %s\n", strerror(errno));
                return -1;
            }
            break;

        }
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
			continue;
		memset(buf, '\0', BUFSIZE);
		strcpy(buf, path);
		strcat(buf, "/");
		strcat(buf, entry->d_name);
		sum += __blocks(buf);
    }
    closedir(dp);
    return sum;
}
long mydu(const char *path)
{
    long size = __blocks(path)/2;
    return size;
}
