package org.example;

public class Main {
    public static void main(String[] args) {
        System.out.println("Создаем автомобиль с начальным уровнем топлива 20 литров...");
        CarMk1 car = new CarMk1();

        //состояние движка
        System.out.println("Состояние двигателя " + car.isEngineRunning());

        //запуск
        System.out.println("Запуск");
        car.engineStart();
        System.out.println("Состояние двигателя " + car.isEngineRunning());

        //уровень топлива
        System.out.println("Уровень топлива: " + car.fuelTankDisplay.getFillLevel() + " л");
        System.out.println("На резерве " + car.fuelTankDisplay.isOnReserve());
        System.out.println("Состояние бака " + car.fuelTankDisplay.isComplete());

        //работа на холостом ходу
        System.out.println("Работа двигателя на холостом ходу...");
        for (int i = 0; i < 10; i++) { // 10 секунд работы
            car.runningIdle();
        }
        System.out.println("Уровень топлива после работы на холостом ходу: " + car.fuelTankDisplay.getFillLevel() + " л");

        //заправляем
        System.out.println("Заправляем автомобиль на 30 литров...");
        car.refuel(30);
        System.out.println("Уровень топлива: " + car.fuelTankDisplay.getFillLevel() + " л");
        System.out.println("Заполнен бак? " + car.fuelTankDisplay.isComplete());

        //работа автомобиля до резерва
        System.out.println("Симуляция расхода топлива до резерва...");
        car.engineStart();
        while (!car.fuelTankDisplay.isOnReserve()) {
            car.runningIdle();
        }
        System.out.println("Уровень топлива: " + car.fuelTankDisplay.getFillLevel() + " л");
        System.out.println("На резерве? " + car.fuelTankDisplay.isOnReserve());

        //остановка двигателя
        System.out.println("Выключаем двигатель...");
        car.engineStop();
        System.out.println("Состояние двигателя " + car.isEngineRunning());

    }
}