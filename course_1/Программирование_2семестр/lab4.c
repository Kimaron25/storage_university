// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// void clear( int**A ,int i){
//     for(int j =0;j<i;j++ ){
//         free(A[i]);
//     }
//     free(A);
// }

// int main() {
//     int i=0;
//     int o=0;
//     int l=0;
//     int m, n = 5;
//     printf("Введите количество строк (m): ");
//     scanf("%d", &m);

//     int **B = (int **)malloc(m * sizeof(int *));
//     if(B==NULL){
//         printf("Ошибка");
//     return 1;
//     }
//     for (int i = 0; i < m; i++) {
//         B[i] = (int *)malloc(n * sizeof(int));
//         if(B[i]==NULL){
//             printf("Ошибка");
//             clear(B,i);
//             return 1;
//         }
//     }



//     srand(time(NULL));


//     printf("Матрица B:\n");
//     for (int i = 0; i < m; i++) {
//         for (int j = 0; j < n; j++) {
//             B[i][j] = rand() % 100; 
//             printf("%d ", B[i][j]);
//         }
//         printf("\n");
//     }

//     int maxElement = B[0][0];
//     int maxRow = 0, maxCol = 0;

//     for (int i = 0; i < m; i++) {
//         for (int j = 0; j < n; j++) {
//             if (B[i][j] > maxElement) {
//                 maxElement = B[i][j];
//                 maxRow = i;
//                 maxCol = j;
//             }
//         }
//     }

//     printf("Максимальный элемент: %d (строка %d, столбец %d)\n", maxElement, maxRow, maxCol);

 
//     int **C = (int **)malloc((m - 1) * sizeof(int *));
//     if(C==NULL){
//         printf("Ошибка");
//         return 1;
//     }
//     for (int i = 0; i < m - 1; i++) {
//         C[i] = (int *)malloc((n - 1) * sizeof(int));
//         if(C[i]==NULL){
//         printf("Ошибка");
//         clear(C,i);
//         return 1;
//         }
//     }


//     for (int i = 0, new_i = 0; i < m; i++) {
//         if (i == maxRow) continue;
//         for (int j = 0, new_j = 0; j < n; j++) {
//             if (j == maxCol) continue;
//             C[new_i][new_j] = B[i][j];
//             new_j++;
//         }
//         new_i++;
//     }

//     printf("Матрица C:\n");
//     for (int i = 0; i < m - 1; i++) {
//         for (int j = 0; j < n - 1; j++) {
//             printf("%d ", C[i][j]);
//         }
//         printf("\n");
//     }

//     for (int i = 0; i < m; i++) {
//         free(B[i]);
//     }
//     free(B);

//     for (int i = 0; i < m - 1; i++) {
//         free(C[i]);
//     }
//     free(C);

//     return 0;
// }



#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void clear( int**A ,int i){
    for(int j =0;j<i;j++ ){
        free(A[i]);
    }
    free(A);
}

int main() {
    int m, n;

    printf("Введите количество строк (m): ");
    scanf("%d", &m);
    printf("Введите количество столбцов (n): ");
    scanf("%d", &n);

    int **A = (int **)malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) {
        A[i] = (int *)malloc(n * sizeof(int));
        if(A==NULL){
        printf("Ошибка");
        return 1;
        clear(A,i);
        }
    }

    srand(time(NULL));

    printf("Массив A:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 10; 
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }

    int **D = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        D[i] = (int *)malloc((n + 1) * sizeof(int));
        if(A==NULL){
            printf("Ошибка");
            clear(A,i);
            return 1;
        }
    }

    int sumRow, sumCol, totalSum = 0;

    for (int i = 0; i < m; i++) {
        sumRow = 0; 
        for (int j = 0; j < n; j++) {
            D[i][j] = A[i][j]; 
            sumRow += A[i][j]; 
            totalSum += A[i][j]; 
        }
        D[i][n] = sumRow; 
    }

    for (int j = 0; j < n; j++) {
        sumCol = 0; 
        for (int i = 0; i < m; i++) {
            sumCol += A[i][j]; 
        }
        D[m][j] = sumCol; 
    }

    D[m][n] = totalSum; 

    printf("\nМассив D:\n");
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            printf("%d ", D[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < m; i++) {
        free(A[i]);
    }
    free(A);

    for (int i = 0; i <= m; i++) {
        free(D[i]);
    }
    free(D);

    return 0;
}


