#ifndef FUNCTION_H
#define FUNCTION_H

void sort();
double timer(void (*sortFunc)(int *, int), int *arr, int n);
void InsertionSort(int arr[], int n);
void ShakerSort(int A[], int n);
void BubleSort(int A[], int n);
void printTableHeader22();
void printTableFooter22();
void printTableRow22(int n,  float orig_dec, float orig_rand, float orig_inc);


#endif
