#include <stdio.h>
#include <dlfcn.h>

typedef float (*DerivativeFunc)(float, float);
typedef float (*PiFunc)(int);

static const char *lib_paths[] = {"./libimpl1.so", "./libimpl2.so"};

int main(void) {
    int current = 0;
    void *handle = dlopen(lib_paths[current], RTLD_NOW);
    if (!handle) {
        fprintf(stderr, "Не удалось загрузить %s: %s\n", lib_paths[current], dlerror());
        return 1;
    }
    DerivativeFunc deriv = (DerivativeFunc)dlsym(handle, "Derivative");
    PiFunc pi = (PiFunc)dlsym(handle, "Pi");
    if (!deriv || !pi) {
        fprintf(stderr, "Не удалось найти контракты: %s\n", dlerror());
        return 1;
    }

    printf("Программа №2: библиотеки загружаются во время исполнения\n");
    printf("Текущая реализация: %d (%s)\n", current + 1, lib_paths[current]);
    printf("Команды: \"0\" — переключить реализацию, \"1 A deltaX\" — Derivative, \"2 K\" — Pi. Для выхода: Ctrl+D\n");

    int cmd;
    while (scanf("%d", &cmd) == 1) {
        if (cmd == 0) {
            dlclose(handle);
            current = 1 - current;
            handle = dlopen(lib_paths[current], RTLD_NOW);
            if (!handle) {
                fprintf(stderr, "Не удалось загрузить %s: %s\n", lib_paths[current], dlerror());
                return 1;
            }
            deriv = (DerivativeFunc)dlsym(handle, "Derivative");
            pi = (PiFunc)dlsym(handle, "Pi");
            if (!deriv || !pi) {
                fprintf(stderr, "Не удалось найти контракты: %s\n", dlerror());
                return 1;
            }
            printf("Переключено на реализацию %d (%s)\n", current + 1, lib_paths[current]);
        } else if (cmd == 1) {
            float A, deltaX;
            if (scanf("%f %f", &A, &deltaX) != 2) {
                printf("Ожидались аргументы: A deltaX\n");
                return 1;
            }
            printf("Derivative(%g, %g) = %g\n", A, deltaX, deriv(A, deltaX));
        } else if (cmd == 2) {
            int K;
            if (scanf("%d", &K) != 1) {
                printf("Ожидался аргумент: K\n");
                return 1;
            }
            printf("Pi(%d) = %g\n", K, pi(K));
        } else {
            printf("Неизвестная команда\n");
        }
    }

    dlclose(handle);
    return 0;
}
