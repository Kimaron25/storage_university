package org.example;

import static org.junit.jupiter.api.Assertions.assertEquals;
import org.junit.jupiter.api.Test;

public class MatrixAnalyzerTest {

    @Test
    public void testFindMaxInOrderedColumns() {
        int[][] matrix1 = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };
        assertEquals(9, MatrixAnalyzer.findMaxInOrderedColumns(matrix1));
    }
}