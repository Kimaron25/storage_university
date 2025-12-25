#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* genRandArray(int size, int maxValue) {
  int* arr = (int*)malloc(size * sizeof(int));
  if (arr == NULL) {
    free(arr);
    return 1;
  }
  for (int i = 1; i < size; i++) {
    arr[i] = rand() % (maxValue + 1);
  }
  return arr;
}

void print(int *arr){
  int size = arr[0];
  std::cout<< size<<":";

  
}

int main() {
  int size = rand() % 10;
  int maxValue = 100;
  int* arr = genRandArray(size, maxValue);
  print(arr);
}