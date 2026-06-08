package org.example;

import java.util.ArrayList;
import java.util.List;

public class ListUtils {
    //пересечения листов
    public static <T> List<T> between(List<T> list1, List<T> list2) {
        if (list1 == null || list2 == null) {
            throw new IllegalArgumentException("Input cann't be null");
        }

        List<T> Elements = new ArrayList<>();

        for (T element : list2) {
            if (list1.contains(element) && !Elements.contains(element)) {
                Elements.add(element);

            }
        }

        return Elements;
    }
}


