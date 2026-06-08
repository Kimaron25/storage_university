package org.example;

public class Matrix4 {

    public static int[][] swapColumns(int[][] matrix, int c1, int c2) {
        if (matrix == null || matrix.length == 0 || matrix[0].length == 0) {
            return new int[0][0]; // Пустая матрица
        }

        int rows = matrix.length;
        int cols = matrix[0].length;

        // Проверка на допустимость индексов
        if (c1 < 0 || c1 >= cols || c2 < 0 || c2 >= cols) {
            throw new IllegalArgumentException("Column indices are out of bounds.");
        }

        // Создаем новую матрицу
        int[][] newMatrix = new int[rows][cols];

        // Копируем данные, меняя местами столбцы c1 и c2
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (j == c1) {
                    newMatrix[i][j] = matrix[i][c2];
                } else if (j == c2) {
                    newMatrix[i][j] = matrix[i][c1];
                } else {
                    newMatrix[i][j] = matrix[i][j];
                }
            }
        }

        return newMatrix;
    }
}