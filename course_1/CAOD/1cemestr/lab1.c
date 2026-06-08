#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


#define SIZE 5

typedef struct {
    char surname[50];
    char name[50];
    char phone[20];
    char city[50];
} Contact;

typedef struct {
    Contact contacts[SIZE];
    int indexBySurname[SIZE];
    int indexByCity[SIZE];
} ContactBook;

void printContact8(const Contact* c) {
    printf("| %-10s   | %-10s       | %-12s | %-10s    |\n", c->surname, c->name, c->phone, c->city);
}

void printDirectory8(ContactBook* book) {
    printf("----------------------------------------------------\n");
    printf("| %-10s   |  %-10s  | %-15s       | %-10s    |\n", "Фамилия", "Имя", "Телефон", "Город");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < SIZE; i++) {
        printContact8(&book->contacts[i]);
    }
    printf("-----------------------------------------------------\n\n");
}

void printIndex8(int index[], int size) {
    printf("Индексный массив: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", index[i]);
    }
    printf("\n");
}

void printDirectoryByIndex8(ContactBook* book, int index[]) {
    printf("--------------------------------------------------------\n");
    printf("| Фамилия    | Имя       | Телефон      | Город         |\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < SIZE; i++) {
        printContact8(&book->contacts[index[i]]);
    }
    printf("--------------------------------------------------------\n");
}




int lessBySurname(const Contact* a, const Contact* b) {
    int cmp = strcmp(a->surname, b->surname);
    if (cmp < 0) return 1;
    else if (cmp > 0) return 0;
    else {
        return strcmp(a->phone, b->phone) < 0;
    }
}

int lessByCity(const Contact* a, const Contact* b) {
    int cmp = strcmp(a->city, b->city);
    if (cmp < 0) return 1;
    else if (cmp > 0) return 0;
    else {
        return strcmp(a->surname, b->surname) < 0;
    }
}


void sortIndexBySurname8(ContactBook* book) {
    for (int i = 1; i < SIZE; i++) {
        int key = book->indexBySurname[i];
        int j = i - 1;

        while (j >= 0 &&
               lessBySurname(&book->contacts[key],&book->contacts[book->indexBySurname[j]])) {
                book->indexBySurname[j + 1] = book->indexBySurname[j];
                j--;
        }

        book->indexBySurname[j + 1] = key;
    }
}



void sortIndexByCity8(ContactBook* book) {
    for (int i = 1; i < SIZE; i++) {
        int key = book->indexByCity[i];
        int j = i - 1;

        while (j >= 0 && lessByCity(&book->contacts[key],&book->contacts[book->indexByCity[j]])) {
            book->indexByCity[j + 1] = book->indexByCity[j];
            j--;
        }

        book->indexByCity[j + 1] = key;
    }
}



void initContactBook8(ContactBook* book) {
    strcpy(book->contacts[0].surname, "Иванов");
    strcpy(book->contacts[0].name, "Петр");
    strcpy(book->contacts[0].phone, "89031234567");
    strcpy(book->contacts[0].city, "Москва");

    strcpy(book->contacts[1].surname, "Абрамов");
    strcpy(book->contacts[1].name, "Антон");
    strcpy(book->contacts[1].phone, "89161234567");
    strcpy(book->contacts[1].city, "Казань");

    strcpy(book->contacts[2].surname, "Петров");
    strcpy(book->contacts[2].name, "Иван");
    strcpy(book->contacts[2].phone, "89261234567");
    strcpy(book->contacts[2].city, "Москва");

    strcpy(book->contacts[3].surname, "Абрамов");
    strcpy(book->contacts[3].name, "Олег");
    strcpy(book->contacts[3].phone, "89051234567");
    strcpy(book->contacts[3].city, "Тула");

    strcpy(book->contacts[4].surname, "Зайцев");
    strcpy(book->contacts[4].name, "Юрий");
    strcpy(book->contacts[4].phone, "89371234567");
    strcpy(book->contacts[4].city, "Казань");

    for (int i = 0; i < SIZE; i++) {
        book->indexBySurname[i] = i;
        book->indexByCity[i] = i;
    }
}

