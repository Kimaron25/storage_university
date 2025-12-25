package org.example;

import java.util.List;
import static org.example.ListUtils.between;
import static org.example.ListUtils2.findUniqueElements;
import static org.example.ListUtils3.mergeUniqueElements;
import static org.example.ListUtils4.filterByPredicate;

public class Main {
    public static void main(String[] args) {

        System.out.println("Задание 1\n");
        List<Integer> list1 = List.of(144, 288, 8, 77);
        List<Integer> list2 = List.of(8, 77, 5, 6);

        List<Integer> common = between(list1, list2);
        System.out.println(common);

        System.out.println("\nЗадание 2\n");


        List<Integer> list3 = List.of(1, 2, 3, 4);
        List<Integer> list4 = List.of(3, 4, 5, 6);

        List<Integer> unique = findUniqueElements(list3, list4);
        System.out.println(unique);

        System.out.println("\nЗадание 3\n");

        List<Integer> list5 = List.of(1, 2, 3);
        List<Integer> list6 = List.of(3, 4, 5);

        List<Integer> mega = mergeUniqueElements(list5, list6);
        System.out.println(mega);



        System.out.println("\nЗадание 4\n");
        List<Integer> numbers = List.of(1, 2, 3, 4, 5);
        List<Integer> evenNumbers = filterByPredicate(numbers, n -> n % 2 == 0);
        System.out.println(evenNumbers);
    }
}