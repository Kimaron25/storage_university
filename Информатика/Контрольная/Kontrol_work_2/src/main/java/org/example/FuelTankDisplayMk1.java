package org.example;

public class FuelTankDisplayMk1 implements IFuelTankDisplay {
    private final IFuelTank fuelTank;

    public FuelTankDisplayMk1(IFuelTank fuelTank) {
        this.fuelTank = fuelTank;
    }

    @Override
    public double getFillLevel() {
        return fuelTank.getFillLevel();
    }

    @Override
    public boolean isOnReserve() {
        return fuelTank.isOnReserve();
    }

    @Override
    public boolean isComplete() {
        return fuelTank.isComplete();
    }
}
