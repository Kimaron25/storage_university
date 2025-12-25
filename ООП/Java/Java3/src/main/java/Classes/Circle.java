package Classes;
import java.awt.*;

public class Circle extends Figure {
    private static int createdCount = 0;
    private static int existingCount = 0;

    protected double radius;
    private double dx, dy;

    public Circle() {
        super();
        this.radius = 10 + Math.random() * 50;
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;
        createdCount++;
        existingCount++;
    }

    public Circle(double x, double y, double radius, Color color) {
        super(x, y, color);
        this.radius = radius;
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

    public double getArea() { return Math.PI * radius * radius; }
    public double getPerimeter() { return 2 * Math.PI * radius; }

    public void move(int width, int height) {
        x += dx;
        y += dy;

        if (x - radius < 0 || x + radius > width) dx = -dx;
        if (y - radius < 0 || y + radius > height) dy = -dy;
    }

    @Override
    public void draw(Graphics g) {
        g.setColor(color);
        g.drawOval((int)(x - radius), (int)(y - radius), (int)(2*radius), (int)(2*radius));
    }

    @Override
    public String getDescription() {
        return "Circle: radius=" + String.format("%.1f", radius) +
                ", area=" + String.format("%.1f", getArea()) +
                ", perimeter=" + String.format("%.1f", getPerimeter());
    }
}
