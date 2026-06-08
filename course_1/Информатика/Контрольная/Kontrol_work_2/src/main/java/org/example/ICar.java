package org.example;

public interface ICar {
    void engineStart();
    void engineStop();
    void refuel(double liters);
    void runningIdle();
    boolean isEngineRunning();
}
