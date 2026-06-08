package org.example;

public class Main {
    public static void main(String[] args) {
        System.out.println("\nМатрица\n");
        Integer[][] matrix = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        System.out.println("Задание 1\n");
        System.out.println("Original Matrix:");
        printMatrix(matrix);
        Integer[][] mirrored = MatrixUtils.mirrorHorizontally(matrix);
        System.out.println("Horizontally Mirrored Matrix:");
        printMatrix(mirrored);

        System.out.println("\nЗадание 2\n");
        int increasingRowsCount = MatrixUtils.countMonotonicallyIncreasingRows(matrix);
        System.out.println("Count of Monotonically Increasing Rows: " + increasingRowsCount);

        System.out.println("\nЗадание 3\n");
        Integer maxFromOrderedCols = MatrixUtils.maxFromOrderedColumns(matrix);
        System.out.println("Max from Ordered Columns: " + maxFromOrderedCols);

        System.out.println("\nЗадание 4\n");
        Integer[][] swappedColumns = MatrixUtils.swapColumns(matrix, 0, 2);
        System.out.println("Matrix after swapping columns 0 and 2:");
        printMatrix(swappedColumns);

        System.out.println("\nЗадание 5\n");
        Integer[][] zeroedMatrix = MatrixUtils.zeroAboveSecondaryDiagonal(matrix);
        System.out.println("Matrix with zeros above secondary diagonal:");
        printMatrix(zeroedMatrix);
    }

    private static void printMatrix(Integer[][] matrix) {
        for (Integer[] row : matrix) {
            for (Integer val : row) {
                System.out.print((val != null ? val : "0") + " ");
            }
            System.out.println();
        }
    }
}
