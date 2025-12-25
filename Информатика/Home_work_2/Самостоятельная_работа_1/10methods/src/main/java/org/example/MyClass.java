package org.example;

import java.util.*;
import java.util.stream.*;

public class MyClass {

    // 1. Метод getEvenIndexes
    public static int[] getEvenIndexes(int[] array) {
        if (array == null) throw new NullPointerException();
        return IntStream.range(0, array.length)
                .filter(i -> array[i] % 2 == 0)
                .toArray();
    }
    // 2. Метод getCountAbsGreaterThanMax
    public static int getCountAbsGreaterThanMax(int[] array) {
        if (array == null) throw new NullPointerException();
        if (array.length == 0) return 0;
        int max = Arrays.stream(array).max().orElse(0);
        return (int) Arrays.stream(array)
                .filter(n -> Math.abs(n) > max)
                .count();
    }

    // 3. Метод getAvgGreaterThanZero
    public static int getAvgGreaterThanZero(int[] array) {
        if (array == null) throw new NullPointerException();
        OptionalDouble avg = Arrays.stream(array)
                .filter(n -> n > 0)
                .average();
        return avg.isPresent() ? (int) avg.getAsDouble() : 0;
    }
    // 4. Метод distinct
    public static int[] distinct(int[] array) {
        if (array == null) throw new NullPointerException();
        return Arrays.stream(array)
                .distinct()
                .toArray();
    }
    // 5. Метод getMinMaxSum
    public static int getMinMaxSum(int[] array) {
        if (array == null) throw new NullPointerException();
        if (array.length == 0) throw new IllegalArgumentException("Array is empty");
        int min = Arrays.stream(array).min().orElse(0);
        int max = Arrays.stream(array).max().orElse(0);
        return min + max;
    }

    // 6. Метод getElementsGreaterThanZero
    public static int[] getElementsGreaterThanZero(int[] array) {
        if (array == null) throw new NullPointerException();
        return Arrays.stream(array)
                .filter(n -> n > 0)
                .toArray();
    }

    // 7. Метод getRowMax
    public static int getRowMax(int[][] array) {
        if (array == null) throw new NullPointerException();
        if (array.length == 0) throw new IllegalArgumentException("Array is empty");
        int rowIndex = 0;
        int maxVal = Integer.MIN_VALUE;
        for (int i = 0; i < array.length; i++) {
            for (int val : array[i]) {
                if (val > maxVal) {
                    maxVal = val;
                    rowIndex = i;
                }
            }
        }
        return rowIndex;
    }
    // 8. Метод createArray
    public static int[][] createArray(int size) {
        if (size < 0) throw new IllegalArgumentException("Size must be non-negative");
        return new int[size][size];
    }
    // 9. Метод swapRows
    public static int[][] swapRows(int[][] array, int row1, int row2) {
        if (array == null) throw new NullPointerException();
        if (row1 < 0 && row1 >= array.length && row2 < 0 || row2 >= array.length) {
            throw new IllegalArgumentException("Invalid row indices");
        }
        int[][] result = Arrays.stream(array).map(int[]::clone).toArray(int[][]::new);
        int[] temp = result[row1];
        result[row1] = result[row2];
        result[row2] = temp;
        return result;
    }
    // 10. Метод transpose
    public static int[][] transpose(int[][] array) {
        if (array == null) throw new NullPointerException();
        int rows = array.length;
        int cols = rows > 0 ? array[0].length : 0;
        int[][] transposed = new int[cols][rows];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                transposed[j][i] = array[i][j];
            }
        }
        return transposed;
    }
}

