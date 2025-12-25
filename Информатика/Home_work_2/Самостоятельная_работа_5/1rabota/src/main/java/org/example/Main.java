package org.example;

import static org.example.Matrix4.swapColumns;
import static org.example.Matrix5.zeroAboveSecondaryDiagonal;
import static org.example.MatrixAnalyzer.findMaxInOrderedColumns;
import static org.example.MatrixReflection.reflectMatrixHorizontall;
import static org.example.Matrix.countMonotonicallyIncreasingRows;

public class Main {
    public static void main(String[] args) {

        System.out.println("Задание 1 ");
        int[][] A = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        int[][] B = reflectMatrixHorizontall(A);
        System.out.println("Зеркальная матрица:");
        // Выводим матрицу B
        for (int i = 0; i < B.length; i++) {
            for (int j = 0; j < B[i].length; j++) {
                System.out.print(B[i][j] + " ");
            }
            System.out.println();
        }
        System.out.println("\n2 задание \n ");
        int[][] matrix = {
                {1, 2, 3, 4},
                {5, 3, 6, 7},
                {8, 9, 10, 11},
                {12, 13, 14, 15}
        };

        int result = countMonotonicallyIncreasingRows(matrix);
        System.out.println("Количество монотонно возрастающих строк: " + result);


        System.out.println("\nЗадание 3 \n");
        int[][] matrix1 = {
                {9, 2, 3},
                {8, 5, 6},
                {7, 8, 10}
        };
        System.out.println(findMaxInOrderedColumns(matrix1)); // Ожидается: 7

        System.out.println("\nЗадание 4:\n");
        int[][] matrix4 = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        int[][] swappedMatrix = swapColumns(matrix4, 0, 1);

        for (int[] row : swappedMatrix) {
            for (int value : row) {
                System.out.print(value + " ");
            }
            System.out.println();
        }

        System.out.println("Задание 5 :");
        int[][] matrix5 = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        int[][] result5 = zeroAboveSecondaryDiagonal(matrix5);

        for (int[] row : result5) {
            for (int value : row) {
                System.out.print(value + " ");
            }
            System.out.println();
        }

    }
}
