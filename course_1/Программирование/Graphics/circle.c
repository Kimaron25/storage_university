#include <stdlib.h>
#include <graphics.h>

#define COLOR(r,g,b) (r|(g<<8)|(b<<16)|15<<24)
int main()
{
 initwindow(640,360); // открыть графическое окно 640 на 360 пикселей 
 setcolor(GREEN);	//цвет линий зелёный
 moveto(0,0);         // курсор в точку (0,0)
 lineto(320,180);       // отрезок в точку (320,180)
 lineto(640,0);
 setcolor(YELLOW); // цвет линий желтый
 moveto(0,360);
 lineto(320,180);
 lineto(640,360);
 setcolor(COLOR(255,100,100));   //цвет ярко красный     
  circle (320,180,50);  // окружность
 getch();            
 closegraph();        // закрываем графическое окно
 return 0;
}
