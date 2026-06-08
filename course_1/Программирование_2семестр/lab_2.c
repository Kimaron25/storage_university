#include <stdio.h>
#define N 10

void nole(){
    int n;
    scanf("%d",&n );
    if(n!=0){
        nole();
    }
    if (n>0){
        printf("%d\n",n);
    }
}

void peremestitel(int A[] , int i){
    if(i<N){
        if(A[i]<0){
        printf("%4d",A[i]);
        }
        peremestitel(A,i+1);
        if (A[i]>0){
        printf("%4d",A[i]);
        }
    }
}

int dvoichniy(int x ){
    if( x>0){
        dvoichniy(x/2);
        printf("%d", x%2 );
    }
}

int main (){
    int A[]= {5,6,-1,6,7,1,7,-5,8,9};
    // nole();
    peremestitel(A,0);
    printf("\n");
    dvoichniy(5);
    return 0;
}