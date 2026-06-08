package org.example;

public class FuelTankMk1 implements IFuelTank {
    private double fillLevel;
    private boolean isOnReserve;
    private boolean isComplete;

    public FuelTankMk1() {
        this.fillLevel = 20;
        updateStatus();
    }

    public FuelTankMk1(double liters) {
        this.fillLevel = Math.min(60, Math.max(0, liters)); // Максимум 60 литров
        updateStatus();
    }

    private void updateStatus() {
        this.isOnReserve = this.fillLevel <= 5;
        this.isComplete = this.fillLevel == 60;
    }

    @Override
    public double getFillLevel() {
        return Math.round(fillLevel * 100.0) / 100.0; // Точность 2 знака
    }

    @Override
    public boolean isOnReserve() {
        return isOnReserve;
    }

    @Override
    public boolean isComplete() {
        return isComplete;
    }

    @Override
    public void consume(double liters) {
        this.fillLevel = Math.max(0, this.fillLevel - liters);
        updateStatus();
    }

    @Override
    public void refuel(double liters) {
        this.fillLevel = Math.min(60, this.fillLevel + liters);
        updateStatus();
    }
}
