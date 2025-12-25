#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include <conio.h>
#include <time.h>

#define N 100
#define M 800
#define L 20 

void snezhinka(int x, int y, int r, int c) {
    setcolor(c);
    moveto(x, y - r);
    for (int j = 1; j <= L + 20; j++) {
        putpixel(x + j - 10, y, c);
    }

    for (int i = 0; i <= L * 2; i++) {
        putpixel(x + L / 2, y + i - (2 * L / 2), c);
    }

    for (int i = 0; i <= L; i++) {
        putpixel(x + i, y + i - (L / 2), c);
    }

    for (int i = 0; i <= L; i++) {
        putpixel(x + i, y - i + L / 2, c);
    }
}

void chernaya(int x, int y, int r) {
    setcolor(0);
    moveto(x, y - r);
    for (int j = 1; j <= L + 20; j++) {
        putpixel(x + j - 10, y, 0);
    }

    for (int i = 0; i <= L * 2; i++) {
        putpixel(x + L / 2, y + i - (2 * L / 2), 0);
    }

    for (int i = 0; i <= L; i++) {
        putpixel(x + i, y + i - (L / 2), 0);
    }

    for (int i = 0; i <= L; i++) {
        putpixel(x + i, y - i + L / 2, 0);
    }
}

int main() {
    int x[N], y[N], r[N], c[N];
        initwindow(M, M);
    srand(time(NULL));
    
 
    for (int i = 0; i < N; i++) {
        r[i] = (rand() % 20) + 10; 
        x[i] = rand() % M;
        y[i] = rand() % (M / 2); 
        c[i] = rand() % 15 + 1;
    }
    
    do {        
        for (int i = 0; i < N; i++) {
      
            chernaya(x[i], y[i], r[i]);

           
            y[i] += 5; 
            
        
            if (y[i] > M) {
                y[i] = rand() % (M / 2); 
                x[i] = rand() % M; 
                c[i] = rand() % 15 + 1;
            }

            snezhinka(x[i], y[i], r[i], c[i]);
        }
        
        delay(50); 
        
    } while (!kbhit()); 

    getch();
    closegraph(); 
    return 0;
}

