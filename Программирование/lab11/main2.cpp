

#include <stdlib.h>
#include <graphics.h>
#include <math.h>
 int(main)(){
	initwindow(800,800);
	float x=400;
	float y=400;
	float l=396,m=400;
	line(0,400,800,400);
	line(400,0,400,800);

	line(400,0,385,15);
	line(400,0,415,15);
	
	
	line(800,400,785,385);
	line(800,400,785,415);
	
	outtextxy ( 785, 420 , ( char* ) "x" );
	outtextxy ( 385, 17 , (  char* ) "y" );
	outtextxy ( 385, 408, ( char* ) "0" );


	for(int i = 0 ; i <= 400 ; i++){
		x++;
		putpixel(x, 440-(sqrt(x-2)*2), 2);
	}
	
	for(int i = 0 ; i <= 400 ; i++){
		m++;
		putpixel(m, l , 2);
	}

	setfillstyle ( 1, 14 );	
	floodfill (790, 395, 2);
	
	getch();
	closegraph();
	return 0;
}

