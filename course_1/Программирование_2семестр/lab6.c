#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void Perimetr(int a, int b,int c, int *P) {
    if ( a + b > c && a + c > b && b + c > a){
        *P = a + b + c;
    }
    else 
        printf("ќшибка");
}

void area(int a,int b, int c ,double *S){
    double p =0;
    p = (a+b+c)/2;
    if (a+b>c && a+c>b && b+c>a){
        *S=sqrt(p*(p-a)*(p-b)*(p-c));
    }
    else 
        printf("Error");
}

int factorial(int n){
    if(n>1){
        return n*factorial(n-1);
    }
    return 1;
}

double C(int m ,int n){
    return factorial(n)/(factorial(m)*(factorial(n-m)));
}

double p_m(double p,double q,double *pd,int m, int n){
    *pd = C(m,n)* pow(q,m)*pow(p,n-m);
}

double p_d(double p,double q,double *pd,int m, int n){
    *pd = C(m,n)* pow(p,m)*pow(q,n-m);
}

int main (){
    int a=0;
    int b=0;
    int c=0;
    int P=0;
    int n =0;
    int m=0;
    double S=0;
    double p=0.45;
    double pd=0;
    double pm=0;
    double q=1-p;
    while(1){
    printf("¬ведите три стороны :");
    scanf("%d %d %d",&a,&b,&c);
    if(a<=0||b<=0||c<=0){
        printf("ќшибка все стороны должны быть положительными\n");
        continue;
    }
    if(a+b>c&&a+c>b&&b+c>a){
        break;
    }
    else{
        printf("\nERROR");
    }
    }
    Perimetr(a,b,c,&P);
    area(a,b,c,&S);
    printf("ѕЋќўјƒ№ = %d",P);
    printf("\n");
    printf("ѕ≈–»ћ≈“– = %f",S);
    while(1){
    printf("\n¬ведите общее количество детей n:");
    scanf("%d",&n);
    if(n<=0){
        printf("n>0!");
        continue;
    }
    if(n>=0){
        break;
    }
    else 
        printf("\nERROR");
    }
    while(1){
    printf("\n¬ведите количество m девочек или m мальчиков :");
    scanf("%d",&m);
    if(m>n || m<0){
        printf("m cannot be more than n");
        continue;
    }
    else 
        break;
    }
    p_m(p,q,&pm,m,n);
    printf("%.2f girls",pm);
    p_d(p,q,&pd,m,n);
    printf("\n%.2f mens",pd);
}