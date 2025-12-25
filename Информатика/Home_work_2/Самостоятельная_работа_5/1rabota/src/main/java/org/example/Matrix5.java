package org.example;

public class Matrix5 {

    public static int[][] zeroAboveSecondaryDiagonal(int[][] matrix5) {
        if (matrix5 == null ) {
            return new int[0][0]; // Пустая или неквадратная матрица
        }

        int N = matrix5.length;
        int[][] resultMatrix = new int[N][N];

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i < N - 1 - j ) {
                    resultMatrix[i][j] = 0; // Обнуляем элементы выше побочной диагонали
                }
                else {
                    resultMatrix[i][j] = matrix5[i][j]; // Копируем остальные элементы
                }
            }
        }

        return resultMatrix;
    }
}