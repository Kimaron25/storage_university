package org.example;

import java.util.Arrays;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.Reader;
import java.io.DataInputStream;

public class Matrix {
    private int rows;
    private int cols;
    private int[][] data;

    // Конструктор по числу строк и столбцов
    public Matrix(int rows, int cols) {
        this.rows = rows;
        this.cols = cols;
        this.data = new int[rows][cols];
    }

    // Конструктор по массиву
    public Matrix(int[][] data) {
        this.rows = data.length;
        this.cols = data[0].length;
        this.data = new int[rows][cols];
        for (int i = 0; i < rows; i++) {
            this.data[i] = Arrays.copyOf(data[i], cols);
        }
    }

    // Получить число строк
    public int getRowsCount() {
        return rows;
    }

    // Получить число столбцов
    public int getColsCount() {
        return cols;
    }

    // Получить элемент
    public int get(int row, int col) {
        return data[row][col];
    }

    // Установить элемент
    public void set(int row, int col, int value) {
        data[row][col] = value;
    }

    public Matrix multiply(Matrix rightIntegerMatrix) {
        // Проверяем, что количество столбцов в левой матрице равно количеству строк в правой
        if (this.cols != rightIntegerMatrix.rows) {
            throw new IllegalArgumentException("Количество столбцов в левой матрице должно быть равно количеству строк в правой матрице.");
        }

        // Создаем новую матрицу для хранения результата
        int[][] resultData = new int[rows][rightIntegerMatrix.cols];

        // Перемножаем матрицы
        for (int i = 0; i < rows; i++) { // Проходим по строкам левой матрицы
            for (int j = 0; j < rightIntegerMatrix.cols; j++) { // Проходим по столбцам правой матрицы
                int sum = 0; // Сумма для текущего элемента результата
                for (int k = 0; k < cols; k++) { // Проходим по столбцам левой и строкам правой
                    sum = data[i][j] * rightIntegerMatrix.data[i][j];
                }
                resultData[i][j] = sum; // Сохраняем результат в новой матрице
            }
        }

        return new Matrix(resultData); // Возвращаем новую матрицу с результатом
    }

    // Метод для считывания матрицы из байтового потока
    public static Matrix readMatrixFromByteStream(InputStream in) throws IOException {
        DataInputStream dis = new DataInputStream(in);

        int rows = dis.readInt();
        int cols = dis.readInt();

        int[][] matrixData = new int[rows][cols];

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrixData[i][j] = dis.readInt();
            }
        }

        return new Matrix(matrixData);
    }

    public static Matrix readMatrixFromCharStream(Reader reader) throws IOException {
        BufferedReader bufferedReader = new BufferedReader(reader);

        // Чтение количества строк
        String line = bufferedReader.readLine();
        if (line == null || line.trim().isEmpty()) {
            throw new IOException("Количество строк не указано или пусто.");
        }
        int rows = Integer.parseInt(line.trim());

        // Чтение количества столбцов
        line = bufferedReader.readLine();
        if (line == null || line.trim().isEmpty()) {
            throw new IOException("Количество столбцов не указано или пусто.");
        }
        int cols = Integer.parseInt(line.trim());

        int[][] matrixData = new int[rows][cols];

        for (int i = 0; i < rows; i++) {
            line = bufferedReader.readLine();
            if (line == null || line.trim().isEmpty()) {
                throw new IOException("Строка " + (i + 1) + " пустая.");
            }

            String[] values = line.split(" "); // Разделяем по одиночным пробелам

            for (int j = 0; j < cols; j++) {
                if (j < values.length) { // Проверка на наличие значения
                    matrixData[i][j] = Integer.parseInt(values[j]);
                } else {
                    matrixData[i][j] = 0; // Или любое другое значение по умолчанию
                }
            }
        }

        return new Matrix(matrixData);
    }
}