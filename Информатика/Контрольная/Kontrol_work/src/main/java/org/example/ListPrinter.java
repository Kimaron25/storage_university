package org.example;

import java.util.List;

public class ListPrinter {

    public static <T> String print(List<T> input, char delimiter) {
        if (input == null || input.isEmpty()) {
            return " ";
        }

        StringBuilder result = new StringBuilder();
        for (int i = 0; i < input.size(); i++) {
            result.append(input.get(i));
            if (i < input.size() - 1) {
                result.append(delimiter);
            }
        }
        return result.toString();
    }
}
