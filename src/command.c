#include "command.h"

#include <stdio.h>

int parse_command(const char *line, Command *command) {
    if (line == NULL || command == NULL) {
        return -1;
    }

    int code;
    char extra;

    if (sscanf(line, " %d %c", &code, &extra) == 1 && code == 0) {
        command->type = COMMAND_SWITCH;
        return 0;
    }

    if (sscanf(line, " %d %f %f %f %c", &code, &command->a, &command->b,
               &command->e, &extra) == 4 && code == 1) {
        command->type = COMMAND_INTEGRAL;
        return 0;
    }

    if (sscanf(line, " %d %d %d %c", &code, &command->x, &command->y,
               &extra) == 3 && code == 2) {
        command->type = COMMAND_GCF;
        return 0;
    }

    command->type = COMMAND_INVALID;
    return -1;
}

void print_help(int allow_switch) {
    puts("Команды:");
    if (allow_switch) {
        puts("  0           - переключить реализацию");
    }
    puts("  1 A B e     - интеграл sin(x) на [A, B] с шагом e");
    puts("  2 A B       - НОД натуральных чисел A и B");
    puts("Для выхода отправьте EOF (Ctrl+D).");
}
