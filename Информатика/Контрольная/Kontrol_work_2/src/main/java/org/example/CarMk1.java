package org.example;

public class CarMk1 implements ICar {
    private final IFuelTank fuelTank;
    private final IEngine engine;
    public final IFuelTankDisplay fuelTankDisplay;

    public CarMk1() {
        this.fuelTank = new FuelTankMk1();
        this.engine = new EngineMk1(fuelTank);
        this.fuelTankDisplay = new FuelTankDisplayMk1(fuelTank);
    }

    public CarMk1(double fuelLevel) {
        this.fuelTank = new FuelTankMk1(fuelLevel);
        this.engine = new EngineMk1(fuelTank);
        this.fuelTankDisplay = new FuelTankDisplayMk1(fuelTank);
    }

    @Override
    public void engineStart() {
        engine.start();
    }

    @Override
    public void engineStop() {
        engine.stop();
    }

    @Override
    public void refuel(double liters) {
        fuelTank.refuel(liters);
    }

    @Override
    public void runningIdle() {
        if (engine.isRunning()) {
            engine.consume(0.0003); // Двигатель потребляет 0.0003 литра/сек при простое
        }
    }

    @Override
    public boolean isEngineRunning() {
        return engine.isRunning();
    }
}
