#include <stdlib.h>
#include <graphics.h>

#define N 800
#define Y 800


void menu();
void free();
void klava();
void ramka();
void snegovik();

void snegovik(int x, int y){
	circle(x+800/3,y+800/3,25);
}

void golova(int x, int y){
	circle(x+400,y+400,50);
	line(x+400,y+400,x+400,y+400+15);
	circle(x+400-63,y+400,14);
	circle(x+400+63,y+400,14);
	
	line(x+400,y+400+30,x+400+25,y+400);
	line(x+400,y+400+30,x+400-25,y+400);
	
	circle(x+400+15,y+400-10,7);
	circle(x+400-15,y+400-10,7);
}
void bashka (int x, int y){
  golova(x,y);
}
void ochistka(int x, int y){
  setcolor(0);
  golova(x,y);
  setcolor(15);
  
}


void clear_background(){
  setfillstyle(1, 0);
    floodfill(N/2, N/2, 14  );
}

void ramka(int x, int y, int x1, int y1){
	rectangle(x+133-1,y+80+20,x1+133+220,y1+80-5);
}


void menu(){
  	clear_background();  
  	ramka(0,0,25,0);
  	outtextxy(N/6,N/10,(char*) " ÕÀÎÒÈ×ÍÎÅ ÄÂÈÆÅÍÈÅ '1' ");
  	ramka(0,40,25,40);
	outtextxy(N/6,N/10+40,(char*) " ÄÂÈÆÅÍÈÅ Ñ ÊËÀÂÈÀÒÓĞÛ '2' ");
	ramka(0,80,25,80);
    outtextxy(N/6,N/10+80,(char*) " Âûõîä 'ESC' ");
    
  int ch = getch();
  switch(ch){
	case 50 : {
      	klava();
    	return;
    }
    case 49 : {
    	free();
    	break;
    }
    case 27 : {
      	exit(0);
      	break;
    }
  }
}



void free(){
  clear_background();  
  outtextxy(320,20,(char*) " ÕÀÎÒÈ×ÍÎÅ ÄÂÈÆÅÍÈÅ ");
  
  int x=0;
  int y=0;
  
  int dx=rand()%15;
  int dy=rand()%10;
  
  
  
  while(1){
    if(kbhit()) if(getch()==27) menu();  
	outtextxy(320,20,(char*) " ÕÀÎÒÈ×ÍÎÅ ÄÂÈÆÅÍÈÅ ");  
    bashka(x,y);
    delay(15);
    ochistka(x,y);
    if(y<=-350 || y>=N-465) dy=-dy;
    if(x<=-325 || x>=N-480) dx=-dx;
    
    x+=dx;
    y+=dy;
  }
  
  
  
  
  
}
void klava(){
  clear_background();
  outtextxy(320,20,(char*) " ÄÂÈÆÅÍÈÅ Ñ ÊËÀÂÈÀÒÓĞÛ ");
  setcolor(15);

  
  int x=0;
  int y=0;
  
  int dx=0;
  int dy=0;
  
  
  while(1){
    
    if(kbhit()){
      switch(getch()){
        case 27 : {
          menu();
          break;
        }
        case 72 : {
          dy--;
          break;
        }

        case 75 : {
          dx--;
          break;
        }
        case 77 : {
          dx++;
          break;
        }
        case 80 : {
          dy++;
          break;
        }

      }
    }
    
    
    bashka(x,y);
    delay(15);
    ochistka(x,y);
    
    outtextxy(320,20,(char*) "ÄÂÈÆÅÍÈÅ Ñ ÊËÀÂÈÀÒÓĞÛ");
    if(y<=-350 || y>=N-465) dy=-dy;
    if(x<=-325 || x>=N-480) dx=-dx;
    
    x+=dx;
    y+=dy;
  }

}


int main() {
    initwindow( N,N );
  	menu();
	getch();
    closegraph();
    return 0;
}

