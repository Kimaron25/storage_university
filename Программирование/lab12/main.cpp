#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include <math.h>
#include <conio.h>
#include <time.h>
#define N 100
#define M 700
#define L 20

const float k= 90 *3.14159268/180;

void snezhinka(int x , int y, int r , int c){
	setcolor(c);
	moveto( x, y-r );
	for(int j = 1 ; j <= L+20; j++){
		putpixel(x+j-10,y,c);
	}
	
	for(int i = 0 ; i <= L*2; i++){
		putpixel(x+L/2,y+i-(2*L/2),c);
	}
	
	for(int i = 0 ; i <= L; i++){
		putpixel(x+i,y+i-(L/2),c);
	}
	
	
	for(int i = 0 ; i <= L; i++){
		putpixel(x+i,y-i+L/2,c);
	}
	
}

 int(main)(){
 	int x[N],y[N],r[N];
	initwindow(800,800);
	do{
		for(int i=0; i<N ;i++){
			r[i]=(rand()%50)+100;
			x[i]=(rand()%800);
			y[i]=(rand()%800);
			snezhinka(x[i], y[i] , r[i], rand()%15+1 );
			delay(30);
		}
		
		
		for(int i =0; i<N ; i++){
			snezhinka(x[i], y[i] , r[i], 0 );
			delay(30);
		}
	}
	while(!kbhit());
	
	
	getch();
	closegraph();
	return 0;
}


