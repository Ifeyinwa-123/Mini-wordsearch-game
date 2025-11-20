#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "search.h"
#include "output.h"
#include <ctype.h>

// No fixed maximum - words can be up to *columns in length
#define INITIAL_WORD_BUFFER 1024  // Reasonable starting size

int main(int argc, char* argv[]) {
    FILE* puzzle_file = stdin;
    int rows, columns;
    char* puzzle = NULL;
    char* marked = NULL;
    char* output_puzzle_arr = NULL;
    
    // Open puzzle file if specified
    if (argc > 1) {
        puzzle_file = fopen(argv[1], "r");
        if (!puzzle_file) {
            output_error("Could not open puzzle file");
            return EXIT_FAILURE;
        }
    }
    
    // Read the puzzle
    puzzle = read_board(puzzle_file, &rows, &columns);
    if (!puzzle) {
        if (argc > 1) fclose(puzzle_file);
        return EXIT_FAILURE;
    }
    
    // Close puzzle file if we opened it
    if (argc > 1) {
        fclose(puzzle_file);
    }
    
    // Create marked array
    marked = calloc(rows * columns, sizeof(char));
    if (!marked) {
        free_board(puzzle);
        output_error("Memory allocation failed for marked array");
        return EXIT_FAILURE;
    }
    
    // Read words from standard input with dynamic buffer
    size_t word_buffer_size = INITIAL_WORD_BUFFER;
    char* word = malloc(word_buffer_size);
    if (!word) {
        free_puzzle(puzzle);
        free(marked);
        output_error("Memory allocation failed for word buffer");
        return EXIT_FAILURE;
    }
    
    while (scanf("%s", word) == 1) {
        size_t word_length = strlen(word);
        
        // Check if word exceeds maximum length (columns)
        if (word_length > (size_t)columns) {
            fprintf(stderr, "Warning: Word '%s' length %zu exceeds maximum %d, skipping\n", 
                    word, word_length, columns);
            continue;
        }
        
        // Search for the word
        find_word(puzzle, rows, columns, word, marked);
    }
    
    free(word);
    
    // Check for read errors on stdin
    if (ferror(stdin)) {
        free_board(puzzle);
        free(marked);
        output_error("Error reading words from standard input");
        return EXIT_FAILURE;
    }
    // Create output puzzle with marked words
    output_puzzle_arr = copy_board(puzzle, rows, columns);
    if (!output_puzzle_arr) {
        free_board(puzzle);
        free(marked);
        return EXIT_FAILURE;
    }
    
    // Convert marked letters to lowercase for highlighting
    for (int i = 0; i < rows * columns; i++) {
        if (marked[i]) {
            output_puzzle_arr[i] = tolower(output_puzzle_arr[i]);
        }
    }
    
    // Output the solved puzzle
    output_puzzle(output_puzzle_arr, rows, columns);
    
    // Clean up memory
    free_board(puzzle);
    free_board(output_puzzle_arr);
    free(marked);
    
    return EXIT_SUCCESS;
}
