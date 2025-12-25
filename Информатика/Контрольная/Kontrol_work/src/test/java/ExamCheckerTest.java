import org.example.ExamChecker;
import org.junit.jupiter.api.Test;
import java.util.List;
import static org.junit.jupiter.api.Assertions.assertEquals;

public class ExamCheckerTest {

    @Test
    public void testFindOwners() {
        List<String> students1 = List.of("Ivanov top", "Petrov top", "Sidorov bottom");
        List<Integer> queries1 = List.of(1, 3);
        List<String> expected1 = List.of("Petrov", "Sidorov");
        assertEquals(expected1,ExamChecker.findOwners(students1,queries1));
    }
}