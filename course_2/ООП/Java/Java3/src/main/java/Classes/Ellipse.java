package Classes;
import java.awt.*;

public class Ellipse extends Circle {
    private static int createdCount = 0;
    private static int existingCount = 0;

    protected double ry;
    private double dx, dy;

    public Ellipse() {
        super();
        this.ry = 10 + Math.random() * 50;
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;
        createdCount++;
        existingCount++;
    }

    public Ellipse(double x, double y, double rx, double ry, Color color) {
        super(x, y, rx, color);
        this.ry = ry;
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;
        createdCount++;
        existingCount++;
    }

    @Override
    protected void finalize() throws Throwable {
        existingCount--;
        super.finalize();
    }

    public static int getCreatedCount() { return createdCount; }
    public static int getExistingCount() { return existingCount; }

    public double getArea() { return Math.PI * radius * ry; }

    public void move(int width, int height) {
        x += dx;
        y += dy;

        if (x - radius < 0 || x + radius > width) dx = -dx;
        if (y - ry < 0 || y + ry > height) dy = -dy;
    }

    @Override
    public void draw(Graphics g) {
        g.setColor(color);
        g.drawOval((int)(x - radius), (int)(y - ry), (int)(2*radius), (int)(2*ry));
    }

    @Override
    public String getDescription() {
        return "Ellipse: rx=" + String.format("%.1f", radius) +
                ", ry=" + String.format("%.1f", ry) +
                ", area=" + String.format("%.1f", getArea());
    }
}
