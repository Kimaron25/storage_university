package org.example;

import java.util.ArrayList;
import java.util.Deque;
import java.util.LinkedList;
import java.util.List;

public class ExamChecker {

    public static List<String> findOwners(List<String> students, List<Integer> queries) {
        Deque<String> pile = new LinkedList<>();

        for (String student : students) {
            String[] parts = student.split(" ");
            String name = parts[0];
            String position = parts[1];

            if (position.equals("top")) {
                pile.addFirst(name);
            } else if (position.equals("bottom")) {
                pile.addLast(name);
            }
        }

        List<String> results = new ArrayList<>();
        for (int query : queries) {
            results.add(pile.toArray(new String[0])[query - 1]); // Индексируем с 1
        }

    return results;

    }
}
