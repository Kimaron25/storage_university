// #include <stdio.h>
#include <stdlib.h>
#include <time.h>

void zeroBetweenMin(int *arr, int size) {
    int firstMinIndex = -1;
    int secondMinIndex = -1;

    for (int i = 0; i < size; i++) {
        if (firstMinIndex == -1 || arr[i] < arr[firstMinIndex]) {
            secondMinIndex = firstMinIndex;
            firstMinIndex = i;
        } else if (secondMinIndex == -1 || (arr[i] < arr[secondMinIndex] && i != firstMinIndex)) {
            secondMinIndex = i;
        }
    }

    if (firstMinIndex != -1 && secondMinIndex != -1) {
        int start = firstMinIndex < secondMinIndex ? firstMinIndex : secondMinIndex;
        int end = firstMinIndex > secondMinIndex ? firstMinIndex : secondMinIndex;          

        for (int i = start + 1; i < end; i++) {
            arr[i] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    int a[10];

    printf("Исходный массив:\n");
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 10 + 1;
        printf("%d ", a[i]);
    }
    printf("\n");

    zeroBetweenMin(a, n);

    printf("Массив после обработки:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");

    return 0;
}




// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// #define MAX_ROWS 5 
// #define MAX_COLS 10 

// void calculateRowSums(int **array, int rows) {
//     for (int i = 0; i < rows; i++) {    
//         int sum = 0;
//         int cols = array[i][0]; 
//         for (int j = 1; j <= cols; j++) {
//             sum += array[i][j];
//         }
//         printf("Сумма элементов строки %d: %d\n", i + 1, sum);
//     }
// }

// int main() {
//     srand(time(NULL));
    
//     int **array = malloc(MAX_ROWS * sizeof(int*));
//     if (array == NULL) {
//         printf("Ошибка выделения памяти!\n");
//         return 1;
//     }

//     int rows = rand() % MAX_ROWS + 1; 

//     for (int i = 0; i < rows; i++) {
//         int cols = rand() % (MAX_COLS - 1) + 2; 
//         array[i] = malloc((cols + 1) * sizeof(int)); 
//         if (array[i] == NULL) {
//             printf("Ошибка выделения памяти!\n");
//             return 1;
//         }
//         array[i][0] = cols; 

//         for (int j = 1; j <= cols; j++) {
//             array[i][j] = rand() % 10 + 1; 
//         }
//     }

//     printf("Двумерный массив:\n");
//     for (int i = 0; i < rows; i++) {
//         int cols = array[i][0];
//         printf("[Строка %d, столбцов: %d] ", i + 1, cols); 
//         for (int j = 1; j <= cols; j++) {
//             printf("%d ", array[i][j]);
//         }
//         printf("\n");
//     }
//     calculateRowSums(array, rows);

//     for (int i = 0; i < rows; i++) {
//         if (array[i] != NULL) {
//             free(array[i]);
//         }
//     }
//     free(array);

//     return 0;
// }




// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// void sortDec(int *array, int size) {
//     for (int i = 0; i < size - 1; i++) {
//         for (int j = 0; j < size - i - 1; j++) {
//             if (array[j] < array[j + 1]) {
//                 int temp = array[j];
//                 array[j] = array[j + 1];
//                 array[j + 1] = temp;
//             }
//         }
//     }
// }

// int linearSearch(int *array, int size, int target, int *iterations) {
//     *iterations = 0; 
//     for (int i = 0; i < size; i++) {
//         (*iterations)++;
//         if (array[i] == target) {
//             return i; 
//         }
//     }
//     return -1; 
// }

// int binarySearch(int *array, int size, int target, int *iterations) {
//     int left = 0;
//     int right = size - 1;
//     *iterations = 0; 

//     while (left <= right) {
//         (*iterations)++;
//         int mid = left + (right - left) / 2;

//         if (array[mid] == target) {
//             return mid; 
//         }
//         if (array[mid] < target) {
//             right = mid - 1; 
//         } else {
//             left = mid + 1;
//         }
//     }
//     return -1;
// }

// int main() {
//     srand(time(NULL));

//     int N1 = 100;
//     int N2 = 1000;

//     int *array1 = malloc(N1 * sizeof(int));
//     for (int i = 0; i < N1; i++) {
//         array1[i] = rand() % 100; 
//     }

//     int *array2 = malloc(N2 * sizeof(int));
//     for (int i = 0; i < N2; i++) {
//         array2[i] = rand() % 1000; 
//     }

//     sortDec(array1, N1);
//     sortDec(array2, N2);

//     int target1 = array1[rand() % N1];
//     int iterationsLinear1, iterationsBinary1;

//     int indexLinear1 = linearSearch(array1, N1, target1, &iterationsLinear1);
//     int indexBinary1 = binarySearch(array1, N1, target1, &iterationsBinary1);

//     printf("Поиск элемента %d в первом массиве:\n", target1);
//     printf("Линейный поиск: индекс = %d, итерации = %d\n", indexLinear1, iterationsLinear1);
//     printf("Бинарный поиск: индекс = %d, итерации = %d\n", indexBinary1, iterationsBinary1);

//     int target2 = array2[rand() % N2]; 
//     int iterationsLinear2, iterationsBinary2;

//     int indexLinear2 = linearSearch(array2, N2, target2, &iterationsLinear2);
//     int indexBinary2 = binarySearch(array2, N2, target2, &iterationsBinary2);

//     printf("\nПоиск элемента %d во втором массиве:\n", target2);
//     printf("Линейный поиск: индекс = %d, итерации = %d\n", indexLinear2, iterationsLinear2);
//     printf("Бинарный поиск: индекс = %d, итерации = %d\n", indexBinary2, iterationsBinary2);

//     free(array1);
//     free(array2);

//     return 0;
// }
