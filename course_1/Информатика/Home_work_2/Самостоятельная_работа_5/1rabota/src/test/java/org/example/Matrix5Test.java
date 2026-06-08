package org.example;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import org.junit.jupiter.api.Test;

public class Matrix5Test {

    @Test
    public void testZeroAboveSecondaryDiagonal() {
        int[][] matrix = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        int[][] expectedMatrix = {
                {0, 0, 3},
                {0, 5, 6},
                {7, 8, 9}
        };

        assertArrayEquals(expectedMatrix, Matrix5.zeroAboveSecondaryDiagonal(matrix));
    }
}