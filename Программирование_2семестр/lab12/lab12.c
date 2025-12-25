#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "function.h"
#include "function.c"
#define N 10000


int main (){
    srand(time(NULL));
    int *a;
    a = (int*)malloc(N*sizeof(int));
    for(int i=0; i<N ; i++){
        a[i]=rand();
    }
    for(int i=0; i<N; i++){
        printf("%d ",a[i]);
    }
    printf("\n");
    double t1= timer(InsertionSort,a,N);
    printf("После сортировки \n");
    for(int i = 0; i<N; i++){
        printf("%d ",a[i]);
    }
    printf("\n");


    
    int *b;
    b = (int*)malloc(N*sizeof(int));
    for(int i=0; i<N ; i++){
        b[i]=rand();
    }
    for(int i=0; i<N; i++){
        printf("%d ",b[i]);
    }
    printf("\n");
    double t2= timer(BubleSort,a,N);
    printf("После сортировки \n");
    for(int i = 0; i<N; i++){
        printf("%d ",b[i]);
    }
    printf("\n");


    

    int *c;
    c = (int*)malloc(N*sizeof(int));
    for(int i=0; i<N ; i++){
        c[i]=rand();
    }
    for(int i=0; i<N; i++){
        printf("%d ",c[i]);
    }
    printf("\n");
    double t3= timer(ShakerSort,a,N);
    printf("После сортировки \n");
    for(int i = 0; i<N; i++){
        printf("%d ",c[i]);
    }
    printf("\n");


    printf("%f",t3);
    printTableHeader22();
    printTableRow22(N, t1,t2, t3);
    printTableFooter22();


    free(c);
    free(b);
    free(a);
    return 0;

}