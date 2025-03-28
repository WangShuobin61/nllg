#include <stdio.h>
#include <stdlib.h>

// 定义棋盘的大小
#define SIZE 3

// 函数声明
void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
int playerMove(char board[SIZE][SIZE]);
int computerMove(char board[SIZE][SIZE]);


int main() {
    char board[SIZE][SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    int currentPlayer = 1;  // 1 表示玩家，-1 表示电脑
    int result = 0;  // 0 表示游戏继续，1 表示玩家获胜，-1 表示电脑获胜，2 表示平局

    // 游戏循环，直到有玩家获胜或者平局
    while (result == 0) {
        printBoard(board);
        if (currentPlayer == 1) {
            // 玩家回合
            if (playerMove(board) == 0) {
                printf("Invalid move, try again.\n");
                continue;
            }
        } else {
            // 电脑回合
            computerMove(board);
        }
        result = checkWin(board);
        if (result == 0 && isBoardFull(board)) {
            result = 2;  // 平局
        }
        currentPlayer = -currentPlayer;  // 切换玩家
    }

    printBoard(board);
    if (result == 1) {
        printf("Player wins!\n");
    } else if (result == -1) {
        printf("Computer wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

// 打印棋盘
void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int k = 0; k < SIZE * 4 - 1; k++) {
                printf("-");
            }
            printf("\n");
        }
    }
}

// 检查是否有玩家获胜
int checkWin(char board[SIZE][SIZE]) {
    // 检查行
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0]!= ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return (board[i][0] == 'X')? 1 : -1;
        }
    }
    // 检查列
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j]!= ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return (board[0][j] == 'X')? 1 : -1;
        }
    }
    // 检查对角线
    if (board[0][0]!= ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return (board[0][0] == 'X')? 1 : -1;
    }
    if (board[0][2]!= ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return (board[0][2] == 'X')? 1 : -1;
    }
    return 0;
}

// 检查棋盘是否已满
int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

// 玩家移动
int playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("Enter row (0-%d) and column (0-%d): ", SIZE - 1, SIZE - 1);
    if (scanf("%d %d", &row, &col)!= 2 || row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col]!= ' ') {
        return 0;
    }
    board[row][col] = 'X';
    return 1;
}

// 电脑随机移动
int computerMove(char board[SIZE][SIZE]) {
    int row, col;
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (board[row][col]!= ' ');
    board[row][col] = 'O';
    return 1;
}/*************************************************************************
        > File Name: Tictactoe.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 19时50分51秒
 ************************************************************************/

