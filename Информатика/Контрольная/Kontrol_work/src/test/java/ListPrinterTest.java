import org.example.ListPrinter;
import org.junit.jupiter.api.Test;
import java.util.List;
import static org.junit.jupiter.api.Assertions.assertEquals;

public class ListPrinterTest {

    @Test
    public void testPrint() {
        List<String> strings = List.of("Apple", "Banana", "Cherry");
        String result = ListPrinter.print(strings, ',');
        assertEquals("Apple,Banana,Cherry", result);

    }
}
