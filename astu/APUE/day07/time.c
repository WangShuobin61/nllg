/*************************************************************************
        > File Name: time.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月11日 星期二 14时36分44秒
 ************************************************************************/
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define FILE_PATH "/tmp/out"

int main() {
    // 打开文件，使用 "w" 模式，该模式会覆盖原有内容
    FILE *file = fopen(FILE_PATH, "w");
    if (file == NULL) {
        perror("无法打开文件");
        return 1;
    }

    while (1) {
        // 获取当前时间
        time_t rawtime;
        struct tm * timeinfo;
        time(&rawtime);
        timeinfo = localtime(&rawtime);

        // 格式化时间
        char time_str[20];
        strftime(time_str, sizeof(time_str), "%Y/%m/%d %H:%M:%S", timeinfo);

        // 将文件指针移动到文件开头
        rewind(file);

        // 将格式化后的时间写入文件
        fprintf(file, "%s\n", time_str);

        // 刷新缓冲区，确保数据写入文件
        fflush(file);
        
        printf("%s\n",time_str);

        // 暂停 1 秒钟
        sleep(1);
    }

    // 关闭文件
    fclose(file);
    return 0;
}
