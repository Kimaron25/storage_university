package org.example;


interface Animal {
    void speak();
}

class Dog implements Animal {
    public void speak() {
        System.out.println("Гав!");
    }
}

class Cat implements Animal {
    public void speak() {
        System.out.println("Мяу!");
    }
}

class Bird implements Animal {
    public void speak() {
        System.out.println("Чирик!");
    }
}

class AnimalFactory {
    public static Animal createAnimal(String type) {
        switch (type.toLowerCase()) {
            case "dog":
                return new Dog();
            case "cat":
                return new Cat();
            case "bird": // ДОБАВЛЕННО для задания
                return new Bird();
            default:
                throw new IllegalArgumentException("Неизвестный тип животного: " + type);
        }
    }
}

public class AnimalFactoryTask {
    public static void main(String[] args) {
        System.out.println("=== ЗАДАНИЕ 1: Фабрика животных с птицами ===");
        System.out.println("Демонстрация работы фабрики:");

        Animal dog = AnimalFactory.createAnimal("dog");
        Animal cat = AnimalFactory.createAnimal("cat");

        dog.speak(); // Гав!
        cat.speak(); // Мяу!

        Animal bird = AnimalFactory.createAnimal("bird");
        bird.speak(); // Чирик!

        System.out.println("\n=== Все животные в массиве ===");
        Animal[] animals = {
                AnimalFactory.createAnimal("dog"),
                AnimalFactory.createAnimal("cat"),
                AnimalFactory.createAnimal("bird") // Легко добавили
        };

        for (Animal animal : animals) {
            animal.speak();
        }

        System.out.println("\nЗадание выполнено: добавлен класс Bird и модифицирована фабрика!");
        System.out.println("Клиентский код остался прежним - мы просто используем createAnimal(\"bird\")");
    }
}