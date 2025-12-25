package org.example;

import java.lang.reflect.Array;

public class MatrixUtils {
    public static <T> T[][] mirrorHorizontally(T[][] matrix) {
        int rows = matrix.length;
        int cols = matrix[0].length;
        T[][] result = (T[][]) Array.newInstance(matrix[0].getClass().getComponentType(), rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result[i][j] = matrix[i][cols - 1 - j];
            }
        }
        return result;
    }

    public static <T extends Comparable<T>> int countMonotonicallyIncreasingRows(T[][] matrix) {
        int count = 0;
        for (T[] row : matrix) {
            boolean isIncreasing = true;
            for (int j = 1; j < row.length; j++) {
                if (row[j].compareTo(row[j - 1]) < 0) {
                    isIncreasing = false;
                    break;
                }
            }
            if (isIncreasing) count++;
        }
        return count;
    }

    public static <T extends Comparable<T>> T maxFromOrderedColumns(T[][] matrix) {
        int cols = matrix[0].length;
        T max = null;

        for (int j = 0; j < cols; j++) {
            boolean isOrdered = true;
            for (int i = 1; i < matrix.length; i++) {
                if (matrix[i][j].compareTo(matrix[i - 1][j]) < 0) {
                    isOrdered = false;
                    break;
                }
            }
            if (isOrdered) {
                T columnMax = matrix[0][j];
                for (int i = 1; i < matrix.length; i++) {
                    if (matrix[i][j].compareTo(columnMax) > 0) {
                        columnMax = matrix[i][j];
                    }
                }
                if (max == null || columnMax.compareTo(max) > 0) {
                    max = columnMax;
                }
            }
        }
        return max != null ? max : (T) Integer.valueOf(0);
    }

    public static <T> T[][] swapColumns(T[][] matrix, int c1, int c2) {
        int rows = matrix.length;
        int cols = matrix[0].length;
        T[][] result = (T[][]) Array.newInstance(matrix[0].getClass().getComponentType(), rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (j == c1) {
                    result[i][j] = matrix[i][c2];
                } else if (j == c2) {
                    result[i][j] = matrix[i][c1];
                } else {
                    result[i][j] = matrix[i][j];
                }
            }
        }
        return result;
    }

    public static <T> T[][] zeroAboveSecondaryDiagonal(T[][] matrix) {
        int n = matrix.length;
        T[][] result = (T[][]) Array.newInstance(matrix[0].getClass().getComponentType(), n, n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j < n - 1 - i) {
                    result[i][j] = null;
                } else {
                    result[j][i] = matrix[j][i];
                }
            }
        }
        return result;
    }
}
