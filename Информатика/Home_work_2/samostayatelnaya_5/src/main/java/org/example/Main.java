package org.example;

public class Main {
    public static void main(String[] args) {

        Integer[][] matrix = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };


        System.out.println("Original Matrix:");
        printMatrix(matrix);
        Integer[][] mirrored = MatrixUtils.mirrorHorizontally(matrix);
        System.out.println("Зеркальная матрица:");
        printMatrix(mirrored);


        int increasingRowsCount = MatrixUtils.countMonotonicallyIncreasingRows(matrix);
        System.out.println("Count of Monotonically Increasing Rows: " + increasingRowsCount);


        Integer maxFromOrderedCols = MatrixUtils.maxFromOrderedColumns(matrix);
        System.out.println("Max from Ordered Columns: " + maxFromOrderedCols);


        Integer[][] swappedColumns = MatrixUtils.swapColumns(matrix, 0, 2);
        System.out.println("Matrix after swapping columns 0 and 2:");
        printMatrix(swappedColumns);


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
