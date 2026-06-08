package Classes;

import javax.swing.*;
import java.awt.*;

public class PointsApp extends JFrame {
    private tPoint[] points;
    private DrawingPanel drawingPanel;
    private Timer timer;
    private double targetX, targetY;
    private boolean hasTarget = false;

    // Основные фигуры
    private Line line1, line2;
    private Square square1, square2;
    private Rectangle rect1, rect2;
    private Circle circle1;
    private Ellipse ellipse1;
    private Rectangle[] rectArray;

    // Динамический массив из 4 фигур
    private Figure[] figuresArray;

    public PointsApp() {
        setTitle("100 точек");
        setSize(800, 600);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);

        points = new tPoint[100];
        for (int i = 0; i < points.length; i++) {
            double x = Math.random() * 700 + 50;
            double y = Math.random() * 500 + 50;
            points[i] = new tPoint(x, y);
        }

        drawingPanel = new DrawingPanel();
        add(drawingPanel);

        // Инициализация фигур
        line1 = new Line(0, 0, 100, 150, Color.BLUE);
        line2 = new Line(120, 40, 300, 80, Color.GREEN);
        square1 = new Square(200, 200, 80, Color.MAGENTA);
        square2 = new Square(350, 100, 50, Color.ORANGE);
        rect1 = new Rectangle(100, 350, 120, 60, Color.RED);
        rect2 = new Rectangle(400, 200, 50, 140, Color.CYAN);
        circle1 = new Circle(600, 400, 45, Color.PINK);
        ellipse1 = new Ellipse(500, 100, 70, 40, Color.YELLOW);

        rectArray = new Rectangle[3];
        rectArray[0] = new Rectangle(650, 150, 60, 30, Color.BLUE);
        rectArray[1] = new Rectangle(50, 500, 40, 80, Color.GREEN);
        rectArray[2] = new Rectangle(600, 500, 90, 40, Color.RED);

        // Динамический массив с четырьмя фигурами разный классов
        figuresArray = new Figure[4];
        figuresArray[0] = new Square(150, 150, 60, Color.MAGENTA);
        figuresArray[1] = new Rectangle(220, 220, 120, 70, Color.ORANGE);
        figuresArray[2] = new Circle(400, 300, 55, Color.RED);
        figuresArray[3] = new Ellipse(500, 350, 60, 35, Color.GREEN);

        printFiguresInfo();

        // Вывод количества созданных и существующих объектов Rectangle
        System.out.println("Rectangle: created = " + Rectangle.getCreatedCount() +
                ", existing = " + Rectangle.getExistingCount());

        timer = new Timer(16, e -> {
            boolean anyMoving = false;
            for (tPoint point : points) {
                if (hasTarget) {
                    point.moveToTarget();
                    if (point.isMoving()) anyMoving = true;
                } else {
                    point.moveLinearRand(drawingPanel.getWidth(), drawingPanel.getHeight());
                }
            }

            int w = drawingPanel.getWidth();
            int h = drawingPanel.getHeight();

            line1.move(w, h);
            line2.move(w, h);
            square1.move(w, h);
            square2.move(w, h);
            rect1.move(w, h);
            rect2.move(w, h);
            circle1.move(w, h);
            ellipse1.move(w, h);

            if (rectArray != null) {
                for (Rectangle r : rectArray) {
                    r.move(w, h);
                }
            }

            // Движение фигур динамического массива
            if (figuresArray != null) {
                for (Figure f : figuresArray) {
                    if (f != null) {
                        f.moveLinearRand(w, h);
                    }
                }
            }

            if (!anyMoving && hasTarget) hasTarget = false;
            drawingPanel.repaint();
        });
        timer.start();
    }

    private void printFiguresInfo() {
        System.out.println("Длины линий:");
        System.out.println("Line1: " + line1.getLength());
        System.out.println("Line2: " + line2.getLength());

        System.out.println("\nКвадраты:");
        System.out.println("Square1 периметр: " + square1.getPerimeter() + ", площадь: " + square1.getArea());
        System.out.println("Square2 периметр: " + square2.getPerimeter() + ", площадь: " + square2.getArea());

        System.out.println("\nПрямоугольники:");
        System.out.println("Rect1 периметр: " + rect1.getPerimeter() + ", площадь: " + rect1.getArea());
        System.out.println("Rect2 периметр: " + rect2.getPerimeter() + ", площадь: " + rect2.getArea());

        System.out.println("\nДинамический массив прямоугольников:");
        for (int i = 0; i < rectArray.length; i++) {
            System.out.println("RectArray[" + i + "] периметр: " + rectArray[i].getPerimeter()
                    + ", площадь: " + rectArray[i].getArea());
        }

        if (figuresArray != null) {
            System.out.println("\nПериметры фигур динамического массива:");
            for (Figure f : figuresArray) {
                System.out.println(f.getDescription());
            }
        }
    }

    class DrawingPanel extends JPanel {
        public DrawingPanel() {
            addMouseListener(new java.awt.event.MouseAdapter() {
                @Override
                public void mouseClicked(java.awt.event.MouseEvent evt) {
                    targetX = evt.getX();
                    targetY = evt.getY();
                    hasTarget = true;
                    for (tPoint point : points) {
                        point.setTarget(targetX, targetY);
                    }
                    repaint();
                }
            });
        }

        @Override
        protected void paintComponent(Graphics g) {
            super.paintComponent(g);
            g.setColor(Color.WHITE);
            g.fillRect(0, 0, getWidth(), getHeight());

            line1.draw(g);
            line2.draw(g);
            square1.draw(g);
            square2.draw(g);
            rect1.draw(g);
            rect2.draw(g);
            circle1.draw(g);
            ellipse1.draw(g);

            if (rectArray != null) {
                for (Rectangle r : rectArray) {
                    r.draw(g);
                }
            }

            if (figuresArray != null) {
                for (Figure f : figuresArray) {
                    if (f != null) {
                        f.draw(g);
                    }
                }
            }

            for (tPoint point : points) {
                g.setColor(point.getColor());
                g.fillOval((int) point.getX(), (int) point.getY(), 8, 8);
                if (point.isMoving()) {
                    g.setColor(new Color(0, 0, 0, 100));
                    g.drawLine((int) point.getX(), (int) point.getY(), (int) targetX, (int) targetY);
                }
            }

            g.setColor(Color.BLACK);
            g.drawString("100 точек + движущиеся фигуры", 25, 25);
        }
    }
}
