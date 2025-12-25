package org.example;

interface Enemy {
    void attack();
    void takeDamage();
}

class Goblin implements Enemy {
    public void attack() {
        System.out.println("Гоблин атакует кривым ножом!");
    }

    public void takeDamage() {
        System.out.println("Гоблин кричит от боли!");
    }
}

class Orc implements Enemy {
    public void attack() {
        System.out.println("Орк размахивает огромной дубиной!");
    }

    public void takeDamage() {
        System.out.println("Орк рычит и становится еще злее!");
    }
}

class Dragon implements Enemy {
    public void attack() {
        System.out.println("Дракон извергает пламя!");
    }

    public void takeDamage() {
        System.out.println("Дракон ревет и взмывает в небо!");
    }
}

class EnemyFactory {
    public static Enemy createEnemy(String type) {
        switch (type.toLowerCase()) {
            case "goblin":
                return new Goblin();
            case "orc":
                return new Orc();
            case "dragon": // ДОБАВЛЕННО для задания
                return new Dragon();
            default:
                throw new IllegalArgumentException("Неизвестный тип врага: " + type);
        }
    }
}

class Game {
    void spawnEnemy(String type) {
        Enemy enemy = EnemyFactory.createEnemy(type); // Используем фабрику
        System.out.print("В игре появился: ");
        enemy.attack();

        System.out.print("Игрок атакует - ");
        enemy.takeDamage();
        System.out.println();
    }

    void spawnEnemyOldWay(String type) {
        System.out.print("[СТАРЫЙ СПОСОБ] ");
        if (type.equals("goblin")) {
            Enemy enemy = new Goblin();
            enemy.attack();
        } else if (type.equals("orc")) {
            Enemy enemy = new Orc();
            enemy.attack();
        }
    }
}

public class GameRefactoringTask {
    public static void main(String[] args) {
        System.out.println("=== ЗАДАНИЕ 2: Рефакторинг игры с фабрикой ===");
        System.out.println("Демонстрация рефакторинга:\n");

        Game game = new Game();

        System.out.println("1. Старый подход (без фабрики):");
        game.spawnEnemyOldWay("goblin");
        game.spawnEnemyOldWay("orc");

        System.out.println("\n2. Новый подход (с фабрикой):");

        game.spawnEnemy("goblin");
        game.spawnEnemy("orc");

        game.spawnEnemy("dragon");

        System.out.println("\n3. Прямая работа с фабрикой:");
        Enemy[] enemies = {
                EnemyFactory.createEnemy("goblin"),
                EnemyFactory.createEnemy("orc"),
                EnemyFactory.createEnemy("dragon") // Легко добавили
        };

        System.out.println("Армия врагов атакует:");
        for (Enemy enemy : enemies) {
            enemy.attack();
        }

        System.out.println("\n=== ИТОГ ===");
        System.out.println("✓ Создана фабрика EnemyFactory");
        System.out.println("✓ Класс Game использует фабрику вместо if-else");
        System.out.println("✓ Добавлен новый враг Dragon");
        System.out.println("✓ Для добавления новых врагов теперь нужно:");
        System.out.println("  1. Создать новый класс (например, Skeleton)");
        System.out.println("  2. Добавить одну строку в фабрику");
        System.out.println("  3. Всё! Класс Game менять не нужно");
    }
}