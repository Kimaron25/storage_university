package org.example;

import java.util.ArrayList;
import java.util.List;

public class ListUtils2 {
    public static <T> List<T> findUniqueElements(List<T> list3, List<T> list4) {
        if (list3 == null || list4 == null) {
            throw new IllegalArgumentException("Input lists isn't null");
        }

        List<T> uniqueElements = new ArrayList<>();

        for (T element : list3) {               // Добавление элементов из первого списка, которые отсутствуют во втором
            if (!list4.contains(element)) {
                uniqueElements.add(element);
            }
        }
        for (T element : list4) {               //Добавляем элементы из второго списка в первый
            if (!list3.contains(element)) {
                uniqueElements.add(element);
            }
        }
        return uniqueElements;
    }
}
