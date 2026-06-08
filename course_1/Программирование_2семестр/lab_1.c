// #include <stdio.h>
// #include <math.h>
// #include <stdlib.h>

// double cosinus(double x, double e );

// void _ (){
//     printf("\n__________________________\n");
// }
// int easter(int year){
//     int a = year%19;
//     int b = year%4;
//     int c= year %7;
//     int d = (19*a + 15) %30;
//     int e = (2*b+4*c+6*d+6)%7;
//     int f = d + e;
//     return f;
// }

// double step (double x, int n){
//     double c=1;
//     for (int i=1 ; i<=abs(n);i++){
//         c*=x;
//     }

//     if(n<0){
//         c=1/c;
//     }

//     return c;
// }

// double factorial(int a){
//     int c = 1;
//     for(int i = 1 ; i<=a; i++){
//         c*=i;
//     }
//     return c;
// }


// double cosinus(double x, double e ){
//     int k = 0;
//     double d, s;
//     while (31.416 < x) {
//         x = x - 31.416;
//     }
//     while (x < -31.416) {
//         x = x + 31.416;
//     }
 
//     s = 1;
//     d = 1;
//     while (e < fabs(d)) {
//         k = k + 1;
//         d = (-d) * x * x / ((2 * k - 1) * (2 * k));
//         s = s + d;
//     }
 
//     return s ;
// }






// int main (){
// int k = 0;
// double x, e, d, s;
//     int year  = 2025;
//     int f = easter(year);
//     int eps = 0;
//     if(f>26){
//         f-=26;
//         printf("celebration easter on April  %d",f);
//     }
//     else{
//         f+=4;
//         printf("celebration easter on April %d",f);
//     }
//     printf("\n");

//     printf("Deegre of number : %.2f",step(2,0));


//     _();
//     printf("x = ");
//     scanf("%lf", &x);
//     printf("e = ");
//     scanf("%lf", &e);
//     printf("cos() = %lf", cosinus(x,e));
// }

