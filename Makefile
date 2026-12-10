CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude
BUILD := build

.PHONY: all clean test

all: $(BUILD)/libimpl1.so $(BUILD)/libimpl2.so $(BUILD)/program1 $(BUILD)/program2

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/libimpl1.so: src/lib1.c include/contract.h | $(BUILD)
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -lm

$(BUILD)/libimpl2.so: src/lib2.c include/contract.h | $(BUILD)
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -lm

$(BUILD)/command.o: src/command.c include/command.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/program1: src/program1.c $(BUILD)/command.o $(BUILD)/libimpl1.so
	$(CC) $(CFLAGS) src/program1.c $(BUILD)/command.o -L$(BUILD) -limpl1 \
		-Wl,-rpath,'$$ORIGIN' -o $@ -lm

$(BUILD)/program2: src/program2.c $(BUILD)/command.o
	$(CC) $(CFLAGS) src/program2.c $(BUILD)/command.o -o $@ -ldl -lm

test: all
	bash tests/run_tests.sh

clean:
	rm -rf $(BUILD)
