package org.example;

import java.util.List;

import static org.example.ExamChecker.findOwners;
import static org.example.ListPrinter.print;

public class Main {
    public static void main(String[] args) {
        System.out.println("Задание 1: ");
        List<String> students = List.of("Ivanov top", "Petrov top", "Sidorov bottom");
        List<Integer> queries = List.of(1, 3);

        List<String> output = findOwners(students, queries);

        for (String owner : output) {
            System.out.println(owner);
        }

        System.out.println("\nЗадание 2:");
        String output1 = print(output, ',');
        System.out.println(output1);
    }
}
