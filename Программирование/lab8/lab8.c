#include <stdio.h>
#include <math.h>

double f(double x) {
    return x * pow(2 + 3 * x, 1.5);
}

double trapezoidal(double *a_values, double h, int N) {
    double sum = a_values[0] / 2.0 + a_values[N] / 2.0;
    for (int i = 1; i < N; i++) {
        sum += a_values[i];
    }
    return h * sum;
}

double simpson(double *a_values, double h, int N) {
    double sum = a_values[0] + a_values[N];
    for (int i = 1; i < N; i += 2) {
        sum += 4 * a_values[i];
    }
    for (int i = 2; i < N - 1; i += 2) {
        sum += 2 * a_values[i];
    }
    return (h / 3.0) * sum;
}

int main() {
    double a = 0.5;
    double b = 2.5;
    int N_values[] = {10, 100, 1000};

    for (int i = 0; i < 3; i++) {
        int N = N_values[i];
        double h = (b - a) / N;
        double a_values[N + 1];

        for (int j = 0; j <= N; j++) {
            double x = a + j * h;
            a_values[j] = f(x);
        }

        double I1 = trapezoidal(a_values, h, N);
        double I2 = simpson(a_values, h, N);

        printf("N = %d:\n", N);
        printf("integral according to the trapezoid's formula: %.10f\n", I1);
        printf("integral according to the Simps's formula: %.10f\n", I2);
        printf("difference: %.10f\n\n", fabs(I1 - I2));
    }

    return 0;
}