package Classes;
import java.awt.Color;
import java.util.Random;


public class tPoint {
    private double x;
    private double y;
    private Color color;
    private double dx;
    private double dy;
    private boolean isMoving = false;
    private double targetX,targetY;


    public tPoint(){
        this.x = 0.0;
        this.y = 0.0;
        this.color = Color.BLACK;
        this.dx = 0.0;
        this.dy = 0.0;
    }

    public tPoint(double x, double y){
        this.x = x;
        this.y = y;
        this.color = generateRandomColor();
        do {
            dx = Math.random() * 4 - 2;
        } while (dx == 0);
        do {
            dy = Math.random() * 4 - 2;
        } while (dy == 0);
    }

    public double getX(){ return this.x; }
    public double getY(){ return this.y; }
    public Color getColor(){ return this.color; }
    public double getDx() { return this.dx; }
    public double getDy() { return this.dy; }

    public void setX(double x){ this.x = x; }
    public void setY(double y){ this.y = y; }
    public void setColor(Color color) { this.color = color; }
    public void setDx(double Dx) { this.dx = Dx; }
    public void setDy(double Dy){ this.dy = Dy; }

    public void setTarget(double targetX,double targetY){
        this.targetX = targetX;
        this.targetY = targetY;
        this.isMoving = true;

        double distance = Math.sqrt(Math.pow(targetX-x,2)+ Math.pow(targetY - y,2));

        if(distance > 0){
            this.dx = (targetX-x)/distance * 3;
            this.dy = (targetY-y)/distance * 3;
        }
    }

    public void moveToTarget(){
        if(!isMoving) return;
        x+=dx;
        y+=dy;

        double distanceToTarget = Math.sqrt(Math.pow(targetX - x, 2) + Math.pow(targetY - y, 2));

        if(distanceToTarget < 5){
            isMoving = false;
            x = targetX;
            y = targetY;
        }
    }

    public boolean isMoving(){
        return isMoving;
    }

    private Color generateRandomColor() {
        Random rand = new Random();
        return new Color(rand.nextInt(256), rand.nextInt(256), rand.nextInt(256));
    }

    public void moveLinear(int screenWidth, int screenHeight){
        x += dx;
        y += dy;

        if(x < 0 || x >screenWidth){ dx = -dx; }
        if(y < 0 || y >screenHeight){ dy = -dy; }
    }

    public void moveLinearRand(int screenWidth, int screenHeight) {
        x += dx;
        y += dy;

        if (x < 0) {
            x = 0;
            dx = -dx;
        } else if (x > screenWidth) {
            x = screenWidth;
            dx = -dx;
        }

        if (y < 0) {
            y = 0;
            dy = -dy;
        } else if (y > screenHeight) {
            y = screenHeight;
            dy = -dy;
        }
    }
}


