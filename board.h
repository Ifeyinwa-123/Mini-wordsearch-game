#ifndef BOARD_H
#define BOARD_H


#include <stdio.h>



char *read_board(FILE *file, int *out_rows, int *out_cols);


char *copy_board(const char *original, int rows, int cols);


void free_board(char *board);



#endif 