int binarySearchBySurnameIndex8(Contact book[], int indices[], int n, const char* key) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int res = strcmp(book[indices[mid]].surname, key);
        if (res == 0) {
            return indices[mid]; 
        } else if (res < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int binarySearchByCityIndex8(Contact book[], int indices[], int n, const char* key) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int res = strcmp(book[indices[mid]].city, key);
        if (res == 0) {
            return indices[mid]; 
        } else if (res < 0) {
            right = mid - 1; 
        } else {
            left = mid + 1;
        }
    }

    return -1;
}

void lab8() {
    ContactBook book;

    initContactBook8(&book);

    printf("Индексный массив по фамилии до сортировки:\n");
    printIndex8(book.indexBySurname, SIZE);
    printf("\nИндексный массив по городу до сортировки:\n");
    printIndex8(book.indexByCity, SIZE);

    sortIndexBySurname8(&book);
    sortIndexByCity8(&book);

    printf("\nИсходный справочник:\n");
    printDirectory8(&book);

    printf("\nИндексный массив по фамилии после сортировки:\n");
    printIndex8(book.indexBySurname, SIZE);

    printf("\nИндексный массив по городу после сортировки:\n");
    printIndex8(book.indexByCity, SIZE);

    printf("\nСправочник, отсортированный по фамилии:\n");
    printDirectoryByIndex8(&book, book.indexBySurname);

    printf("\nСправочник, отсортированный по городу:\n");
    printDirectoryByIndex8(&book, book.indexByCity);
    
}


typedef int (*CompareFunc)(Contact, Contact);

int compareSurnameNameAsc(Contact a, Contact b) {
    int result = strcmp(a.surname, b.surname);
    if (result == 0) {
        result = strcmp(a.name, b.name);
    }
    return result;
}

