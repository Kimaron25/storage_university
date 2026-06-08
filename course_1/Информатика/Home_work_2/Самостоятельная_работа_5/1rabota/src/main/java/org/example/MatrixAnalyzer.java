package org.example;

public class MatrixAnalyzer {

    public static int findMaxInOrderedColumns(int[][] matrix) {
        if (matrix == null ||  matrix.length == 0 || matrix[0].length == 0) {
            return 0;
        }

        int maxElement = Integer.MIN_VALUE;
        boolean foundOrderedColumn = false;

        int rows = matrix.length;
        int cols = matrix[0].length;

        for (int col = 0; col < cols; col++) {
            boolean isAscending = true;
            boolean isDescending = true;

            for (int row = 1; row < rows; row++) {
                if (matrix[row][col] < matrix[row - 1][col]) {
                    isAscending = false;
                }
                if (matrix[row][col] > matrix[row - 1][col]) {
                    isDescending = false;
                }
            }

            if (isAscending || isDescending) {
                foundOrderedColumn = true;
                maxElement = Math.max(maxElement, getMaxInColumn(matrix, col));
            }
        }

        return foundOrderedColumn ? maxElement : 0;
    }

    private static int getMaxInColumn(int[][] matrix, int col) {
        int maxInCol = Integer.MIN_VALUE;
        for (int row = 0; row < matrix.length; row++) {
            maxInCol = Math.max(maxInCol, matrix[row][col]);
        }
        return maxInCol;
    }
}