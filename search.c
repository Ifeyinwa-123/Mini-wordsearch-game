#include "search.h"
#include <string.h>
#include <ctype.h>

// Checks if a word can be found starting at position (row, col) in given direction
static int check_direction(const char* puzzle, int rows, int columns, 
                          const char* word, int row, int col, Direction dir) {
    int len = strlen(word);
    int dr = 0, dc = 0;
    
    // Set direction vectors based on search direction
    switch (dir) {
        case DIR_RIGHT:      dc = 1; break;
        case DIR_LEFT:       dc = -1; break;
        case DIR_DOWN:       dr = 1; break;
        case DIR_UP:         dr = -1; break;
        case DIR_DOWN_RIGHT: dr = 1; dc = 1; break;
        case DIR_DOWN_LEFT:  dr = 1; dc = -1; break;
        case DIR_UP_RIGHT:   dr = -1; dc = 1; break;
        case DIR_UP_LEFT:    dr = -1; dc = -1; break;
    }
    
    // Check if word fits in this direction from starting position
    int end_row = row + dr * (len - 1);
    int end_col = col + dc * (len - 1);
    
    if (end_row < 0 || end_row >= rows || end_col < 0 || end_col >= columns) {
        return 0; // Word doesn't fit in this direction
    }
    
    // Check each character in the word
    for (int i = 0; i < len; i++) {
        int current_row = row + i * dr;
        int current_col = col + i * dc;
        char puzzle_char = puzzle[current_row * columns + current_col];
        
        if (toupper(puzzle_char) != toupper(word[i])) {
            return 0; // Character doesn't match
        }
    }
    
    return 1; // Word found!
}

// Marks a word in the marked array
static void mark_word(char* marked, int rows, int columns, 
                     int row, int col, Direction dir, int len) {
    int dr = 0, dc = 0;
    
    // Set direction vectors
    switch (dir) {
        case DIR_RIGHT:      dc = 1; break;
        case DIR_LEFT:       dc = -1; break;
        case DIR_DOWN:       dr = 1; break;
        case DIR_UP:         dr = -1; break;
        case DIR_DOWN_RIGHT: dr = 1; dc = 1; break;
        case DIR_DOWN_LEFT:  dr = 1; dc = -1; break;
        case DIR_UP_RIGHT:   dr = -1; dc = 1; break;
        case DIR_UP_LEFT:    dr = -1; dc = -1; break;
    }
    
    // Mark each position
    for (int i = 0; i < len; i++) {
        int current_row = row + i * dr;
        int current_col = col + i * dc;
        marked[current_row * columns + current_col] = 1;
    }
}

// Searches for a word in the puzzle and marks it if found
int find_word(char* puzzle, int rows, int columns, const char* word, char* marked) {
    int len = strlen(word);
    if (len == 0) return 0;
    
    // Search through every possible starting position
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < columns; col++) {
            // Check all 8 directions
            for (int dir = 0; dir < 8; dir++) {
                if (check_direction(puzzle, rows, columns, word, row, col, (Direction)dir)) {
                    // Word found - mark it and return
                    mark_word(marked, rows, columns, row, col, (Direction)dir, len);
                    return 1;
                }
            }
        }
    }
    
    return 0; // Word not found
}
