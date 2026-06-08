package org.example;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;

public class ListUtils3 {

    public static <T> List<T> mergeUniqueElements(List<T> list5, List<T> list6) {
        if (list5 == null || list6 == null) {
            throw new IllegalArgumentException("Input lists isn't null");
        }
        HashSet<T> uniqueElements = new HashSet<>(list5);
        uniqueElements.addAll(list6);

        return new ArrayList<>(uniqueElements);
    }
}



