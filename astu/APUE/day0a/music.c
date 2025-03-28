/*************************************************************************
        > 文件名: music.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月14日 星期五 11时24分06秒
 ************************************************************************/

 #include <stdio.h>
 #include <stdlib.h>
 #include <unistd.h>
 #include <sys/types.h>
 #include <sys/stat.h>
 #include <fcntl.h>
 #include <sys/wait.h>
 
 #define BUFSIZE 1024
 
 int main(int argc, char** argv) {
     if (argc < 2) {
         printf("请指定音乐文件\n");
         return -1;
     }
     pid_t pid;
     int pfd[2] = {};
     if (-1 == pipe(pfd)) {
         perror("pipe()");
         exit(1);
     }
     pid = fork();
     if (-1 == pid) {
         perror("fork()");
         exit(1);
     }
     if (0 == pid) {
         close(pfd[1]);
         if (dup2(pfd[0], 0) == -1) {
             perror("dup2()");
             return 1;
         }
         close(pfd[0]);
 
         execlp("mplayer", "mplayer", "-", NULL);
 
         perror("execlp");
         return 1;
     } else {
         char buf[BUFSIZE];
         ssize_t bytes_read;
         close(pfd[0]);
         // 修正：使用 argv[1] 来指定要打开的音乐文件
         int music_fd = open(argv[1], O_RDONLY);
         if (-1 == music_fd) {
             perror("open()");
             return 1;
         }
         while ((bytes_read = read(music_fd, buf, BUFSIZE)) > 0) {
             // 修正：将 ptf[1] 改为 pfd[1]
             if (write(pfd[1], buf, bytes_read) != bytes_read) {
                 perror("write()");
                 return 1;
             }
         }
         close(music_fd);
         // 修正：将 ptf[1] 改为 pfd[1]
         close(pfd[1]);
         wait(NULL);
     }
     return 0;
 }
 