#include <stdio.h>
#include "../shared.h"

int main(void) {
    printf("Программа №1: библиотека подключена на этапе линковки (реализация 1)\n");
    printf("Команды: \"1 A deltaX\" — Derivative, \"2 K\" — Pi. Для выхода: Ctrl+D\n");

    int cmd;
    while (scanf("%d", &cmd) == 1) {
        if (cmd == 1) {
            float A, deltaX;
            if (scanf("%f %f", &A, &deltaX) != 2) {
                printf("Ожидались аргументы: A deltaX\n");
                return 1;
            }
            printf("Derivative(%g, %g) = %g\n", A, deltaX, Derivative(A, deltaX));
        } else if (cmd == 2) {
            int K;
            if (scanf("%d", &K) != 1) {
                printf("Ожидался аргумент: K\n");
                return 1;
            }
            printf("Pi(%d) = %g\n", K, Pi(K));
        } else {
            printf("Неизвестная команда\n");
        }
    }
    return 0;
}
