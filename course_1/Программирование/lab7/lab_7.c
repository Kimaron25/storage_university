#include <stdio.h>
#include <math.h>

    int main () {
        double a,b,c,x1,x2,h,f;
        int i,j;
        a=2.14;
        b=-4.21;
        c=3.25;
        x1=-4.5;
        x2=-33.5;
        h=0.5;
        
        int numbers = (int)((x1 - x2) / h) + 1;
        double A[numbers];
        // printf("%d",numbers);

        while(x1>=x2){
            A[i]=a*x1*x1*sin(x1)+b*x1+c;
            x1-=h;
            // printf("\n%f ", A[i]);
            i++;
        }
        
        for (i=0; i < numbers-1 ;i++)
            for (j= numbers-2 ;j >= i; j--)
                if(A [j] > A[j+1]){
                    f = A[j];
                    A[j]=A[j+1];
                    A[j+1]=f;
                }
        printf("Упорядоченный масссив:");
        for (i=0;i<numbers;i++)
            printf("\n%f ",A[i]);
        
        return 0;
    }