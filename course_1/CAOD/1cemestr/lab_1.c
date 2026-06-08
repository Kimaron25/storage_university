#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*--------------------------------------------------------------------------------------------------------*/
/*                                            ДОПОЛНЕНИЯ К ФУНКЦИЯМИ */

typedef int (*SortFunction)(int *, int);

/*--------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------------------*/
/*                                  ЧАСТЬ ВМЕСТЕ С ОСТАЛЬНЫМИ ФУНКЦИЯМИ */

void FillInc(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = i + 1;
  }
}

void PrintMath(int A[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", A[i]);
  }
  printf("\n");
}

void FillDec(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = n - i;
  }
}

void FillRand(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = rand();
  }
}

int CheckSum(int A[], int n) {
  int Sum = 0;
  for (int i = 0; i < n; i++) {
    Sum += A[i];
  }
  return Sum;
}

int Count_Sort(const int *A, int n, SortFunction sort) {
  int *copy_array = (int *)malloc(n * sizeof(int));
  memcpy(copy_array, A, n * sizeof(int));
  int count = sort(copy_array, n);
  free(copy_array);
  return count;
}
/*--------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------------------*/
/*                                  ЧАСТЬ ВМЕСТЕ С СОРТИРОВКАМИ */

int RunNumber(int *A, int n) {
  int Serie = 1;
  int c;
  for (int i = 0; i < n; i++) {
    c = A[i];
    if (c > A[i + 1]) {
      Serie += 1;
    }
  }
  return Serie;
}

int sr_length(int n, int Serie) {
  int sr_len = n / Serie;
  return sr_len;
}

int BeSelectSort(int *A, int n) {
  int min, C = 0, M = 0, T = 0;
  for (int i = 0; i < n - 1; i++) {
    min = i;
    for (int j = i + 1; j < n; j++) {
      C++;
      if (A[j] < A[min]) {
        min = j;
      }
    }

    if (min != i) {
      int temp = A[i];
      A[i] = A[min];
      A[min] = temp;
      M += 3;
    }
  }
  T = C + M;
  return T;
}

int SelectSort(int *A, int n) {
  int min, C = 0, M = 0, T = 0, temp = 0;
  for (int i = 0; i < n - 1; i++) {
    min = i;
    for (int j = i + 1; j < n; j++) {
      if (A[j] < A[min]) {
        min = j;
      }
      C++;
    }

    temp = A[i];
    A[i] = A[min];
    A[min] = temp;
    M += 3;
  }
  return T = C + M;
}

int BubleSort(int *A, int n) {
  int C = 0, M = 0, T = 0, temp = 0;
  for (int i = 0; i < n - i; i++) {
    for (int j = 0; j < n - 1 - i; j++) {
      C++;
      if (A[j] > A[j + 1]) {
        M += 3;
        temp = A[j];
        A[j] = A[j + 1];
        A[j + 1] = temp;
      }
    }
  }
  return T = M + C;
}
/*--------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------*/

// clang-format off
/*--------------------------------------------------------------------------------------------------------*/
/*                                  ЧАСТЬ ВМЕСТЕ С ТАБЛИЦАМИ                                              */
void printTableHeader_Sel() {
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
    printf("|  N  |     M+C     |       Исходный M+C       |  Улучшенный Mфакт+Cфакт    |\n");
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
    printf("|     |     теор    | Убыв. |Случ. |Возр.      | Убыв.| Случ. | Возр.       |\n");
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
}

void printTableRow_Sel(int n, int theoretical, int orig_dec, int orig_rand, int orig_inc, int improved_dec, int improved_rand, int improved_inc) {
    printf("| %-3d |%-12d | %-6d %-6d %-6d     | %-6d %-6d %-6d       |\n", 
           n, theoretical, orig_dec, orig_rand, orig_inc, improved_dec, improved_rand, improved_inc);
}

void printTableFooter_Sel() {
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
}





void printTableHeader_Bubl() {
    printf(" ----- ------------- -------------------------- \n");
    printf("|  N  |     M+C     |       Исходный M+C       |\n");
    printf("|----- ------------- --------------------------|\n");
    printf("|     |     теор    | Убыв. | Случ. | Возр.    |\n");
    printf(" ----- ------------- -------------------------- \n");
}

