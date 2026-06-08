import org.example.MyClass;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

public class test {

    @Test
    public void testGetEvenIndexes() {
        assertArrayEquals(new int[]{1, 3}, MyClass.getEvenIndexes(new int[]{1, 2, 3, 4}));
        assertArrayEquals(new int[]{}, MyClass.getEvenIndexes(new int[]{1, 3, 5}));
        assertThrows(NullPointerException.class, () -> MyClass.getEvenIndexes(null));
    }
    @Test
    public void testGetCountAbsGreaterThanMax() {
        assertEquals(1, MyClass.getCountAbsGreaterThanMax(new int[]{1, -10, 3, 4}));
        assertEquals(0, MyClass.getCountAbsGreaterThanMax(new int[]{}));
        assertThrows(NullPointerException.class, () -> MyClass.getCountAbsGreaterThanMax(null));
    }
    @Test
    public void testGetAvgGreaterThanZero() {
        assertEquals(4, MyClass.getAvgGreaterThanZero(new int[]{1, 3, -5, 8}));
        assertEquals(0, MyClass.getAvgGreaterThanZero(new int[]{}));
        assertThrows(NullPointerException.class, () -> MyClass.getAvgGreaterThanZero(null));
    }
    @Test
    public void testDistinct() {
        assertArrayEquals(new int[]{1, 3, 5}, MyClass.distinct(new int[]{1, 1, 3, 5}));
        assertArrayEquals(new int[]{}, MyClass.distinct(new int[]{}));
        assertThrows(NullPointerException.class, () -> MyClass.distinct(null));
    }
    @Test
    public void testGetMinMaxSum() {
        assertEquals(3, MyClass.getMinMaxSum(new int[]{1, 3, -5, 8}));
        assertThrows(IllegalArgumentException.class, () -> MyClass.getMinMaxSum(new int[]{}));
        assertThrows(NullPointerException.class, () -> MyClass.getMinMaxSum(null));
    }

    @Test
    public void testGetElementsGreaterThanZero() {
        assertArrayEquals(new int[]{1, 3, 8}, MyClass.getElementsGreaterThanZero(new int[]{1, 3, -5, 8}));
        assertArrayEquals(new int[]{}, MyClass.getElementsGreaterThanZero(new int[]{}));
        assertThrows(NullPointerException.class, () -> MyClass.getElementsGreaterThanZero(null));
    }

    @Test
    public void testGetRowMax() {
        assertEquals(1, MyClass.getRowMax(new int[][]{{1, 2}, {3, 4}}));
        assertThrows(IllegalArgumentException.class, () -> MyClass.getRowMax(new int[][]{}));
        assertThrows(NullPointerException.class, () -> MyClass.getRowMax(null));
    }

    @Test
    public void testCreateArray() {
        assertArrayEquals(new int[3][3], MyClass.createArray(3));
        assertArrayEquals(new int[0][0], MyClass.createArray(0));
        assertThrows(IllegalArgumentException.class, () -> MyClass.createArray(-1));
    }

    @Test
    public void testSwapRows() {
        int[][] array = {{1, 2}, {3, 4}};
        assertArrayEquals(new int[][]{{3, 4}, {1, 2}}, MyClass.swapRows(array, 0, 1));
        assertThrows(NullPointerException.class, () -> MyClass.swapRows(null, 0, 1));
        assertThrows(IllegalArgumentException.class, () -> MyClass.swapRows(array, -1, 2));
    }

    @Test
    public void testTranspose() {
        int[][] array = {{1, 2, 3}, {4, 5, 6}};
        assertArrayEquals(new int[][]{{1, 4}, {2, 5}, {3, 6}}, MyClass.transpose(array));
        assertThrows(NullPointerException.class, () -> MyClass.transpose(null));
    }
}
