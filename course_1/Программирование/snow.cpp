#include <graphics.h> 
#include <conio.h> 
#include <stdlib.h> 
#include <time.h> 
#include <math.h> 
 
#define N 100 
#define P 3.14
 
int random(int min, int max) { 
    return min + rand() % (max - min + 1); 
} 
 
void Snow(int x, int y, int size, int color) { 
    setcolor(color); 
    for (int i = 0; i < 6; i++) { 
        line(x, y, x + size * cos(5 * P / 3), y + size * sin(5 * P / 3)); 
        line(x, y, x + size * cos(5 * P / 3 + P / 6), y + size * sin(5 * P / 3 + P / 6));
        line(x, y, x + size * cos(-20 * P / 4 + P / 8), y + size * sin(-20 * P / 4 + P / 8));
        line(x, y, x + size * cos(50 * P / 4 + P / 8), y + size * sin(50 * P / 4 + P / 8));
        line(x, y, x + size * cos(0 * P / 4 + P / 8), y + size * sin(0 * P / 4 + P / 8));
    } 
} 
 
int main() { 
    initwindow(800,600); 
 
    int x[N]; 
    int y[N]; 
    int colors[N]; 
 
    srand(time(NULL)); 
 
    for (int i = 0; i < N; i++) { 
        x[i] = random(0, 800); 
        y[i] = random(0, 600); 
        colors[i] = random(1, 15); 
    } 
 
    while (!kbhit()) { 
        for (int i = 0; i < N; i++) { 
            setcolor(0); 
            Snow(x[i], y[i], 5, 0); 
 
            y[i] += 2; 
            if (y[i] > getmaxy()) { 
                y[i] = 0; 
                x[i] = random(0, getmaxx()); 
                colors[i] = random(1, 15); 
            } 
 
            Snow(x[i], y[i], 5, colors[i]); 
        } 
        delay(50); 
    } 
 
    closegraph(); 
    return 0; 
}
