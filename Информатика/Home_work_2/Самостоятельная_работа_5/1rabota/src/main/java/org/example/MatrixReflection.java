package org.example;

public class MatrixReflection {
    public static int[][] reflectMatrixHorizontall(int[][] A) {
        int M = A.length;
        int N = A[0].length;    //количество столбцов
        int[][] B = new int[M][N];

        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                B[i][j] = A[i][N - 1 - j]; //Отражение
            }
        }
        return B;
    }
}
