package org.example;

class Matrix {

    public static int countMonotonicallyIncreasingRows(int[][] matrix) {
        int count = 0; // Счетчик

        for (int i = 0; i < matrix.length; i++) {
            boolean isIncreasing = true; // Флаг для проверки монотонности строки

            for (int j = 1; j < matrix[i].length; j++) {
                if (matrix[i][j] <= matrix[i][j - 1]) {
                    isIncreasing = false;
                    break;
                }
            }

            if (isIncreasing) {
                count++;
            }
        }

        return count; // Возвращаем количество монотонно возрастающих строк
    }
}
