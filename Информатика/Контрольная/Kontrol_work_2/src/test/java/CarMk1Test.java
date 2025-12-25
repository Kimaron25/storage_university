import org.example.CarMk1;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;


class CarMk1Test {

    @Test
    public void testEngineStartStop() {
        CarMk1 car = new CarMk1();
        assertFalse(car.isEngineRunning());
        car.engineStart();
        assertTrue(car.isEngineRunning());
        car.engineStop();
        assertFalse(car.isEngineRunning());
    }

    @Test
    public void testRefuel() {
        CarMk1 car = new CarMk1();
        car.refuel(40);
        assertEquals(60, car.fuelTankDisplay.getFillLevel());
    }

    @Test
    public void testRunningIdle() {
        CarMk1 car = new CarMk1(10);
        car.engineStart();
        car.runningIdle();
        assertEquals(9.9997, car.fuelTankDisplay.getFillLevel(), 0.0003);
    }

    @Test
    public void testReserveLevel() {
        CarMk1 car = new CarMk1(5);
        assertTrue(car.fuelTankDisplay.isOnReserve());
    }

    @Test
    public void testMaxFuelCapacity() {
        CarMk1 car = new CarMk1();
        car.refuel(45); // 20 + 45 = 65 (больше 60 не может быть)
        assertEquals(60, car.fuelTankDisplay.getFillLevel());
    }
}