import org.example.ListUtils;
import org.example.ListUtils2;
import org.example.ListUtils3;
import org.example.ListUtils4;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;


import java.util.Arrays;
import java.util.List;

    public class TestListUtils {

        @Test
        public void testFindCommonElements() {
            List<Integer> list1 = Arrays.asList(1, 2, 3, 4);
            List<Integer> list2 = Arrays.asList(5, 6, 7, 2);
            List<Integer> result = ListUtils.between(list1, list2);
            assertEquals(Arrays.asList(2), result);


            // Тест при нулевом значении
            assertThrows(IllegalArgumentException.class, () -> {
                ListUtils.between(null, list2);
            });

        }



        @Test
        public void testFindUniqueElements() {
            // Тест с двумя списками, имеющими общие элементы
            List<Integer> list3 = Arrays.asList(1, 2, 3, 4);
            List<Integer> list4 = Arrays.asList(3, 4, 5, 6);
            List<Integer> result = ListUtils2.findUniqueElements(list3, list4);
            assertEquals(Arrays.asList(1, 2, 5, 6), result);

            assertThrows(IllegalArgumentException.class, () -> {
                ListUtils2.findUniqueElements(null, list3);
            });
        }

        @Test
        public void testMergeUniqueElements() {
            // Тест с двумя списками, имеющими общие и уникальные элементы
            List<Integer> list5 = Arrays.asList(1, 2, 3);
            List<Integer> list6 = Arrays.asList(3, 4, 5);

            List<Integer> result = ListUtils3.mergeUniqueElements(list5, list6);
            assertEquals(Arrays.asList(1, 2, 3, 4, 5), result);

            assertThrows(IllegalArgumentException.class, () -> {
                ListUtils3.mergeUniqueElements(null, list6);
            });
        }



        @Test
        public void testFilterByPredicate() {
            List<Integer> numbers = Arrays.asList(1, 2, 3, 4, 5);
            List<Integer> result = ListUtils4.filterByPredicate(numbers, n -> n % 2 == 0);
            assertEquals(Arrays.asList(2, 4), result);

        }
        @Test
        public void Test_on_NUll(){
            assertThrows(IllegalArgumentException.class, () -> {
                ListUtils4.filterByPredicate(null,null);
            });
        }
    }


