// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>


// int main(){
//     int n , m = 0 , k = 0;
//     int* b, *c, *d;
//     srand(time(NULL));

//     printf("Введите размер массива n:");
//     scanf("%d", &n);

//     b = (int *)malloc (n*sizeof(int));
//     if(b==NULL){
//         printf("Ошибка");
//     return 1;
//     }

//     for(int i=0; i<n;i++){
//         b[i]= rand()%101-50;
//     }

//     for(int i=0;i<n;i++){
//         if(b[i]>0){
//             m++;
//         }
//         else if(b[i]<0){
//             k++;
//         }
//     }

//     c = (int *)malloc(m * sizeof(int));
//     d = (int *)malloc(n* sizeof(int));
//     if (c==NULL || d==NULL){
//         printf("Ошибка");
//         return 1;
//     }
//     int Neg=0;
//     int Pos=0;
//     for(int i =0; i<n ; i++){
//         if(b[i]>0){
//             c[Pos++]=b[i];
//         }
//         else if (b[i]<0){
//             d[Neg++]=b[i];
//         }
//     }
//     printf("Исходный массив b ");
//     for(int i = 0 ; i<n ;i++){
//         printf("%d ",b[i]);
//     }
//     printf("\n");

//     printf("\nPositiv massiv ");
//     for(int i =0; i<m;i++){
//         printf("%d ",c[i]);
//     }
//     printf("\nNegativ massiv ");
//     for(int i = 0 ;i<k; i++){
//         printf("%d ",d[i]);
//     }

//     free(b);
//     free(c);
//     free(d);
    
// }


// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// int main () {
//     srand(time(NULL));
//     int n ;
//     float*  a;
//     float** b;

//     printf("N: ");
//     scanf("%d",&n);

//     a= (float *) malloc(n*sizeof(float));
//     if (a==NULL ){
//         return 1;
//     }

//     for(int i =0; i<n; i++){
//         a[i]=((float)rand()/RAND_MAX)*100.0f;
//     }

//     b= (float **)malloc(n*sizeof(float*));
//     if (b==NULL){
//         return 1;
//     }

//     for(int i=0 ;i<n ; i++){
//         b[i] = &a[i];
//     }

//     for(int i = 0 ; i<n-1; i++){
//         for(int j = 0; j<n-i-1 ;j++){
//             if(*b[j]>*b[j+1]){
//                 float* temp = b[j];
//                 b[j] = b[j+1];
//                 b[j+1]=temp;
//             }
//         }
//     }

//     for(int i=0;i<n;i++){
//         printf("%.2f ",a[i]);
//     }
//     printf("\n");
//     for(int i =0; i<n;i++){
//         printf("%.2f ",*b[i]);
//     }

//     free(a);
//     free(b);

// }




// #include <stdio.h>
// #include <stdlib.h>

// int main() {
//     int n;

//     printf("Введите число n: ");
//     if (scanf("%d", &n) != 1) {
//         fprintf(stderr, "Ошибка чтения числа.\n");
//         return 1;
//     }

//     if (n < 2) {
//         printf("Введите число больше или равное 2.\n");
//         return 1;
//     }

//     int *isPrime = (int *)malloc((n + 1) * sizeof(int));
//     if (isPrime == NULL) {
//         fprintf(stderr, "Ошибка выделения памяти\n");
//         return 1;
//     }

//     for (int i = 0; i <= n; i++) {
//         isPrime[i] = 1; 
//     }
//     isPrime[0] = isPrime[1] = 0; 

//     for (int p = 2; p * p <= n; p++) {
//         if (isPrime[p]) {
//             for (int multiple = p * p; multiple <= n; multiple += p) {
//                 isPrime[multiple] = 0; 
//             }
//         }
//     }

    
//     printf("Простые числа от 2 до %d:\n", n);
//     for (int i = 2; i <= n; i++) {
//         if (isPrime[i]) {
//             printf("%d ", i);
//         }
//     }
//     printf("\n");

//     free(isPrime);

//     return 0;
// }





