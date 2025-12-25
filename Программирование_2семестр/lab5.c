// #include <stdio.h>
// #include <stdlib.h>

// void createMatrixB(int* A, int m, int k) {
//     int rows = (m + k - 1) / k;

//     int** B = (int**)malloc(rows * sizeof(int*));
//     if (B == NULL) {
//         printf("Ошибка\n");
//         return;
//     }

//     for (int i = 0; i < rows; i++) {
//         B[i] = (int*)malloc(k * sizeof(int)); 
//         if (B[i] == NULL) {
//             printf("Ошибка\n");
//             for (int j = 0; j < i; j++) {
//                 free(B[j]);
//             }
//             free(B);
//             return;
//         }

//         for (int j = 0; j < k; j++) {
//             if (i * k + j < m) {
//                 B[i][j] = A[i * k + j]; 
//             } else {
//                 B[i][j] = 0;
//             }
//         }
//     }

//     printf("Matrix B:\n");
//     for (int i = 0; i < rows; i++) {
//         for (int j = 0; j < k; j++) {
//             printf("%d ", B[i][j]);
//         }
//         printf("\n");
//         free(B[i]); 
//     }
//     free(B); 
// }

// int main() {
//     int m, k;

//     printf("Введите элементы массива A (m): ");
//     scanf("%d", &m);
    
//     if (m <= 0) {
//         printf("Ошибка \n");
//         return 1;
//     }

//     int* A = (int*)malloc(m * sizeof(int));
//     if (A == NULL) {
//         printf("Не выделилась память\n");
//         return 1;
//     }

//     printf("Enter %d elements for array A:\n", m);
//     for (int i = 0; i < m; i++) {
//         scanf("%d", &A[i]);
//     }

//     printf("Введите значение k (k < m): ");
//     scanf("%d", &k);

//     if (k <= 0 || k >= m) {
//         printf("k не может быть больше чем m или меньше чем 0 \n");
//         free(A);
//         return 1;
//     }

//     createMatrixB(A, m, k);

//     free(A);

//     return 0;
// }


#include <stdio.h>
#include <stdlib.h>

int main() {
    int n = 9; 
    int** multiplicationTable;

    multiplicationTable = (int**)malloc(n * sizeof(int*));
    if (multiplicationTable == NULL) {
        printf("Ошибка\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        multiplicationTable[i] = (int*)malloc((i + 1) * sizeof(int)); 
        if (multiplicationTable[i] == NULL) {
            printf("Ошибка\n");
            for (int j = 0; j < i; j++) {
                free(multiplicationTable[j]);
            }
            free(multiplicationTable);
            return 1;
        }

        for (int j = 0; j <= i; j++) {
            multiplicationTable[i][j] =(i+1)* (j + 1);
        }
    }

    printf("Таблица умножения:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            printf("%2d  ", multiplicationTable[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        free(multiplicationTable[i]);
    }
    free(multiplicationTable); 

    return 0;
}
