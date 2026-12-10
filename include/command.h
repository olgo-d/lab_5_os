#ifndef COMMAND_H
#define COMMAND_H

typedef enum {
    COMMAND_INVALID = -1,
    COMMAND_SWITCH = 0,
    COMMAND_INTEGRAL = 1,
    COMMAND_GCF = 2
} CommandType;

typedef struct {
    CommandType type;
    float a;
    float b;
    float e;
    int x;
    int y;
} Command;

int parse_command(const char *line, Command *command);
void print_help(int allow_switch);

#endif
