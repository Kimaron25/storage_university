package Classes;

import java.awt.*;

public class Rectangle extends Square {
    private static int createdCount = 0;
    private static int existingCount = 0;

    protected double width, height;
    private double dx, dy;

    public Rectangle() {
        super();
        this.width = size;
        this.height = size;
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;

        incrementCounts();
    }

    public Rectangle(double x, double y, double width, double height, Color color) {
        super(x, y, Math.max(width, height), color);
        this.width = width;
        this.height = height;
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;

        incrementCounts();
    }

    private void incrementCounts() {
        createdCount++;
        existingCount++;
    }

    public void dispose() {
        if (existingCount > 0) {
            existingCount--;
        }
    }

    public static int getCreatedCount() {
        return createdCount;
    }

    public static int getExistingCount() {
        return existingCount;
    }

    // Обычные методы класса (движение, отрисовка, геттеры и т.д.)

    public double getArea() {
        return width * height;
    }

    public double getPerimeter() {
        return 2 * (width + height);
    }

    public void move(int screenWidth, int screenHeight) {
        x += dx;
        y += dy;

        if (x < 0 || x + width > screenWidth) dx = -dx;
        if (y < 0 || y + height > screenHeight) dy = -dy;
    }

    @Override
    public void draw(Graphics g) {
        g.setColor(color);
        g.drawRect((int) x, (int) y, (int) width, (int) height);
    }

    @Override
    public String getDescription() {
        return "Rectangle: " + (int) width + "x" + (int) height +
                ", area=" + String.format("%.1f", getArea()) +
                ", perimeter=" + String.format("%.1f", getPerimeter());
    }
}
