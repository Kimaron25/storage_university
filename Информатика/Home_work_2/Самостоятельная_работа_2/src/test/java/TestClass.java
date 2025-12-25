import org.example.Main;
import org.junit.jupiter.api.Test;

import java.io.ByteArrayInputStream;

import static org.junit.jupiter.api.Assertions.*;

public class TestClass {
    @Test
    void testReadData() {
        byte[] data = {0,0,0,3,0,0,0,4,
                0,0,0,1,0,0,0,2,0,0,0,3,0,0,0,4,
                0,0,0,5,0,0,0,6,0,0,0,7,0,0,0,8,
                0,0,0,9,0,0,0,10,0,0,0,11,0,0,0,12};

        ByteArrayInputStream bais = new ByteArrayInputStream(data);

        int[][] expected = {
                {1,2,3,4},
                {5,6,7,8},
                {9,10,11,12}
        };

        int[][] result = assertDoesNotThrow(() -> Main.readData(bais));

        assertEquals(result.length, expected.length);
        for(int i = 0; i < result.length; i++) {
            assertArrayEquals(result[i], expected[i]);
        }
    }

    @Test
    void testCalculateSumArray() {
        int[][] data = {
                {1,2,3,4},
                {5,6,7,8},
                {9,10,11,12}
        };

        int[] expected = {10, 26, 42};

        int[] result = assertDoesNotThrow(() -> Main.calculate(data));

        assertArrayEquals(result, expected);
    }
}
