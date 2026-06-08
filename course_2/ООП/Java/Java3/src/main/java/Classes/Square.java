package Classes;
import java.awt.*;

public class Square extends Line {
    private static int createdCount = 0;
    private static int existingCount = 0;

    protected double size;
    private double dx, dy;

    public Square() {
        super();
        this.size = length;
        this.x2 = x + size;
        this.y2 = y + size;
        updateLength();
        dx = Math.random() * 4 - 2;
        dy = Math.random() * 4 - 2;
        createdCount++;
        existingCount++;
    }

    public Square(double x, double y, double size, Color color) {
        super(x, y, x + size, y + size, color);
        this.size = size;
        updateLength();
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

    public double getPerimeter() { return 4 * size; }
    public double getArea() { return size * size; }

    public void move(int width, int height) {
        x += dx;
        y += dy;
        x2 = x + size;
        y2 = y + size;
        updateLength();

        if (x < 0 || x + size > width) dx = -dx;
        if (y < 0 || y + size > height) dy = -dy;
    }

    @Override
    public void draw(Graphics g) {
        g.setColor(color);
        g.drawRect((int) x, (int) y, (int) size, (int) size);
    }

    @Override
    public String getDescription() {
        return "Square: side=" + String.format("%.1f", size) +
                ", area=" + String.format("%.1f", getArea()) +
                ", perimeter=" + String.format("%.1f", getPerimeter());
    }
}
