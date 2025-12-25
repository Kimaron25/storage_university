import org.example.MatrixUtils;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

public class MatrixUtilsTest {
    @Test
    public void testMirrorHorizontally() {
        Integer[][] input = {
                {1, 2, 3},
                {4, 5, 6}
        };
        Integer[][] expected = {
                {3, 2, 1},
                {6, 5, 4}
        };
        assertArrayEquals(expected, MatrixUtils.mirrorHorizontally(input));
    }

    @Test
    public void testCountMonotonicallyIncreasingRows() {
        Integer[][] input = {
                {1, 2, 3},
                {3, 2, 1},
                {4, 5, 6}
        };
        int expected = 2;
        assertEquals(expected, MatrixUtils.countMonotonicallyIncreasingRows(input));
    }

    @Test
    public void testMaxFromOrderedColumns() {
        Integer[][] input = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };
        Integer expected = 9;
        assertEquals(expected, MatrixUtils.maxFromOrderedColumns(input));
    }

    @Test
    public void testSwapColumns() {
        Integer[][] input = {
                {1, 2, 3},
                {4, 5, 6}
        };
        Integer[][] expected = {
                {2, 1, 3},
                {5, 4, 6}
        };
        assertArrayEquals(expected, MatrixUtils.swapColumns(input, 0, 1));
    }

    @Test
    public void testZeroAboveSecondaryDiagonal() {
        Integer[][] input = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };
        Integer[][] expected = {
                {null, null, 3},
                {null, 5, 6},
                {7, 8, 9}
        };
        assertArrayEquals(expected, MatrixUtils.zeroAboveSecondaryDiagonal(input));
    }

}
