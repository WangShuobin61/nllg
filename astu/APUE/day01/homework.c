/*************************************************************************
        > File Name: homework.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月03日 星期一 19时28分05秒
 ***********************************************************************/
#include <stdio.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    // 检查命令行参数是否正确
    if (argc != 3) {
        fprintf(stderr, "用法: %s <输入文件> <输出文件>\n", argv[0]);
        return 1;
    }

    // 打开输入文件
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("无法打开输入文件");
        return 1;
    }

    // 打开输出文件
    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("无法打开输出文件");
        fclose(input_file);
        return 1;
    }

    int c;
    // 逐个字符读取输入文件
    while ((c = fgetc(input_file)) != EOF) {
        if (isupper(c)) {
            // 如果是大写字母，转换为小写字母
            c = tolower(c);
        } else if (islower(c)) {
            // 如果是小写字母，转换为大写字母
            c = toupper(c);
        }
        // 将转换后的字符写入输出文件
        fputc(c, output_file);
    }

    // 关闭输入文件
    if (fclose(input_file) != 0) {
        perror("无法关闭输入文件");
        fclose(output_file);
        return 1;
    }

    // 关闭输出文件
    if (fclose(output_file) != 0) {
        perror("无法关闭输出文件");
        return 1;
    }

    printf("文件转换成功完成。\n");
    return 0;
}
