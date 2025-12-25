import org.example.MatrixReflection;
import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;

public class MatrixReflectionTest {

    @Test
    public void testReflectMatrixHorizontally() {
        // Исходная матрица
        int[][] A = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
        };

        // Ожидаемая матрица после отражения
        int[][] expectedB = {
                {7, 8, 9},
                {4, 5, 6},
                {1, 2, 3}
        };

        // Вызов метода отражения
        int[][] actualB = MatrixReflection.reflectMatrixHorizontall(A);

        // Проверка на равенство матриц
        assertArrayEquals(expectedB, actualB);
    }
}