package Classes;
import java.awt.*;

public class Line extends Figure {
    private static int createdCount = 0;
    private static int existingCount = 0;

    protected double x2, y2;
    protected double length;

    public Line() {
        super();
        this.x2 = x + Math.random() * 100;
        this.y2 = y + Math.random() * 100;
        updateLength();
        createdCount++;
        existingCount++;
    }

    public Line(double x1, double y1, double x2, double y2, Color color) {
        super(x1, y1, color);
        this.x2 = x2;
        this.y2 = y2;
        updateLength();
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

    protected void updateLength() {
        this.length = Math.sqrt(Math.pow(x2 - x,2) + Math.pow(y2 - y,2));
    }

    public double getLength() { return length; }

    public void move(int width, int height) {
        x += dx;
        y += dy;
        x2 += dx;
        y2 += dy;

        if (x < 0 || x > width || x2 < 0 || x2 > width) dx = -dx;
        if (y < 0 || y > height || y2 < 0 || y2 > height) dy = -dy;

        updateLength();
    }

    @Override
    public void draw(Graphics g) {
        g.setColor(color);
        g.drawLine((int)x, (int)y, (int)x2, (int)y2);
    }
    @Override
    public String getDescription() {
        return "Line: length=" + String.format("%.1f", length);
    }
}
