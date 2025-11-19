#ifndef SEARCH_H
#define SEARCH_H

// Directions 
typedef enum {
    DIR_RIGHT,      // Horizontal right
    DIR_LEFT,       // Horizontal left  
    DIR_DOWN,       // Vertical down
    DIR_UP,         // Vertical up
    DIR_DOWN_RIGHT, // Diagonal down-right
    DIR_DOWN_LEFT,  // Diagonal down-left
    DIR_UP_RIGHT,   // Diagonal up-right
    DIR_UP_LEFT     // Diagonal up-left
} Direction;

// Function to search for a word in the puzzle
int find_word(char* puzzle, int rows, int columns, const char* word, char* marked);

#endif