int compareCitySurnameDesc(Contact a, Contact b) {
    int result = strcmp(b.city, a.city);
    if (result == 0) {
        result = strcmp(b.surname, a.surname);
    }
    return result;
}
int binarySearchBySurname(Contact arr[], int n, const char* target, int* comparisons) {
    int left = 0, right = n - 1;
    *comparisons = 0;

    while (left <= right) {
        int mid = (left + right) / 2;
        (*comparisons)++;
        int cmp = strcmp(arr[mid].surname, target);
        if (cmp == 0) {
            return mid; 
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1; 
}


void insertSort(Contact arr[], int n, CompareFunc less) {
    for (int i = 1; i < n; i++) {
        Contact key = arr[i];
        int j = i - 1;
        while (j >= 0 && less(arr[j], key) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void printDirectory(Contact arr[], int n) {
    printf("----------------------------------------------------\n");
    printf("| %-10s   |  %-10s  | %-15s       | %-10s  |\n", "Фамилия", "Имя", "Телефон", "Город");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("| %-10s   |  %-10s  | %-15s  | %-10s  |\n", arr[i].surname, arr[i].name, arr[i].phone, arr[i].city);
    }
    printf("-----------------------------------------------------\n\n");
}


int Heap(int L, int R, int A[], int* LABOR) {
    int M = 0, C = 0;
    int X = A[L], i = L, j;
    M++;
    while (1) {
        j = 2 * i;
        if (j > R) break;
        C++;
        if (j < R && A[j + 1] <= A[j]) j++;
        C++;
        if (X <= A[j]) break;
        A[i] = A[j]; M++;
        i = j;
    }
    A[i] = X; M++;
    *LABOR += C + M;
    return C + M;
    
}


void heapSort(int A[], int n, int *M_out, int *C_out) {
    int M = 0, C = 0;

    // 1) Построение пирамиды: L = ceil(n/2)
    for (int L = (n + 1) / 2; L >= 1; L--) {
        int labor = 0;
        Heap(L, n, A, &labor);
        C += labor;
    }

    // 2) Собственно сортировка
    int R = n;
    while (R > 1) {
        // обмен a[1] <-> a[R]
        int tmp = A[1]; A[1] = A[R]; A[R] = tmp;
        M += 3;    // ровно три присваивания

        R--;
        int labor = 0;
        Heap(1, R, A, &labor);
        C += labor;
    }

    *M_out = M;
    *C_out = C;
}



void printTableHeader() {
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
    printf("|  N  |     M+C     |       Исходный M+C       |  Улучшенный Mфакт+Cфакт    |\n");
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
    printf("|     |     теор    | Убыв. |Случ. |Возр.      | Убыв.| Случ. | Возр.       |\n");
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
}

void printTableRow(int n, int theoretical, int orig_dec, int orig_rand, int orig_inc, int improved_dec, int improved_rand, int improved_inc) {
    printf("| %-3d |%-12d | %-6d %-6d %-6d     | %-6d %-6d %-6d       |\n", 
           n, theoretical, orig_dec, orig_rand, orig_inc, improved_dec, improved_rand, improved_inc);
}

void printTableFooter() {
    printf(" ----- ------------- -------------------------- ---------------------------- \n");
}

void printTableHeader2() {
    printf(" ----- ------------- -------------------------- \n");
    printf("|  N  |     M+C     |       Исходный M+C       |\n");
    printf("|----- ------------- --------------------------|\n");
    printf("|     |     теор    | Убыв. | Случ. | Возр.    |\n");
    printf(" ----- ------------- -------------------------- \n");
}

void printTableRow2(int n, int theoretical, int orig_dec, int orig_rand, int orig_inc) {
    printf("| %-3d |%-12d | %-6d|%-6d |%-6d    |\n", 
           n, theoretical, orig_dec, orig_rand, orig_inc);
}

void printTableFooter2() {
    printf(" ----- ------------- -------------------------- \n");
}

void printTableFooter22() {
    printf(" ----- ------------- -------------------------- \n");
}

void printTableHeader22() {
    printf(" ----- -------------------------- \n");
    printf("|  N  |       Исходный M+C       |\n");
    printf("|----- --------------------------|\n");
    printf("|     | Убыв. | Случ. | Возр.    |\n");
    printf(" ----- -------------------------- \n");
}

void printTableRow22(int n,  int orig_dec, int orig_rand, int orig_inc) {
    printf("| %-3d | %-6d|%-6d |%-6d    |\n", 
           n, orig_dec, orig_rand, orig_inc);
}



void printTableHeader3() {
    printf(" ----- -------------------------- ---------------------------- \n");
    printf("|     |       Пузырек M+C        |          Шейкер M+C        |\n");
    printf("|  N  |-------------------------- ---------------------------- \n");
    printf("|     | Убыв. |Случ. |Возр.      | Убыв.| Случ. | Возр.       |\n");
    printf(" ----- -------------------------- ---------------------------- \n");
}
void printTableRow3(int n, int orig_dec, int orig_rand, int orig_inc, int improved_dec, int improved_rand, int improved_inc) {
    printf("| %-3d | %-6d %-6d %-6d     | %-6d %-6d %-6d       |\n", 
           n, orig_dec, orig_rand, orig_inc, improved_dec, improved_rand, improved_inc);
}

void printTableFooter3() {
    printf(" ----- -------------------------- ---------------------------- \n");
}

void printTableHeader4() {
    printf(" ----- ----------------------------------------------------- \n");
    printf("|  N  |                   M+C                               |\n");
    printf(" ----- ----------------------------------------------------- \n");
    printf("|     |   Select   |   Bubble    |   Shaker   |   Insert    |\n");
    printf(" ----- ------------ ------------- ------------ ------------- \n");
}
void printTableRow4(int n1, int orig_dec1, int orig_rand1, int orig_inc1, int improved_dec1) {
    printf("| %-3d | %-6d     | %-6d      | %-6d     | %-6d      |\n", n1, orig_dec1, orig_rand1, orig_inc1, improved_dec1);
}

void printTableFooter4() {
    printf(" ----- -------------------------- ---------------------------- \n");
}


void printTableHeader5() {
    printf("-------------------------------------------------------------------\n");
    printf("| N   | h1...hm по Ф-ле Кнута            | Insert M+C | Shell M+C |\n");
    printf("-------------------------------------------------------------------\n");
}

void printTableRow5(int n, char* gaps, int insertMC, int shellMC) {
    printf("| %-3d | %-30s   | %-10d | %-9d |\n", n, gaps, insertMC, shellMC);
}

void printTableFooter5() {
    printf("------------------------------------------------------------------\n");
}

void printTableFooter7() {
    printf(" ------ -------------------------- ----------------------------- \n");
}

void printTableHeader7() {
    printf(" ----- -------------------------- ----------------------------- \n");
    printf("|     |       Сф I версия        |          Сф II версия       |\n");
    printf("|  N  |                          |                             |\n");
    printf("|     |                          |                             |\n");
    printf(" ----- -------------------------- ------------------------------\n");
}
void printTableRow7(int n, int orig_dec, int orig_rand) {
    printf("| %-4d | %-6d                   | %-6d                      |\n", 
           n, orig_dec, orig_rand);
}


void mas(){
    printf("Massiv : ");
}

void _(){
    printf("_____________________________________________________________________________\n");
}
void vivod(){
    
}

void FillInc(int A[], int n ){
    for(int i = 0 ; i<n ; i++){
        A[i] = i+1;
    }
}
void PrintMath(int A[] , int n){
    for(int i = 0 ; i<n ; i++){
        printf("%d ",A[i]);
    }
    printf("\n");
}

void FillDec(int A[], int n){
    for(int i= 0 ; i<n; i++){
        A[i] = n-i;
    } 
}

void FillRand(int A[], int n){
    for(int i = 0 ; i<n;i++){
        A[i] = rand();
    }
}

int CheckSum(int A[], int n){
    int Sum = 0;
    for(int i = 0 ; i<n ; i++ ){
        Sum +=A[i]; 
    }
    return Sum;
}

int RunNumber(int A[], int n){
    int Serie = 1;
    int c;
    for(int i = 0;i<n;i++){
        c=A[i];
        if(c>A[i+1]){
            Serie+=1;
        }
    }
    return Serie;
}

int sr_length(int n,int Serie){
    int sr_len = n/Serie;
    return sr_len;
}

int BeSelectSort(int A[], int n) {
    int min;
    int C = 0;
    int M = 0;
    int T = 0; 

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
            M+=3; 
        }

    }
    T = C + M; 
    return T;
}


int SelectSort(int A[], int n) {
    int min;
    int C=0;
    int M=0;
    int T=0;
    int temp=0;
    for (int i = 0; i < n-1 ; i++) {
        min = i ; 
        for (int j = i + 1; j < n; j++) {
            if (A[j] < A[min]) {
                min = j; 
            }
            C++; 
        }
        
        temp = A[i];
        A[i] = A[min];
        A[min] = temp;
        M+=3;

    }
    T=C+M;
    return T;
}

int BubleSort(int A[], int n){
    int C=0;
    int M=0;
    int T=0;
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
    T=M+C;

    return T;
}



int ShakerSort(int A[], int n) {
    int C = 0; 
    int M = 0;
    int T=0;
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
        R = k;     }
    T = C + M;
    return T;
}


int InsertionSort(int arr[], int n) {
    int C = 0;
    int M = 0; 
    int T = 0; 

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

    T = C + M;
    return T;
}




void knuthGaps(int n, char* gaps) {
    int m = floor(log2(n)) - 1;  
    int h[20];  

    h[0] = 1;
    for (int i = 1; i < m; i++) {
        h[i] = 2 * h[i - 1] + 1;
    }

    gaps[0] = '\0'; 
    for (int i = 0; i < m; i++) {  
        char temp[10];
        sprintf(temp, "%d ", h[i]);  
        strcat(gaps, temp);  
    }
}


long long shellSort(int arr[], int n) {
    int C = 0, M = 0;
    int m = floor(log2(n)) - 1;
    int h[20];  

    h[0] = 1;
    for (int i = 1; i <= m; i++) {
        h[i] = 2 * h[i - 1] + 1;
    }

    for (int k_index = m; k_index >= 0; k_index--) {
        int k = h[k_index];

        for (int i = k; i < n; i++) {
            int t = arr[i];
            M++;
            int j = i - k;
            C++;
            while (j >= 0 && t < arr[j]) {
                arr[j + k] = arr[j];
                M++;
                j = j - k;
                C++;
            }
            arr[j + k] = t;
            M++;
        }
    }
    return M + C;
}



int binary_search1(int arr[], int size, int x, int* comparisons) {
    int L = 1;
    int R = size;
    *comparisons = 0;

    while (L <= R) {
        int m = (L + R) / 2;

        (*comparisons)++;
        if (arr[m] == x) {
            return 1;
        }

        (*comparisons)++;
        if (arr[m] < x) {
            L = m + 1;
        } else {
            R = m - 1;
        }
    }

    return 0;
}



int binary_search2(int arr[], int size, int x, int* comparisons) {
    int L = 1;
    int R = size;
    *comparisons = 0;

    while (L < R) {
        int m = ceil((L + R) / 2.0);
        (*comparisons)++; 
        if (arr[m] < x) {
            L = m + 1;
        } else {
            R = m;
        }
    }
    (*comparisons)++; 
    if (arr[R] == x) {
        return x;
    } 
    else {
        return 0;
    }
}



int Labor_Select(int n){
    int M= 3*(n-1);
    int result = (n*n-n)/2;
    result+=M;
    return result;  
}

int Labor_Bubble(int n ){
    int C=0;
    int M=0;
    int result=0;
    M = 3*(((n*n)-n)/4);
    C = ((n*n)-n)/2;
    result = C+M;
    return result;
}

int Labor_Shaker(int n ){
    int C=0;
    int M=0;
    int result=0;
    M = 3*(((n*n)-n)/4);
    C = ((n*n)-n)/2;
    result = C+M;
    return result;
}


int Labor_Insert(int n){
    int T=0;
    int C=0;
    int M=0;
    M=(((n*n)-n)/4)+n-1;
    C=((n*n-n)/4);
    T=M+C;
    return T;
}


int Labor_Heap(int n){
    int C=0,M=0;
    int L=1;
    int R=n;
    int T=0;
    C=2*log2(R/L);
    M=log2(R/L)+2;
    return T=M+C+2;
}

int Labor_HeapSort(int n ){
    int T=0,C=1,M=1;
    M=n*log2(n)+6.5*n-4;
    C=2*n*log2(n)+n+2;
    return T=C+M+2;
}



int QuickSort_1(int a[], int l, int r, int* M, int* C) {
    int i = l, j = r;
    int x = a[l];
    (*M)++; 


    while (i <= j) {
        (*C)++; 
        while (a[i] < x) {
            (*C)++; i++; 
        }

        (*C)++; 
        while (a[j] > x) { 
            (*C)++; j--; 
        }

        if (i <= j) {
            int temp = a[i]; (*M)++;
            a[i] = a[j];     (*M)++;
            a[j] = temp;     (*M)++;
            i++;
            j--;
        }
    }
    

    if (l < j)
        QuickSort_1(a, l, j, M, C);
    if (i < r)
        QuickSort_1(a, i, r, M, C);

    return 0;
}


void printTableFooterHoap() {
    printf(" ----- ------------- -------------------------- \n");
}

void printTableHeaderHoap() {
    printf(" ----- -------------------------- \n");
    printf("|     |         QuickSort        |\n");
    printf("|  N  |                          |\n");
    printf("|     |       Исходный M+C       |\n");
    printf("|----- --------------------------|\n");
    printf("|     | Убыв. | Случ. | Возр.    |\n");
    printf(" ----- -------------------------- \n");
}

void printTableRowHoap(int n,  int orig_dec, int orig_rand, int orig_inc) {
    printf("| %-3d | %-6d|%-6d |%-6d    |\n", 
           n, orig_dec, orig_rand, orig_inc);
}




int main (){
    srand(time(NULL));
    int n = 10;
    int A[10];
    int C[200];
    int D[300];
    int E[400];
    int F[500];

    int l;
    printf("Заполненный массив: ");
    FillInc(A,n);
    printf("\nКоличество серий :%d",RunNumber(A,n));
    printf("\nСумма элементов :%d\n",CheckSum(A,n));
    printf("\nОбратный порядок : ");
    FillDec(A,n);
    printf("\nКоличество серий :%d",RunNumber(A,n));
    printf("\nСумма элементов :%d\n",CheckSum(A,n));
    FillRand(A,n);
    printf("\nРандомное заполнение : ");
    l=RunNumber(A,n);
    printf("\nКоличество серий :%d\n",RunNumber(A,n));
    printf("Srednee kolichestvo series :%d",sr_length(n,l));
    printf("\nСумма элементов :%d\n",CheckSum(A,n));
    _();
    _();



    printf("\t\t\t  Лабораторная работа №2\n\n"); 




    FillInc(A,n);
    SelectSort(A,n);
    BeSelectSort(A,n);

    FillDec(A,n);
    SelectSort(A,n);
    FillDec(A,n);
    BeSelectSort(A,n);

    FillRand(A,n);
    BeSelectSort(A,n);
    SelectSort(A,n);

    int B[100];
    FillInc(B,100);
    SelectSort(B,100);
    BeSelectSort(B,100);

    FillDec(B,100);
    SelectSort(B,100);
    FillDec(B,100);
    BeSelectSort(B,100);

    FillRand(B,100);
    BeSelectSort(B,100);
    SelectSort(B,100);
    printf(" \n\n Теоретическая при n=10 : %d\n",Labor_Select(10));
    printf(" Теоретическая при n=100: %d\n",Labor_Select(100));

    printf("\t\t\t\t  TABLE\n");
    


    printTableHeader();

    printTableRow(Labor_Select(10), 54, 54, 54, 54, 50, 52, 45);
    printTableRow(Labor_Select(100), 4950, 5049, 5049, 5049, 5000, 5035, 4950);

    printTableFooter();

    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №3\n");

    FillDec(B,100);
    int b1= BubleSort(B,100);

    FillRand(B,100);
    int b2=BubleSort(B,100);

    FillInc(B,100);
    int b3=BubleSort(B,100);


    FillDec(C,200);
    int c1=BubleSort(C,200);

    FillRand(C,200);
    int c2=BubleSort(C,200);

    FillInc(C,200);
    int c3=BubleSort(C,200);

    FillDec(D,300);
    int d1=BubleSort(D,300);

    FillRand(D,300);
    int d2=BubleSort(D,300);

    FillInc(D,300);
    int d3=BubleSort(D,300);

    FillDec(E,400);
    int e1=BubleSort(E,400);

    FillRand(E,400);
    int e2=BubleSort(E,400);
    

    FillInc(E,400);
    int e3=BubleSort(E,400);

    FillDec(F,500);
    int f1=BubleSort(F,500);

    printf("\n\n");

    FillRand(F,500);
    int f2=BubleSort(F,500);
    
    printf("\n\n");

    FillInc(F,500);
    int f3=BubleSort(F,500);



    printTableHeader2();

    printTableRow2(100, Labor_Bubble(100), b1, b2, b3);
    printTableRow2(200, Labor_Bubble(200), c1, c2, c3);
    printTableRow2(300, Labor_Bubble(300), d1, d2, d3);
    printTableRow2(400, Labor_Bubble(400), e1, e2, e3);
    printTableRow2(500, Labor_Bubble(500), f1, f2, f3);


    printTableFooter2();



    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №3\n");
    
    FillDec(B,100);
    int B1= ShakerSort(B,100);

    FillRand(B,100);
    int B2=ShakerSort(B,100);
    FillInc(B,100);
    int B3=ShakerSort(B,100);
    FillDec(C,200);
    int C1=ShakerSort(C,200);
    FillRand(C,200);
    int C2=ShakerSort(C,200);
    FillInc(C,200);
    int C3=ShakerSort(C,200);
    FillDec(D,300);
    int D1=ShakerSort(D,300);
    FillRand(D,300);
    int D2=ShakerSort(D,300);
    FillInc(D,300);
    int D3=ShakerSort(D,300);
    FillDec(E,400);
    int E1=ShakerSort(E,400);
    FillRand(E,400);
    int E2=ShakerSort(E,400);
    FillInc(E,400);
    int E3=ShakerSort(E,400);
    FillDec(F,500);
    int F1=ShakerSort(F,500);
    FillRand(F,500);
    int F2=ShakerSort(F,500);
    FillInc(F,500);
    int F3=ShakerSort(F,500);
    

    printTableHeader3();

    printTableRow3(100, b1, b2, b3,B1,B2,B3);
    printTableRow3(200, c1, c2, c3,C1,C2,C3);
    printTableRow3(300, d1, d2, d3,D1,D2,D3);
    printTableRow3(400, e1, e2, e3,E1,E2,E3);
    printTableRow3(500, f1, f2, f3,F1,F2,F3);


    printTableFooter3();
    
    
    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №4\n");

    FillDec(B,100);
    int b_1= InsertionSort(B,100);
    FillRand(B,100);
    int b_2=InsertionSort(B,100);
    FillInc(B,100);
    int b_3=InsertionSort(B,100);
    FillDec(C,200);
    int c_1=InsertionSort(C,200);
    FillRand(C,200);
    int c_2=InsertionSort(C,200);
    FillInc(C,200);
    int c_3=InsertionSort(C,200);
    FillDec(D,300);
    int d_1=InsertionSort(D,300);
    FillRand(D,300);
    int d_2=InsertionSort(D,300);
    FillInc(D,300);
    int d_3=InsertionSort(D,300);
    FillDec(E,400);
    int e_1=InsertionSort(E,400);
    FillRand(E,400);
    int e_2=InsertionSort(E,400);
    FillInc(E,400);
    int e_3=InsertionSort(E,400);
    FillDec(F,500);
    int f_1=InsertionSort(F,500);
    FillRand(F,500);
    int f_2=InsertionSort(F,500);
    FillInc(F,500);
    int f_3=InsertionSort(F,500);
    

    printTableHeader2();
    printTableRow2(100, Labor_Insert(100), b_1, b_2, b_3);
    printTableRow2(200, Labor_Insert(200), c_1, c_2, c_3);
    printTableRow2(300, Labor_Insert(300), d_1, d_2, d_3);
    printTableRow2(400, Labor_Insert(400), e_1, e_2, e_3);
    printTableRow2(500, Labor_Insert(500), f_1, f_2, f_3);
    printTableFooter2();
    
    printf("\n\n");
    printTableHeader4();
    printTableRow4(100, Labor_Select(100), Labor_Bubble(100), Labor_Shaker(100), Labor_Insert(100));
    printTableRow4(200, Labor_Select(200), Labor_Bubble(200), Labor_Shaker(200), Labor_Insert(200));
    printTableRow4(300, Labor_Select(300), Labor_Bubble(300), Labor_Shaker(300), Labor_Insert(300));
    printTableRow4(400, Labor_Select(400), Labor_Bubble(400), Labor_Shaker(400), Labor_Insert(400));
    printTableRow4(500, Labor_Select(500), Labor_Bubble(500), Labor_Shaker(500), Labor_Insert(500));
    printTableFooter4();

    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №5\n");

  
    int sizes[] = {100, 200, 300, 400, 500};
    printTableHeader5();

    for (int i = 0; i < 5; i++) {
        int L = sizes[i];
        int arr1[L], arr2[L];
        char gaps[100];

        FillRand(arr1, L);
        memcpy(arr2, arr1, L * sizeof(int)); 

        knuthGaps(L, gaps);
        long long insertMC = InsertionSort(arr1, L);
        long long shellMC = shellSort(arr2, L);

        printTableRow5(L, gaps, insertMC, shellMC);
    }

    printTableFooter5();


    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №6\n");

    printTableHeader7();
        for (int i = 100; i <= 1000; i += 100) {
            int *arr1 = (int*)malloc(i * sizeof(int)); 
            FillRand(arr1,i);
            ShakerSort(arr1,i);
            int *arr2 = (int*)malloc(i * sizeof(int));
            FillRand(arr2,i);
            ShakerSort(arr2,i);
            int comps1 = 0, comps2 = 0;

            binary_search1(arr1, i, arr1[-1], &comps1); 
            binary_search2(arr2, i, arr2[-1], &comps2);  

            printTableRow7(i, comps1, comps2);

            free(arr1);
            free(arr2);
        }   
    printTableFooter7();
    


    _();
    _();
    printf("\n\n\n\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №7\n");

    Contact book[SIZE] = {
        {"Иванов", "Петр", "89031234567", "Москва"},
        {"Абрамов", "Антон", "89161234567", "Казань"},
        {"Петров", "Иван", "89261234567", "Москва"},
        {"Абрамов", "Олег", "89051234567", "Тула"},
        {"Зайцев", "Юрий", "89371234567", "Казань"}
    };

    printf("Исходный справочник:\n");
    printDirectory(book, SIZE);

    CompareFunc cmp = compareSurnameNameAsc;
    insertSort(book, SIZE, cmp);

    printf("Отсортированный справочник (по фамилии и имени, по возрастанию):\n");
    printDirectory(book, SIZE);

    cmp = compareCitySurnameDesc;
    insertSort(book, SIZE, cmp);

    printf("Отсортированный справочник (по городу и фамилии, по убыванию):\n");
    printDirectory(book, SIZE);


    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №8\n");
    lab8();
    

    
    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №9\n");

    // FillRand(B,100);
    // PrintMath(B,100);
    // int cn=0;
    // Heap(0,100,B,&cn);
    // PrintMath(B,100);
    // // printf("%d",cn);
    // printf("%d",Heap(0,100,B,&cn));
    // Heap(0,100,B,&cn);
    printTableHeader2();
    for (int i = 100; i <= 500; i += 100) {
        int *arr1 = (int*)malloc(i * sizeof(int)); 
        FillRand(arr1,i);
        int *arr2 = (int*)malloc(i * sizeof(int));
        FillDec(arr2,i);
        int *arr3 = (int*)malloc(i * sizeof(int));
        FillInc(arr3,i);
        int comps1 = 0, comps2 = 0, comps3=0;

        Heap(0,i,arr1,&comps1);
        Heap(0,i,arr2,&comps2);
        Heap(0,i,arr3,&comps3);
        printTableRow2(i,Labor_Heap(i),comps2,comps1,comps3);

        // heapSort()

        // printTableRow2(i,5,Heap(0,i,arr2,&comps2),Heap(0,i,arr1,&comps1),Heap(0,i,arr3,&comps3));
        free(arr1);
        free(arr2);
        free(arr3);
    }
    printTableFooter2();    
    
     printTableHeader22();
    for (int n = 100; n <= 500; n += 100) {
    // выделяем массивы с индексом от 1 до n
    int *dec  = malloc((n + 1) * sizeof(int));
    int *rnd  = malloc((n + 1) * sizeof(int));
    int *inc  = malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++) {
        dec[i] = n - i + 1;  // убывающий
        rnd[i] = rand();     // случайный
        inc[i] = i;          // возрастающий
    }

    int M, C;
    // убывающий
    heapSort(dec, n, &M, &C);
    int decMC = M + C;
    // случайный
    heapSort(rnd, n, &M, &C);
    int rndMC = M + C;
    // возрастающий
    heapSort(inc, n, &M, &C);
    int incMC = M + C;

    printTableRow22(n, decMC, rndMC, incMC);

    free(dec);
    free(rnd);
    free(inc);
}
printTableFooter22();

    _();
    _();
    printf("\t\t\t  ЛАБОРАТОРНАЯ РАБОТА №10\n");

        // FillDec(B, 100);
    // PrintMath(B, 100);
    // printf("Трудоемкость: %d\n", QuickSort_1(B, 0, 99));
    // PrintMath(B, 100);
    int M = 0, CC = 0;
    FillDec(B, 100);
    QuickSort_1(B, 0, 99, &M, &CC);

    printf("M = %d\n", M);     
    printf("C = %d\n", CC);      
    printf("M + C = %d\n", M + CC); 
    
    
   printTableHeaderHoap(); 

for (int i = 100; i <= 500; i += 100) {
    int *arr_dec  = (int*)malloc(i * sizeof(int));
    int *arr_rand = (int*)malloc(i * sizeof(int));
    int *arr_inc  = (int*)malloc(i * sizeof(int));

    FillDec(arr_dec, i);
    FillRand(arr_rand, i);
    FillInc(arr_inc, i);

    int M = 0, C = 0;

    M = 0; C = 0;
    QuickSort_1(arr_dec, 0, i - 1, &M, &C);
    int cost_dec = M + C;

    M = 0; C = 0;
    QuickSort_1(arr_rand, 0, i - 1, &M, &C);
    int cost_rand = M + C;

    M = 0; C = 0;
    QuickSort_1(arr_inc, 0, i - 1, &M, &C);
    int cost_inc = M + C;

    printTableRowHoap(i, cost_dec, cost_rand, cost_inc);

    free(arr_dec);
    free(arr_rand);
    free(arr_inc);
}

printTableFooterHoap();

    

    return 0;



}   