void printTableRow_Bubl(int n, int theoretical, int orig_dec, int orig_rand, int orig_inc) {
    printf("| %-3d |%-12d | %-6d|%-6d |%-6d    |\n", 
           n, theoretical, orig_dec, orig_rand, orig_inc);
}

void printTableFooter_Bubl() {
    printf(" ----- ------------- -------------------------- \n");
}




/*--------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------*/
// clang-format on

/*--------------------------------------------------------------------------------------------------------*/
/*/                                  ЧАСТЬ ВМЕСТЕ С ЛАБОРАТОРНЫМИ РАБОТАМИ /*/

void lab_1() {
  int *A = (int *)malloc(10 * (sizeof(int)));
  FillInc(A, 10);
  printf(
      "\t\t ----------------ЛАБОРАТОРНАЯ РАБОТА #1 -----------------------"
      "\n| ВОЗРАСТАЮЩИЙ МАССИВ |"
      "\nКоличество серий : %d"
      "\nСумма элементов : %d",
      RunNumber(A, 10), CheckSum(A, 10));

  FillDec(A, 10);
  printf(
      "\n\n"
      "| УБЫВАЮЩИЙ МАССИВ |"
      "\nКоличество серий : %d"
      "\nСумма элементов : %d",
      RunNumber(A, 10), CheckSum(A, 10));

  FillRand(A, 10);
  printf(
      "\n\n"
      "| РАНДОМНЫЙ МАССИВ |"
      "\nКоличество серий : %d"
      "\nСреднее количество серий : %d"
      "\nСумма элементов : %d"
      "\n\n",
      RunNumber(A, 10), sr_length(10, RunNumber(A, 10)), CheckSum(A, 10));
  free(A);
}

void lab_2() {
  printf(
      "\t\t ----------------ЛАБОРАТОРНАЯ РАБОТА #2 -----------------------"
      "\n\n");
  int *A1 = (int *)malloc(10 * sizeof(int));
  FillDec(A1, 10);
  int *A2 = (int *)malloc(10 * sizeof(int));
  FillRand(A2, 10);
  int *A3 = (int *)malloc(10 * sizeof(int));
  FillInc(A3, 10);

  int *B1 = (int *)malloc(100 * sizeof(int));
  FillDec(B1, 100);
  int *B2 = (int *)malloc(100 * sizeof(int));
  FillRand(B2, 100);
  int *B3 = (int *)malloc(100 * sizeof(int));
  FillInc(B3, 100);
  printTableHeader_Sel();
  printTableRow_Sel(
      10, 72, Count_Sort(A1, 10, SelectSort), Count_Sort(A2, 10, SelectSort),
      Count_Sort(A3, 10, SelectSort), Count_Sort(A1, 10, BeSelectSort),
      Count_Sort(A2, 10, BeSelectSort), Count_Sort(A3, 10, BeSelectSort));
  printTableRow_Sel(
      100, 5247, Count_Sort(B1, 100, SelectSort),
      Count_Sort(B2, 100, SelectSort), Count_Sort(B3, 100, SelectSort),
      Count_Sort(B1, 100, BeSelectSort), Count_Sort(B2, 100, BeSelectSort),
      Count_Sort(B3, 100, BeSelectSort));
  printTableFooter_Sel();
  printf("\n\n");
  free(A1);
  free(A2);
  free(A3);
  free(B1);
  free(B2);
  free(B3);
}

void lab_3() {
  printf(
      "\t\t ----------------ЛАБОРАТОРНАЯ РАБОТА #3 -----------------------"
      "\n\n");
}

for (int i = 100; i <= 500; i += 100) {
  int *A = (int *)malloc(i * sizeof(int));
  int *B = (int *)malloc(i * sizeof(int));
  int *C = (int *)malloc(i * sizeof(int));
}
/*--------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------*/

int main() {
  srand(time(NULL));
  lab_1();
  lab_2();
  return 0;
}