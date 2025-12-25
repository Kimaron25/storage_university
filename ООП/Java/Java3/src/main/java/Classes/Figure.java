package Classes;

import java.awt.*;

public abstract class Figure {
    protected double x, y;
    protected Color color;
    protected double dx, dy;

    public Figure() {
        this.x = Math.random() * 700;
        this.y = Math.random() * 500;
        this.color = new Color((int)(Math.random()*256), (int)(Math.random()*256), (int)(Math.random()*256));
        this.dx = Math.random() * 4 - 2;
        this.dy = Math.random() * 4 - 2;
    }

    public Figure(double x, double y, Color color) {
        this.x = x;
        this.y = y;
        this.color = color;
        this.dx = Math.random() * 4 - 2;
        this.dy = Math.random() * 4 - 2;
    }
    public void moveLinearRand(int width, int height) {
        x += dx;
        y += dy;
        if (x < 0 || x > width) dx = -dx;
        if (y < 0 || y > height) dy = -dy;
    }
    public abstract void draw(Graphics g);
    public abstract String getDescription();
}
