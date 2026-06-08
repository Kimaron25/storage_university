package org.example;

public class EngineMk1 implements IEngine {
    private boolean isRunning;
    private final IFuelTank fuelTank;

    public EngineMk1(IFuelTank fuelTank) {
        this.fuelTank = fuelTank;
        this.isRunning = false;
    }

    @Override
    public boolean isRunning() {
        return isRunning;
    }

    @Override
    public void consume(double liters) {
        if (isRunning) {
            fuelTank.consume(liters); // Расход топлива при работе двигателя
        }
    }

    @Override
    public void start() {
        if (fuelTank.getFillLevel() > 0) {
            isRunning = true;
        }
    }

    @Override
    public void stop() {
        isRunning = false;
    }
}
