#include <stdio.h>

#define N 9

void vivod_m(float matrix[N][N-1]) {
    printf("Левая часть матрицы: \n");
    for (int i = 0; i < N-1; i++) {
        for (int j = 0; j < N-1; j++) {
            printf("%f ", matrix[i][j]);
        }
        printf("\n");
    }
}

void vivod_m2(float matrix[N][1]) {
    printf("Правая часть матрицы: \n");
    for (int i = 0; i < N-1; i++) {
        printf("%f\n", matrix[i][0]);
    }
}

void make_m(float a[N][N-1], float b[N][1]) {
    for (int i = 0; i < N-1; i++) {
        for (int j = 0; j < N; j++) {
            printf("Введите значение элемента %d в строке %d: ", j, i);
            if (j == N-1) {
                scanf("%f", &b[i][0]);
            }
            else {
                scanf("%f", &a[i][j]);
            }
        }
    }
}

float schet1(float a[N][N-1], float size) {
    if (size == 1) {
        return a[0][0];
    }
    int opr = 0;
    int minus = 1;
    for (int j = 0; j < size; j++) {
        float minor[N][N-1]; // минор: size-1 строк и столбцов
        for (int i = 1; i < size; i++) {
            int col = 0;                    // <- счётчик столбцов минора
            for (int k = 0; k < size; k++) {
                if (k != j) {
                    minor[i-1][col] = a[i][k];
                    col++;
                }
            }
        }
        opr += minus * a[0][j] * schet1(minor, size - 1);
        minus *= -1;
    }
    return opr;
}
float schet2(float a[N][N-1], float b[N][1], int x) {
    float n[N][N-1];
    for (int i = 0; i < N-1; i++) {
        for (int j = 0; j < N; j++) {
            if (j == x) {
                n[i][j] = b[i][0];
            }
            else {
                n[i][j] = a[i][j];
            }            
        }
    }

    
    return schet1(n, N-1);
   
}






int main() {
    
    float otvet[N-1];
    float a[N][N-1];
    float b[N][1];
    make_m(a, b);
    float opr = schet1(a, N-1);
    if (opr == 0) {
        printf("Нет единственного решения\n");
    }
    else {
    printf("Определитель: %f\n", opr);
        
        for (int i = 0; i < N-1; i++) {
            float oprn = schet2(a, b, i);
            otvet[i] = oprn/opr;
            printf("Переменная x%d: %f\n", i+1, otvet[i]);
        }
    }
    
    

    return 0;
}