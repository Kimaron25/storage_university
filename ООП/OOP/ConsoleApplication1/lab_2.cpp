#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

int** createMatrix(int N) {
    int** matrix = new int*[N];
    for (int i = 0; i < N; i++) {
        matrix[i] = new int[N];
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
    return matrix;
}

void printMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl << endl;
}

int* rightDiagonals(int** matrix, int N) {
    int* D = new int[N * N];
    int index = 0;
    
    for (int d = 0; d < 2 * N - 1; d++) {
        int i = max(0, d - N + 1);
        int j = min(d, N - 1);
        
        while (i < N && j >= 0) {
            D[index++] = matrix[i][j];
            i++;
            j--;
        }
    }
    
    return D;
}

int* leftDiagonals(int** matrix, int N) {
    int* D = new int[N * N];
    int index = 0;
    
    for (int d = 0; d < 2 * N - 1; d++) {
        int i = max(0, d - N + 1);
        int j = max(0, N - 1 - d);
        
        while (i < N && j < N) {
            D[index++] = matrix[i][j];
            i++;
            j++;
        }
    }
    
    return D;
}

int* spiralFromCenter(int** matrix, int N) {
    int* D = new int[N * N];
    int index = 0;
    
    if (N == 0) return D;
    
    int i, j;
    if (N % 2 == 1) {
        i = j = N / 2;
    } else {
        i = j = N / 2 - 1;
    }
    
    D[index++] = matrix[i][j];
    
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int step = 1;
    int dir = 0;
    
    while (index < N * N) {
        for (int side = 0; side < 2 && index < N * N; side++) {
            for (int k = 0; k < step && index < N * N; k++) {
                i += directions[dir][0];
                j += directions[dir][1];
                
                if (i >= 0 && i < N && j >= 0 && j < N) {
                    D[index++] = matrix[i][j];
                }
            }
            dir = (dir + 1) % 4;
        }
        step++;
    }
    
    return D;
}

int* spiralFromCorner(int** matrix, int N) {
    int* D = new int[N * N];
    int index = 0;
    
    int top = 0, bottom = N - 1, left = 0, right = N - 1;
    
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) {
            D[index++] = matrix[top][j];
        }
        top++;
        
        for (int i = top; i <= bottom; i++) {
            D[index++] = matrix[i][right];
        }
        right--;
        
        if (top <= bottom) {
            for (int j = right; j >= left; j--) {
                D[index++] = matrix[bottom][j];
            }
            bottom--;
        }
        
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                D[index++] = matrix[i][left];
            }
            left++;
        }
    }
    
    return D;
}

void freeMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int main() {
    srand(time(0));
    int N = 4;
    
    int** matrix = createMatrix(N);
    
    cout << "Исходная матрица " << N << "x" << N << ":" << endl;
    printMatrix(matrix, N);
    
    int* D1 = rightDiagonals(matrix, N);
    cout << "a) Правые диагонали (↘ с правого верхнего): ";
    printArray(D1, N * N);
    delete[] D1;
    
    int* D2 = leftDiagonals(matrix, N);
    cout << "b) Левые диагонали (↙ с левого верхнего): ";
    printArray(D2, N * N);
    delete[] D2;
    
    int* D3 = spiralFromCenter(matrix, N);
    cout << "c) Спираль из центра: ";
    printArray(D3, N * N);
    delete[] D3;
    
    int* D4 = spiralFromCorner(matrix, N);
    cout << "d) Спираль из угла: ";
    printArray(D4, N * N);
    delete[] D4;
    
    freeMatrix(matrix, N);
    
    cout << "Задание 2 ";

    int rows;
    cout << "Введите количество строк: ";
    cin >> rows;
    
    int* sizes2 = new int[rows];
    int** matrix2 = new int*[rows];
    
    for (int i = 0; i < rows; i++) {
        sizes2[i] = rand() % 10 + 1; 
        matrix2[i] = new int[sizes2[i]];
        
        for (int j = 0; j < sizes2[i]; j++) {
            matrix2[i][j] = rand() % 100;
        }
    }
    
    cout << "\nМатрица с произвольными строками:" << endl;
    for (int i = 0; i < rows; i++) {
        cout << "Строка " << i << " (" << sizes2[i] << " элементов): ";
        for (int j = 0; j < sizes2[i]; j++) {
            cout << matrix2[i][j] << " ";
        }
        cout << endl;
    }
    
    for (int i = 0; i < rows; i++) {
        delete[] matrix2[i];
    }
    delete[] matrix2;
    delete[] sizes2;

    return 0;
}