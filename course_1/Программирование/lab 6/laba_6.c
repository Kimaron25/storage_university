#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define size 20

    int main (){
        
        srand(time(NULL));
        int array[size],a=-10,b=10;
        
        for (int i=0; i< size ; i++){
            array[i] = (rand()%21) - 10 ;
        }
        
        for (int i=0; i<size; i++){
            printf("%d ", array[i] );
        }
        printf("\n Positiv numbers : ");
        for (int i=0; i<size; i++){
            if(array[i]>0)
            printf("%d ", array[i] );
            
        }
                
        printf("\n Negative numbers : ");
        for (int i=0; i<size; i++){
            if(array[i]<0)
            printf("%d ", array[i] );
            
        }
        
    }



// #include <stdlib.h>
// #include <stdio.h>
// int main() {
//     int n,result,numer=1;
//     printf("Input number n: ");
//     scanf("%d", &n);

//     if (n <= 0) {
//         printf("The number n must be greater than 0 \n");
//         return 1;
//     }
    
//     int factorial(int number) {
//     result = 1;
//     for (int i = 1; i <= number; i++) {
//         result *= i;
//     }
//     return result;
//     }
    
//     double combination(int n, int i) {
//     return factorial(n) / (factorial(i) * factorial(n - i));
//     }

//     int C[n];
//     for (int i=1; i<=n; i++) {
//         C[i-1]=combination(n, i);
//     }
//     printf("Array of combinations:\n");
//     for (int i=0; i<n; i++) {
//         printf("C[%d] = %d\n", i + 1, C[i]);
//     }

//     return 0;
// }







// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// int main() {
//     srand(time(NULL));
//     float array[20];
//     printf("Array :\n");
//     for (int i=0;i<20; i++) {
//         array[i]=((float)rand() / (float)(RAND_MAX)) * 10;
//         printf("%.2f ", array[i]);
//     }
//     printf("\n");


//     printf("array elements larger than their neighbors on the right and left : \n");
//     for (int i=1; i<19; i++) {
//         if (array[i]>array[i-1] && array[i]>array[i+1]) {
//             printf("%.2f  ", array[i]);
//         }
//     }

//     return 0;
// }
    







// #include <stdio.h>
// #include <string.h>
// #include <ctype.h>

// #include <stdio.h>
// #include <string.h>
// #include <ctype.h>

// int main() {
//     char card[20];
    
//     printf("Number of card: ");
//     fgets(card, sizeof(card), stdin);
    
//     int analyz(const char*card) {
//     int sum = 0;
//     int length = strlen(card);
    
//     for (int i = 0; i < length; i++) {

//         int num = card[length - 1 - i] - '0'; 

//         if (i % 2 == 0) { 
//             sum += num;
//         } 
//         else { 
//             int check = num * 2;
//             if (check > 9) {
//                 check -= 9;
//             }
//             sum += check;
//         }
//     }
//     return sum%10== 0;
// }

//     if (analyz(card)) {
//         printf("\nCard is true");
//     } else {
//         printf("\nCard is false");
//     }

//     return 0;
// }