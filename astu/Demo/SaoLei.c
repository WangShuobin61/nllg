/*************************************************************************
        > File Name: SaoLei.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 20时21分01秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 9
#define COLS 9
#define MINES 10

// 函数声明
void initBoard(char board[ROWS][COLS], char hiddenBoard[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
void plantMines(char hiddenBoard[ROWS][COLS]);
int countAdjacentMines(char hiddenBoard[ROWS][COLS], int row, int col);
bool isValid(int row, int col);
bool playGame(char board[ROWS][COLS], char hiddenBoard[ROWS][COLS]);


int main() {
    char board[ROWS][COLS];
    char hiddenBoard[ROWS][COLS];
    bool gameOver = false;

    srand(time(NULL));  // 初始化随机数种子
    initBoard(board, hiddenBoard);  // 初始化游戏板和隐藏板
    plantMines(hiddenBoard);  // 布雷

    while (!gameOver) {
        printBoard(board);  // 打印游戏板
        gameOver = playGame(board, hiddenBoard);  // 进行游戏
    }

    return 0;
}

// 初始化游戏板和隐藏板
void initBoard(char board[ROWS][COLS], char hiddenBoard[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '-';  // 游戏板初始状态
            hiddenBoard[i][j] = '0';  // 隐藏板初始状态
        }
    }
}

// 打印游戏板
void printBoard(char board[ROWS][COLS]) {
    printf("  ");
    for (int i = 0; i < COLS; i++) {
        printf("%d ", i);  // 打印列号
    }
    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%d ", i);  // 打印行号
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);  // 打印游戏板内容
        }
        printf("\n");
    }
}

// 布雷
void plantMines(char hiddenBoard[ROWS][COLS]) {
    int minesPlanted = 0;
    while (minesPlanted < MINES) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (hiddenBoard[row][col] == '0') {
            hiddenBoard[row][col] = '*';  // 放置地雷
            minesPlanted++;
        }
    }
}

// 计算相邻地雷数量
int countAdjacentMines(char hiddenBoard[ROWS][COLS], int row, int col) {
    int count = 0;
    int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    for (int i = 0; i < 8; i++) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        if (isValid(newRow, newCol) && hiddenBoard[newRow][newCol] == '*') {
            count++;
        }
    }
    return count;
}

// 检查位置是否合法
bool isValid(int row, int col) {
    return (row >= 0 && row < ROWS && col >= 0 && col < COLS);
}

// 进行游戏
bool playGame(char board[ROWS][COLS], char hiddenBoard[ROWS][COLS]) {
    int row, col;
    printf("请输入行和列 (以空格分隔): ");
    if (scanf("%d %d", &row, &col)!= 2 ||!isValid(row, col)) {
        printf("输入不合法，请重新输入。\n");
        while (getchar()!= '\n');  // 清除输入缓冲区
        return false;
    }
    if (hiddenBoard[row][col] == '*') {
        printBoard(hiddenBoard);  // 踩到地雷，游戏结束
        printf("游戏结束，你踩到地雷了！\n");
        return true;
    } else {
        int minesCount = countAdjacentMines(hiddenBoard, row, col);
        board[row][col] = (minesCount == 0)? ' ' : (minesCount + '0');  // 显示数字或空格
        return false;
    }
}

