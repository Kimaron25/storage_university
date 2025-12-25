package org.example;

import java.io.*;

public class Main {
    public static void main(String[] args) {
        String filename = "outputDemention.txt";

        try {
            // Считывание матрицы из символьного потока
            Matrix matrixFromFile = readMatrixFromFile(filename);
            System.out.println("Считанная матрица:");
            printMatrix(matrixFromFile);

            // Пример создания другой матрицы для умножения
            Matrix anotherMatrix = new Matrix(new int[][]{
                    {1, 2},
                    {3, 4}
            });

            // Умножение матриц
            Matrix resultMatrix = matrixFromFile.multiply(anotherMatrix);
            System.out.println("Результат умножения:");
            printMatrix(resultMatrix);

        } catch (IOException e) {
            System.err.println("Ошибка при чтении файла: " + e.getMessage());
        } catch (IllegalArgumentException e) {
            System.err.println("Ошибка при умножении матриц: " + e.getMessage());
        }
    }

    private static Matrix readMatrixFromFile(String input2) throws IOException {
        try (BufferedReader reader = new BufferedReader(new FileReader(input2))) {
            return Matrix.readMatrixFromCharStream(reader);
        }
    }

    private static void printMatrix(Matrix matrix) {
        for (int i = 0; i < matrix.getRowsCount(); i++) {
            for (int j = 0; j < matrix.getColsCount(); j++) {
                System.out.print(matrix.get(i, j) + " ");
            }
            System.out.println();
        }
    }
}