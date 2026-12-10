#include "command.h"
#include "contract.h"

#include <math.h>
#include <stdio.h>

int main(void) {
    char line[256];
    Command command;

    puts("Программа 1. Библиотека подключена на этапе линковки.");
    puts("Используется реализация 1: прямоугольники + алгоритм Евклида.");
    print_help(0);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (parse_command(line, &command) != 0) {
            puts("Ошибка: неверная команда.");
            continue;
        }

        if (command.type == COMMAND_SWITCH) {
            puts("Команда 0 используется только в программе 2.");
        } else if (command.type == COMMAND_INTEGRAL) {
            float result = SinIntegral(command.a, command.b, command.e);
            if (isnan(result)) {
                puts("Ошибка: требуется A <= B и e > 0.");
            } else {
                printf("Результат: %.6f\n", result);
            }
        } else if (command.type == COMMAND_GCF) {
            int result = GCF(command.x, command.y);
            if (result < 0) {
                puts("Ошибка: A и B должны быть натуральными числами.");
            } else {
                printf("Результат: %d\n", result);
            }
        }
    }

    if (ferror(stdin)) {
        perror("Ошибка чтения stdin");
        return 1;
    }

    return 0;
}
