#include <graphics.h>

#define COLOR(r,g,b) (r|(g<<8)|(b<<16)|15<<24)
int main()
{
 initwindow(640,360); // открыть графическое окно 640 на 360 пикселей 
// закрываем графическое окно
 return 0;
}
