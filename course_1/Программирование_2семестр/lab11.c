#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>

struct tov {
  char FIO[50]; 
  int kol; 
  float kg;} t1;
void input(char *name); // создание нового файла
void print(char *name); // просмотр файла
void app(char *name); // добавление в файл
void find(); // поиск и изменение
void filter_save(char *name);  // Объявление функции


int main(void){ 
  char c;
  while (1){ 
    system("CLS");
    puts("  1 - создание нового файла");
    puts("  2 - просмотр файла");
    puts("  3 - добавление в файл");
    puts("  4 - поиск и изменение ");
    puts("  5 - удаление людей с <10 kg ");
    puts("  0 – выход");
    c=_getch();
    switch(c){ 
      case '1':input("file1.dat");break;
      case '2':print("file1.dat");break;
      case '3':app("file1.dat");break;
      case '4':find();break;
      case '5':filter_save("file1.dat");break;
      case '0':return 0;
      default : puts("неверный режим");
    }
  }
}
void input(char *name){
  char ch;  FILE *tf;
  tf=fopen( name,"ab"); // открытие бинарного файла для записи
  system("CLS");
  printf("\n Ввод студентов \n");
  do{ 
    printf("\n ФИО: "); 
    fgets(t1.FIO,sizeof(t1.FIO),stdin);
    t1.FIO[strcspn(t1.FIO, "\n")] = '\0';
    printf(" количество: "); 
    scanf("%d",&t1.kol);
    fflush(stdin);
    printf(" кг: "); 
    scanf("%f",&t1.kg);
    fflush(stdin);
    fwrite(&t1,sizeof(t1),1,tf); 
    printf("\n Закончить?  y/n  ");
    ch=_getch();
  }
  while (ch != 'y');
  fclose(tf);
}
void print(char *name){ 
  int i; 
  FILE *tf;
  system("CLS");
  tf=fopen (name,"rb"); 
  i=1;
  while (fread(&t1,sizeof(t1),1,tf)){ 
    printf("\n%d ФИО %s \nkol %d \nkg %.1f",i,t1.FIO,t1.kol,t1.kg);
    i++;
  }
  fclose(tf);
  _getch();
}
void app(char *name){ 
  char ch; FILE *tf;
  tf=fopen(name ,"ab"); 
  system("CLS");
  printf("\n  Ввод ФИО \n");
  do{  
    printf("\n ФИО: "); 
    fgets(t1.FIO,sizeof(t1.FIO),stdin);
    t1.FIO[strcspn(t1.FIO, "\n")] = '\0';
    printf(" Количество: "); 
    scanf("%d",&t1.kol);
    fflush(stdin);
    printf(" кг: "); 
    scanf("%f",&t1.kg);
    fflush(stdin);
    fwrite(&t1,sizeof(t1),1,tf);
    printf(" Закончить?  y/n ");
    ch=_getch();
  }
  while (ch != 'y');
  fclose(tf);
}
void find(){ 
  char c,tov[50]; FILE *tf;
  tf=fopen("file1.dat","rb+"); 
  fflush(stdin);  // очистка буфера
  puts(" ФИО для поиска: ");
  fgets(tov, sizeof(tov), stdin);  
  tov[strcspn(tov, "\n")] = '\0';  
  
  while (fread(&t1,sizeof(t1),1,tf)){  
    if (strcmp(t1.FIO,tov)==0){   
      printf("\n Найдено: ФИО: %s количество %d кг %f\n",t1.FIO,t1.kol,t1.kg);
      printf("\n Изменить данные? y/n ");
      c=_getch();
        if (c=='y'){  
          printf("\n количество: ");scanf("%d",&t1.kol);fflush(stdin);
          printf("\n кг: ");scanf("%f",&t1.kg);fflush(stdin);
          fseek(tf,-sizeof(t1),1); 
          fwrite(&t1,sizeof(t1),1,tf); 
          fflush(tf);//очистка буферов ввода-вывода
        }
    }
  }
  fclose(tf);
  _getch();
}

void filter_save (char *name){
  FILE *tf,*tempfile;
  tf= fopen(name, "rb");
  tempfile=fopen("temp.dat","wb");
  while(fread(&t1,sizeof(t1),1,tf)){
    if(t1.kg>10){
      fwrite(&t1,sizeof(t1),1,tempfile);
    }
  }
  fclose(tf);
  fclose(tempfile);
  remove(name);
  rename("temp.dat",name);
  _getch();

}
