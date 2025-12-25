#include <iostream>
#include <cstdlib>
#include <ctime>

int* genRandArray(int size, int maxValue) {
    int* arr = new int[size + 1];
    arr[0] = size;
    for (int i = 1; i <= size; i++) {
        arr[i] = rand() % (maxValue + 1);
    }
    return arr;
}

void print(int* arr) {
    int size = arr[0];
    std::cout << size<< ": ";

    for(int i = 1; i<= size; i++){
        std::cout <<arr[i]<< " ";
    }
    std::cout << std::endl;
}

int** genRandMatrix(int size, int maxValue) {
    int** matrix = new int* [size]; 

    for (int i = 0; i < size; i++) {
        int rowSize = rand() % 10 + 1;
        matrix[i] = genRandArray(rowSize, maxValue);
    }

    return matrix;
}

void printMatrix(int** matrix, int size) {
    std::cout << size << std::endl;

    for (int i = 0; i < size; i++) {
        print(matrix[i]);
    }
}

void freeMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        delete[] matrix[i];
    }
    delete[] matrix; 
}

int main()
{
    std::cout<< "   Задание 1"<<std::endl;
    srand(time(0));
    int size = rand() % 10 + 1;
    int maxValue = 100;
    int* arr = genRandArray(size, maxValue);
    print(arr);
    std::cout<< "              "<<std::endl;
    std::cout<< "   Задание 2"<<std::endl;
    size = rand() % 10 + 1; 
    int** matrix = genRandMatrix(size, maxValue);
    printMatrix(matrix, size);

    freeMatrix(matrix, size);

    delete[] arr;
    return 0;
}