#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXSIZE 1000   // 最大非零元素个数

typedef struct {
    int row;    // 行下标（从1开始）
    int col;    // 列下标（从1开始）
    int value;  
} Triple;

typedef struct {
    Triple data[MAXSIZE]; 
    int rows;              // 矩阵总行数
    int cols;              // 矩阵总列数
    int num;               // 非零元素个数
} TSMatrix;

// 初始化稀疏矩阵
bool InitMatrix(TSMatrix *M, int rows, int cols) {
    M->rows = rows;
    M->cols = cols;
    M->num = 0;
    return true;
}

// 添加元素
bool AddElement(TSMatrix *M, int row, int col, int value) {
    if (M->num >= MAXSIZE) {
        printf("三元组表已满！\n");
        return false;
    }
    if (row < 1 || row > M->rows || col < 1 || col > M->cols) {
        printf("下标越界！\n");
        return false;
    }
    // 假设按行优先顺序添加
    M->data[M->num].row = row;
    M->data[M->num].col = col;
    M->data[M->num].value = value;
    M->num++;
    return true;
}

// 打印稀疏矩阵
void PrintMatrix(const TSMatrix *M) {
    int i, j, k = 0;
    printf("稀疏矩阵 (%dx%d, 非零元%d个)：\n", M->rows, M->cols, M->num);
    for (i = 1; i <= M->rows; i++) {
        for (j = 1; j <= M->cols; j++) {
            if (k < M->num && M->data[k].row == i && M->data[k].col == j) {
                printf("%4d", M->data[k].value);
                k++;
            } else {
                printf("%4d", 0);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// 打印三元表
void PrintTriples(const TSMatrix *M) {
    printf("三元组表 (行 列 值):\n");
    for (int i = 0; i < M->num; i++) {
        printf("(%d, %d, %d)\n", M->data[i].row, M->data[i].col, M->data[i].value);
    }
    printf("\n");
}

// 稀疏矩阵转置 “按需点菜”
bool SimpleTranspose(const TSMatrix *M, TSMatrix *T) {
    T->rows = M->cols;
    T->cols = M->rows;
    T->num  = M->num;
    if (T->num == 0) return true; 

    int k = 0;   // 转置表 T 的当前写入位置
    for (int col = 1; col <= M->cols; col++) {
        for (int i = 0; i < M->num; i++) {
            if (M->data[i].col == col) {
                T->data[k].row   = M->data[i].col;
                T->data[k].col   = M->data[i].row;
                T->data[k].value = M->data[i].value;
                k++;
            }
        }
    }
    return true;
}

// 稀疏矩阵转置 “按位就坐”
bool FastTranspose(const TSMatrix *M, TSMatrix *T) {
    int col, i;
    int *colCount, *colPosition;

    T->rows = M->cols;
    T->cols = M->rows;
    T->num  = M->num;

    if (T->num == 0) return true; 

    // 辅助数组
    colCount    = (int *)calloc(M->cols + 1, sizeof(int));
    colPosition = (int *)malloc((M->cols + 1) * sizeof(int));
    if (!colCount || !colPosition) {
        printf("内存分配失败！\n");
        return false;
    }

    // 统计原矩阵每一列的非零元个数
    for (i = 0; i < M->num; i++) {
        col = M->data[i].col;
        colCount[col]++;
    }

    // 计算每一列第一个非零元在转置表中的起始位置
    colPosition[1] = 0;
    for (col = 2; col <= M->cols; col++) {
        colPosition[col] = colPosition[col - 1] + colCount[col - 1];
    }

    // 扫描原三元组，直接放入对应座位
    for (i = 0; i < M->num; i++) {
        col = M->data[i].col;               
        int pos = colPosition[col];         

        T->data[pos].row   = M->data[i].col;
        T->data[pos].col   = M->data[i].row;
        T->data[pos].value = M->data[i].value;

        colPosition[col]++;
    }

    free(colCount);
    free(colPosition);
    return true;
}

// 稀疏矩阵加法
bool AddMatrix(const TSMatrix *A, const TSMatrix *B, TSMatrix *C) {
    if (A->rows != B->rows || A->cols != B->cols) {
        printf("矩阵大小不匹配，无法相加！\n");
        return false;
    }
    C->rows = A->rows;
    C->cols = A->cols;
    C->num = 0;

    int i = 0, j = 0;
    while (i < A->num && j < B->num) {
        int rowA = A->data[i].row, colA = A->data[i].col;
        int rowB = B->data[j].row, colB = B->data[j].col;

        // 按行优先顺序比较位置
        if (rowA < rowB || (rowA == rowB && colA < colB)) {
            // A的当前位置较小，复制A的元素
            C->data[C->num++] = A->data[i++];
        } else if (rowA > rowB || (rowA == rowB && colA > colB)) {
            // B的当前位置较小，复制B的元素
            C->data[C->num++] = B->data[j++];
        } else {
            // 位置相同，值相加
            int sum = A->data[i].value + B->data[j].value;
            if (sum != 0) {
                C->data[C->num].row = rowA;
                C->data[C->num].col = colA;
                C->data[C->num].value = sum;
                C->num++;
            }
            i++;
            j++;
        }
    }

    // 复制A中剩余元素
    while (i < A->num) {
        C->data[C->num++] = A->data[i++];
    }
    // 复制B中剩余元素
    while (j < B->num) {
        C->data[C->num++] = B->data[j++];
    }

    return true;
}

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main(){
    system("chcp 65001");
    clear_screen();
    TSMatrix A, T;
    InitMatrix(&A, 4, 4);
    AddElement(&A, 1, 2, 3);
    AddElement(&A, 1, 4, 5);
    AddElement(&A, 2, 1, 1);
    AddElement(&A, 3, 3, 7);
    AddElement(&A, 4, 1, 2);
    AddElement(&A, 4, 4, 9);

    printf("原始矩阵A：\n");
    PrintMatrix(&A);
    PrintTriples(&A);
    
    // SimpleTranspose(&A, &T);
    // PrintMatrix(&T);
    // PrintTriples(&T);

    // FastTranspose(&A, &T);
    // PrintMatrix(&T);
    // PrintTriples(&T);
   
    TSMatrix B,C;
    InitMatrix(&B, 4, 4);
    AddElement(&B, 1, 2, -3);
    AddElement(&B, 2, 2, 6);
    AddElement(&B, 2, 3, 4);
    AddElement(&B, 4, 4, -9);

    printf("矩阵B：\n");
    PrintMatrix(&B);

    AddMatrix(&A, &B, &C);
    printf("A + B = C：\n");
    PrintMatrix(&C);
    PrintTriples(&C);

    return 0;
}
