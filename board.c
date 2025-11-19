#include "board.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

// Reads puzzle from file and returns allocated 2D array
char* read_board(FILE* file, int* rows, int* columns) {
    // Read number of columns 
    if (fscanf(file, "%d", columns) != 1) {
        output_error("Could not read number of columns from puzzle file");
        return NULL;
    }
    
    // Validate columns value
    if (*columns <= 0) {
        output_error_format("Invalid number of columns: %d (must be positive)", *columns);
        return NULL;
    }
    
    
    // Skip whitespace after the number
    int c;
    while ((c = fgetc(file)) != EOF && isspace(c)) {
    }
    
    // If we consumed a non-whitespace character, put it back
    if (c != EOF) {
        ungetc(c, file);
    }
    
    // Calculate buffer size for reading characters
    int buffer_size = *columns * 100; // Reasonable initial buffer
    char* buffer = malloc(buffer_size);
    if (!buffer) {
        output_error("Memory allocation failed for puzzle buffer");
        return NULL;
    }
    
    int pos = 0;
    int found_equals = 0;
    
    // Read characters until we find '=' or EOF
    while ((c = fgetc(file)) != EOF) {
        if (c == '=') {
            found_equals = 1;
            break;
        }
        
        // Only store non-whitespace characters
        if (!isspace(c)) {
            if (pos >= buffer_size - 1) {
                // Resize buffer if needed
                buffer_size *= 2;
                char* new_buffer = realloc(buffer, buffer_size);
                if (!new_buffer) {
                    output_error("Memory reallocation failed while reading puzzle");
                    free(buffer);
                    return NULL;
                }
                buffer = new_buffer;
            }
            buffer[pos] = c;
	    pos = pos + 1;
        }
    }
    
    // Check for EOF before '='
    if (c == EOF && !found_equals) {
        free(buffer);
        output_error("Reached end of file before finding puzzle end marker '='");
        return NULL;
    }
    
    // Check if we found any puzzle characters
    if (pos == 0) {
        free(buffer);
        output_error("No puzzle characters found before end marker");
        return NULL;
    }
    
    // Calculate number of rows based on total characters and columns
    if (pos % *columns != 0) {
        free(buffer);
        output_error_format(
            "Number of puzzle characters (%d) is not a multiple of columns (%d). "
            "Puzzle may be incomplete or corrupted.", 
            pos, *columns
        );
        return NULL;
    }
    
    *rows = pos / *columns;
    
    // Validate reasonable row count
    if (*rows <= 0) {
        free(buffer);
        output_error_format("Invalid number of rows: %d", *rows);
        return NULL;
    }
    
    
    // Allocate final puzzle array
    char* puzzle = malloc(*rows * *columns);
    if (!puzzle) {
        free(buffer);
        output_error("Memory allocation failed for final puzzle array");
        return NULL;
    }
    
    // Copy characters to final puzzle array
    memcpy(puzzle, buffer, *rows * *columns);
    free(buffer);
    
    return puzzle;
}

// Creates a copy of the puzzle
char* copy_board(const char* board, int rows, int columns) {
    int size = rows * columns;
    char* copy = malloc(size);
    if (!copy) {
        output_error("Memory allocation failed for puzzle copy");
        return NULL;
    }
    memcpy(copy, original, size);
    return copy;
}

// Frees puzzle memory
void free_board(char* board) {
    free(board);
}
