#include "output.h"
#include <stdio.h>
#include <stdlib.h>

// Outputs the solved puzzle with marked words highlighted
void output_puzzle(const char* puzzle, int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            char c = puzzle[i * columns + j];
            putchar(c);
        }
        putchar('\n');
    }
}

// Outputs error messages to stderr and exits with failure
void output_error(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

