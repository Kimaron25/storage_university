package org.example;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import org.junit.jupiter.api.Test;

public class Matrix4Test {

    @Test
    public void testSwapColumns() {
        int[][] matrix = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        int[][] expectedMatrix = {
                {3, 2, 1},
                {6, 5, 4},
                {9, 8, 7}
        };

        assertArrayEquals(expectedMatrix, Matrix4.swapColumns(matrix, 0, 2));
    }
}