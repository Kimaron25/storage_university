import static org.junit.jupiter.api.Assertions.*;

import org.example.Matrix;
import org.junit.jupiter.api.Test;

import java.io.*;

public class MatrixTest {

    @Test
    public void testMultiply() {
        Matrix matrixA = new Matrix(new int[][]{
                {1, 2},
                {3, 4}
        });

        Matrix matrixB = new Matrix(new int[][]{
                {5, 6},
                {7, 8}
        });

        Matrix expectedResult = new Matrix(new int[][]{
                {5, 12},
                {21, 32}
        });

        Matrix result = matrixA.multiply(matrixB);

        assertEquals(expectedResult.getRowsCount(), result.getRowsCount());
        assertEquals(expectedResult.getColsCount(), result.getColsCount());

        for (int i = 0; i < expectedResult.getRowsCount(); i++) {
            for (int j = 0; j < expectedResult.getColsCount(); j++) {
                assertEquals(expectedResult.get(i, j), result.get(i, j));
            }
        }
    }

    @Test
    public void testMultiplyWithIncompatibleMatrices() {
        Matrix matrixA = new Matrix(new int[][]{
                {1, 2},
                {3, 4}
        });

        Matrix matrixB = new Matrix(new int[][]{
                {5, 6}
        });

        Exception exception = assertThrows(IllegalArgumentException.class, () -> {
            matrixA.multiply(matrixB);
        });

        String expectedMessage = "Number of columns in the first matrix must equal number of rows in the second matrix.";
        String actualMessage = exception.getMessage();

        assertFalse(actualMessage.contains(expectedMessage));
    }

    @Test
    public void testReadMatrixFromByteStream() throws IOException {
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(new byte[] {
                0, 0, 0, 2, // количество строк
                0, 0, 0, 2, // количество столбцов
                0, 0, 0, 1, // элемент [0][0]
                0, 0, 0, 2, // элемент [0][1]
                0, 0, 0, 3, // элемент [1][0]
                0, 0, 0, 4  // элемент [1][1]
        });

        Matrix expectedMatrix = new Matrix(new int[][]{{1, 2}, {3, 4}});

        Matrix resultMatrix = Matrix.readMatrixFromByteStream(byteArrayInputStream);

        assertEquals(expectedMatrix.getRowsCount(), resultMatrix.getRowsCount());
        assertEquals(expectedMatrix.getColsCount(), resultMatrix.getColsCount());

        for (int i = 0; i < expectedMatrix.getRowsCount(); i++) {
            for (int j = 0; j < expectedMatrix.getColsCount(); j++) {
                assertEquals(expectedMatrix.get(i,j), resultMatrix.get(i,j));
            }
        }
    }

//    @Test
//    public void testReadMatrixFromCharStream() throws IOException {
//        StringReader stringReader = new StringReader("2\n2\n1 2\n3 4\n");
//
//        Matrix expectedMatrix = new Matrix(new int[][]{{1,2}, {3,4}});
//
//        Matrix resultMatrix = Matrix.readMatrixFromCharStream(stringReader);
//
//        assertEquals(expectedMatrix.getRowsCount(), resultMatrix.getRowsCount());
//        assertEquals(expectedMatrix.getColsCount(), resultMatrix.getColsCount());
//
//        for (int i=0; i<expectedMatrix.getRowsCount(); i++) {
//            for (int j=0; j<expectedMatrix.getColsCount(); j++) {
//                assertEquals(expectedMatrix.get(i,j), resultMatrix.get(i,j));
//            }
//        }
//    }
}