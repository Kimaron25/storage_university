package org.example;

public interface IEngine {
    boolean isRunning();
    void consume(double liters);
    void start();
    void stop();
}