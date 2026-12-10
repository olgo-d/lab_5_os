#define _POSIX_C_SOURCE 200809L

#include "command.h"

#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef float (*SinIntegralFn)(float, float, float);
typedef int (*GCFFn)(int, int);

typedef struct {
    void *handle;
    SinIntegralFn sin_integral;
    GCFFn gcf;
    int number;
} Library;

static int load_library(Library *library, int number) {
    if (library == NULL) {
        return -1;
    }

    const char *path = number == 1 ? "./build/libimpl1.so" : "./build/libimpl2.so";

    void *handle = dlopen(path, RTLD_NOW);
    if (handle == NULL) {
        fprintf(stderr, "dlopen: %s\n", dlerror());
        return -1;
    }

    dlerror();
    void *sin_symbol = dlsym(handle, "SinIntegral");
    const char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "dlsym SinIntegral: %s\n", error);
        if (dlclose(handle) != 0) {
            fprintf(stderr, "dlclose: %s\n", dlerror());
        }
        return -1;
    }

    dlerror();
    void *gcf_symbol = dlsym(handle, "GCF");
    error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "dlsym GCF: %s\n", error);
        if (dlclose(handle) != 0) {
            fprintf(stderr, "dlclose: %s\n", dlerror());
        }
        return -1;
    }

    SinIntegralFn sin_integral = NULL;
    GCFFn gcf = NULL;
    memcpy(&sin_integral, &sin_symbol, sizeof(sin_integral));
    memcpy(&gcf, &gcf_symbol, sizeof(gcf));

    library->handle = handle;
    library->sin_integral = sin_integral;
    library->gcf = gcf;
    library->number = number;
    return 0;
}

static int unload_library(Library *library) {
    if (library == NULL || library->handle == NULL) {
        return 0;
    }

    if (dlclose(library->handle) != 0) {
        fprintf(stderr, "dlclose: %s\n", dlerror());
        return -1;
    }

    library->handle = NULL;
    library->sin_integral = NULL;
    library->gcf = NULL;
    return 0;
}

static int switch_library(Library *library) {
    int next_number = library->number == 1 ? 2 : 1;

    if (unload_library(library) != 0) {
        return -1;
    }

    if (load_library(library, next_number) != 0) {
        return -1;
    }

    printf("Переключено на реализацию %d.\n", library->number);
    return 0;
}

int main(void) {
    char line[256];
    Command command;
    Library library = {0};

    if (load_library(&library, 1) != 0) {
        return 1;
    }

    puts("Программа 2. Библиотека загружается во время выполнения.");
    puts("Начальная реализация: 1.");
    print_help(1);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (parse_command(line, &command) != 0) {
            puts("Ошибка: неверная команда.");
            continue;
        }

        if (command.type == COMMAND_SWITCH) {
            if (switch_library(&library) != 0) {
                return 1;
            }
        } else if (command.type == COMMAND_INTEGRAL) {
            float result = library.sin_integral(command.a, command.b, command.e);
            if (isnan(result)) {
                puts("Ошибка: требуется A <= B и e > 0.");
            } else {
                printf("Результат: %.6f\n", result);
            }
        } else if (command.type == COMMAND_GCF) {
            int result = library.gcf(command.x, command.y);
            if (result < 0) {
                puts("Ошибка: A и B должны быть натуральными числами.");
            } else {
                printf("Результат: %d\n", result);
            }
        }
    }

    int status = 0;
    if (ferror(stdin)) {
        perror("Ошибка чтения stdin");
        status = 1;
    }

    if (unload_library(&library) != 0) {
        status = 1;
    }

    return status;
}
