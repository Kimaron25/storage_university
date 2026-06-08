package org.example;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Predicate;

public class ListUtils4 {
        // Дженерик метод для фильтрации элементов списка по предикату
        public static <T> List<T> filterByPredicate(List<T> list, Predicate<T> predicate) {
            if (list == null || predicate == null) {
                throw new IllegalArgumentException("Input list and predicate cannot be null");
            }

            List<T> filteredList = new ArrayList<>();
            for (T element : list) {
                if (predicate.test(element)) {
                    filteredList.add(element);
                }
            }

            return filteredList;
        }
}

