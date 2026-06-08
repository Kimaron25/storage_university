//     // #include <stdio.h>
//     // #include <stdlib.h>

//     // int random(int r ){
//     //     return rand()%7;
//     // }

//     // int main(){
//     //     const M=10,N=20;
//     //     int A[M][N], j,i,k,temp=0;
//     //     for(i=0;i<M;i++)
//     //     for(j=0;j<N;j++)
//     //         A[i][j]=random(1);

//     //     printf("\n Original Matrix: ");
//     //     for(i=0;i<M;i++){   
//     //         printf( "\n");
//     //         for(j=0;j<N;j++) {
//     //         printf(" %d", A[i][j] );
//     //         }
//     //     }
//     //     printf ("\n New Matrix: ");

//     //     for (j = 0; j < N; j++) {
//     //         for (i = 0; i < M - 1; i += 2) { 
//     //             temp = A[i][j]; 
//     //             A[i][j] = A[i + 1][j]; 
//     //             A[i + 1][j] = temp; 
//     //         }
//     //     }
            
//     //     for(i=0;i<M;i++){   
//     //         printf( "\n");
//     //         for(j=0;j<N;j++) {
//     //         printf(" %d", A[i][j] );
//     //         }
//     //     }
//     //     return 0;
//     // }













// // #include <stdio.h>
// // #include <stdlib.h>

// // int main () {
// //     const N=5;
// //     int i,j;
// //     double A[N][N],counter=0,counter1=0,counter2=0,counter3=0,counter4=0,delenie;
// //     for(i=0;i<N;i++){
// //         for(j=0;j<N;j++){
// //             A[i][j]=(float)(rand()%1001) / 100;
// //             }
// //     }

// //     // for(int i=0 ; i<N ; i++ ){
// //     //     printf("  \n");
// //     //     for (int j=0;j<N;j++){
// //     //     printf("   %.2f",A[i][j]);
// //     //     }
// //     // }


// //     for(j=0;j<N;j++){
// //         counter+=A[0][j];
// //     }
// //     printf("\nSumm 1 strochki: \n%.2f\n",counter);

// //     printf("Numbers when number divided by the sum:\n");
// //     for(j=0;j<N;j++){
// //         delenie=A[0][j]/counter;
// //         printf(" %.3f",delenie);

// //     }



// //     for(j=0;j<N;j++){
// //         counter1+=A[1][j];
// //     }

// //     printf("\nSumm 2 strochki: \n%.2f\n",counter1);

// //     printf("Numbers when number divided by the sum:\n");
// //     for(j=0;j<N;j++){
// //         delenie=A[1][j]/counter1;
// //         printf(" %.3f",delenie);

// //     }


// //     for(j=0;j<N;j++){
// //         counter2+=A[2][j];
// //     }

// //     printf("\nSumm 3 strochki: \n%.2f\n",counter2);

// //     printf("Numbers when number divided by the sum:\n");
// //     for(j=0;j<N;j++){
// //         delenie=A[2][j]/counter2;
// //         printf(" %.3f",delenie);

// //     }

// //     for(j=0;j<N;j++){

// //         counter3+=A[3][j];

// //     }

// //     printf("\nSumm 4 strochki: \n%.2f\n",counter3);

// //     printf("Numbers when number divided by the sum:\n");
// //     for(j=0;j<N;j++){
// //         delenie=A[3][j]/counter3;
// //         printf(" %.3f",delenie);
// //     }


// //     for(j=0;j<N;j++){

// //         counter4+=A[4][j];
        
// //     }

// //     printf("\nSumm 5 strochki: \n%.2f\n",counter4);

// //     printf("Numbers when number divided by the sum:\n");
// //     for(j=0;j<N;j++){
// //         delenie=A[4][j]/counter4;
// //         printf(" %.3f",delenie);

// //     }

// //  return 0;

// // }













#include <stdio.h>
#include <stdlib.h>
int main() {
    const N = 4;
    int matrix[N][N];
    int transposed[N][N];
    int i , j ;
    
    for (int i = 0; i < N; i++) {
        printf("\n");
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 2;
            printf("%d ", matrix[i][j]);  
        }
    }
        printf("\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[j][i] = matrix[i][j];
        }
    }

    for (int i = 0; i < N; i++) {
        printf("\n");
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }

    }
    return 0;
}







// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// #define N 3 

// int checkMagicSquare(int square[N][N]) {
//     int sum = 0;
//     for (int j = 0; j < N; j++) {
//         sum += square[0][j]; 
//     }

//     for (int i = 0; i < N; i++) {
//         int rowSum = 0;
//         for (int j = 0; j < N; j++) {
//             rowSum += square[i][j];
//         }
//         if (rowSum != sum) {
//             return 0; 
//         }
//     }

//     for (int j = 0; j < N; j++) {
//         int colSum = 0;
//         for (int i = 0; i < N; i++) {
//             colSum += square[i][j];
//         }
//         if (colSum != sum) {
//             return 0; 
//         }
//     }

//     return 1;
// }

// int main() {
//     srand(time(NULL)); 
//     int counter = 0;
//     int magicSquare[N][N];

//     while (1) {
//         counter++;
        
//         for (int i = 0; i < N; i++) {
//             for (int j = 0; j < N; j++) {
//                 magicSquare[i][j] = rand() % 9 ; 
//             }
//         }

//         if (checkMagicSquare(magicSquare)) {
//             printf("Try : %d ", counter);
//             for (int i = 0; i < N; i++) {
//                 printf("\n");
//                 for (int j = 0; j < N ; j++) {
//                     printf("%d ", magicSquare[i][j]);
//                 }

//             }
//             break; 
//         }
//     }

//     return 0;
// }


// #include <stdio.h>
// #include <stdlib.h>

// int random(int r ){
//     return rand()%r;
// }

// int main(){
    
//     const N=6;
//     int A[N][N], j,i,temp ;
//     for(i=0;i<N;i++)
//     for(j=0;j<N;j++){
//         A[i][j]= rand()%10;
//     }
//     for(i=0;i<N;i+=2){
//         for(j=0;j<N;j++){
//             temp=A[i][j];
//             A[i][j]=A[i+1][j];
//             A[i+1][j]=temp;
//         }
//     }
//     for(i=0;i<N;i++){   
//         printf("\n");
//         for(j=0;j<N;j++) 
//         printf("  %d", A[i][j] );
//     }
    
// }