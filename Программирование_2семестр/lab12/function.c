#include <stdio.h>
#include <time.h>



void printTableFooter22() {
    printf(" ----- ------------- -------------------------- \n");
}

void printTableHeader22() {
    printf(" ------- ----------------------------- \n");
    printf("|  N    |                             |\n");
    printf("|------- -----------------------------|\n");
    printf("|       | Insert | Buble   | Shaker   |\n");
    printf(" ------- ------------------------------ \n");
}

void printTableRow22(int n,  float orig_dec, float orig_rand, float orig_inc) {
    printf("| %-3d   | %-3f  |%-3f   |%-3f    |\n", n, orig_dec, orig_rand, orig_inc);
}



void sort() {
    printf("Hello my dream live");   
}
double timer(void (*sortFunc)(int *, int), int *arr, int n) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}


void InsertionSort(int arr[], int n) {
    int C = 0;
    int M = 0; 
    // int T = 0; 
    for (int i = 1; i < n; i++) {
        int t = arr[i]; 
        M++;
        int j = i - 1;

        while (j >= 0) {
            C++; 
            if (arr[j] > t) {
                arr[j + 1] = arr[j]; 
                M++; 
                j--;
            } else {
                break; 
            }
        }
        arr[j + 1] = t; 
        M++; 
    }

    // T = C + M;
    // return T;
}


void ShakerSort(int A[], int n) {
    int C = 0; 
    int M = 0;
    // int T=0;
    int L = 0; 
    int R = n - 1; 
    int k = n; 

    while (L < R) {
        k = R;
        for (int j = R; j > L; j--) {
            C++;
            if (A[j] < A[j - 1]) {
                M+=3;
                int temp = A[j];
                A[j] = A[j - 1];
                A[j - 1] = temp;
                k = j; 
            }
        }
        L = k; 

        k = L;
        for (int j = L; j < R; j++) {
            C++;
            if (A[j] > A[j + 1]) {
                M+=3;
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
                k = j; 
            }
        }
        R = k;     
    }
    // T = C + M;
    // return T;
}


void BubleSort(int A[], int n){
    int C=0;
    int M=0;
    // int T=0;
    int temp=0;
    for(int i = 0; i < n-1 ; i++){
        for(int j = 0; j < n-1-i; j++){
            C++;
            if(A[j] > A[j+1]){
                M+=3;
                temp = A[j];
                A[j] = A[j+1];
                A[j+1] = temp;
            }
        }
    }
    // T=M+C;

    // return T;
}

