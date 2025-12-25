#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <graphics.h>

void car(int a, int b, int colors) {
    
	setcolor(colors);

    a = a - 75;
    line(a+5, b, a + 125, b);
    circle(a + 30,b + 14,14);
    circle(a + 98,b + 14,14);
    line(a+5,b,a+5, b- 25);
    line(a+5, b - 25, a + 20, b - 25);
    line(a + 20, b - 25, a + 45, b - 50);
    line(a+ 45, b - 50, a + 85, b - 50);
    line(a+85,b-50,a+95,b-25);
    line(a+95,b-25,a+125,b-25);
    line(a+125,b-25,a+125,b);
}

int main() {
	
    int N = 800;
    int M = 600;

    initwindow(N, M);

	again:

    int t = 20;                
    int x = N - 730;    
    int y = M - 550;
    int direction = rand() % 4;
    int Mode = 0;

    srand(time(NULL));

	settextstyle(3, 0, 2); 
    setcolor(WHITE);

	outtextxy(N/2 - 300, M / 2 - 100, "1. Свободное движение объекта");
    outtextxy(N/2 - 300, M / 2, "2. Движение объекта с помощью клавиатуры");
	outtextxy(N/2 - 300, M / 2+ 100, "3. Выход из программы");
 	
    while (1) {

        setcolor(WHITE);

        if (kbhit()) {
        	cleardevice();
            char key = getch();
            switch (key) {
                case '1':
                    Mode = 1;
                    direction = rand() % 4;
                    break;

                case '2': 
                    Mode = 2;
                    break;

                case '3': 
                    closegraph();
                    return 0;
                case 27:
                	goto again;
                	break;
            }
        }

        if (Mode == 1) {
        	cleardevice();
            switch (direction) {
                case 0: 
                    x += t;
                    if (x > N - 60) { 
                        direction = 1;  
                        x = N - 60; 
                    }
                    break;

                case 1: 
                    y += t;
                    if (y > M - 40) { 
                        direction = 2;  
                        y = M - 40; 
                    }
                    break;

                case 2: 
                    x -= t;
                    if (x < 70) { 
                        direction = 3;  
                        x = 70; 
                    }
                    break;

                case 3: 
                    y -= t;
                    if (y < 50) { 
                        direction = 0;  
                        y = 50; 
                    }
                    break;
            }
            if (rand() % 50 == 0) {
                direction = (rand() % 2 == 0) ? direction : (direction + 2) % 4;
            }
            car(x, y, WHITE);
        }
		    if (Mode == 2) {
		        car(x, y, WHITE);
		        if (kbhit()) {
		            char key2 = getch();
		            switch (key2) {
		                case 'd': 
		                    x += t;
		                    if (x > N - 60) 
							x = N - 60;
		                    break;
		                        
		                case 'x': 
		                    y += t;
		                    if (y > M - 40) 
							y = M - 40;
		                    break;
		                        
		                case 's': 
		                    x -= t;
		                    if (x < 70)
		                    x = 70;
		                    break;
		                        
		                case 'e': 
		                    y -= t;
		                    if (y < 50) 
							y = 50;
		                    break;   
		        delay(10);
		            }
		        }
		    }
		delay(50);    
		}
	}



