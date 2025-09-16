/////////////////////////////////////////////////////////////////////////////
// Copyright 2020 Jim Skrentny
// Posting or sharing this file is prohibited, including any changes/additions.
// Used by permission, CS 354 Spring 2022, Deb Deppeler
////////////////////////////////////////////////////////////////////////////////
   
////////////////////////////////////////////////////////////////////////////////
// Main File:        myMagicSquare.c  
// This File:        myMagicSquare.c
// Other Files:      (NONE) 
// Semester:         CS 354 Spring 2023
// Instructor:       
//
// Author:           Taejeong Kim 
// Email:            tkim347@wisc.edu 
// CS Login:         taejeong 
// GG#:              GG 16 
//                   (See https://canvas.wisc.edu/groups for your GG number)
//
/////////////////////////// OTHER SOURCES OF HELP //////////////////////////////
//                   Fully acknowledge and credit all sources of help,
//                   including family, friencs, classmates, tutors,
//                   Peer Mentors, TAs, and Instructor.
//
// Persons:          Identify persons by name, relationship to you, and email.
//                   Describe in detail the the ideas and help they provided.
//
// Online sources:   Avoid web searches to solve your problems, but if you do
//                   search, be sure to include Web URLs and description of
//                   of any information you find.
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure that represents a magic square
typedef struct {
    int size;           // dimension of the square
    int **magic_square; // pointer to heap allocated magic square
} MagicSquare;

/* Prompts the user for the magic square's size, reads it,
 * checks if it's an odd number >= 3 (if not display the required
 * error message and exit), and returns the valid number.
 */
int getSize() {
	int size = 0;
	// get square size from user
	printf("Enter magic square's size (odd integer >=3)\n");
	scanf("%i", &size);
	
	// check the square size is odd
	if (size % 2 != 1) {
		printf("Magic square size must be odd.\n");
		exit(1);
	}

	// check the square size is greater than 2
	if (size <= 2) {
		printf("Magic square size must be >=3.\n");
		exit(1);
	}	   
	return size;   
} 
   
/* Makes a magic square of size n using the 
 * Siamese magic square algorithm or alternate from assignment 
 * or another valid alorithm that produces a magic square.
 *
 * n is the number of rows and columns
 *
 * returns a pointer to the completed MagicSquare struct.
 */
MagicSquare *generateMagicSquare(int n) {
    MagicSquare *mgSquare;

	// allocate memory for mgSqaure
	mgSquare = malloc(sizeof(MagicSquare));
	if (mgSquare == NULL) {
		printf("Allocation failed for mgSquare\n");
		exit(1);
	}

	// allocate memory for the row of the magic square
	mgSquare->magic_square = malloc(sizeof(int*) * n);
	if (mgSquare->magic_square == NULL) {
		printf("Allocation failed for the row of mgSquare");
		exit(1);	
	}

	// allocate memory for the column of the magic square
	for (int i = 0; i < n; i++) {
		*((mgSquare->magic_square) + i) = malloc(sizeof(int) * n);
		if (*(mgSquare->magic_square + i) == NULL) {
			printf("Allocation failed for the %ith column of mgSquare", i);
			exit(1);
		}
	}

	// assgin the size of magic square
	mgSquare->size = n;


	// initialize each cell to 0
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			*(*(mgSquare->magic_square + i) + j) = 0;
		}
	}

	int size = n * n; // total number of cells 
	int nextRow = 0; // track the next row 
	int nextCol = (n - 1) / 2; // track the next column

	// start from the central cell from first row
	*(*(mgSquare->magic_square + nextRow) + nextCol) = 1;

	// assign 2-size+1 number to each cell	
	for (int i = 2; i < size + 1; i++) {
		int currRow = nextRow; // track the current row
		int currCol = nextCol; // track the current col
		// go diagonally up-right 
		nextRow = (nextRow + (n - 1)) % n;
		nextCol = (nextCol + 1) % n;
		// assign value when cell is empty
		if (*(*(mgSquare->magic_square + nextRow) + nextCol) == 0) {
			*(*(mgSquare->magic_square + nextRow) + nextCol) = i;		
		} else {
			// when the up-right cell is not empty, go down
			currRow = (currRow + 1) % n;
			*(*(mgSquare->magic_square + currRow) + currCol) = i;
			nextRow = currRow;
			nextCol = currCol;
		}
	}
	return mgSquare;	
}

/* Opens a new file (or overwrites the existing file)
 * and writes the square in the specified format.
 *
 * magic_square the magic square to write to a file
 * filename the name of the output file
 */
void fileOutputMagicSquare(MagicSquare *magic_square, char *filename) {
	// open a file in writing mode
	FILE *fp = fopen(filename, "w");
	if (fp == NULL) {
		for (int i = 0; i < magic_square->size; i++) {
			free(*(magic_square->magic_square + i));
		}
		free(magic_square->magic_square);
		free(magic_square);
		printf("File not fount\n");
		exit(1);
	}

	// write the size of magic square on the first line
	fprintf(fp, "%i\n", magic_square->size);

	// write each cell
	for (int i = 0; i < magic_square->size; i++) {
		for (int j = 0; j < magic_square->size - 1; j++) {
			fprintf(fp, "%i,", *(*(magic_square->magic_square + i) + j));			
		}
		fprintf(fp, "%i", *(*(magic_square->magic_square + i) + magic_square->size - 1));
		fprintf(fp, "\n");
	}


	// close a file
	if (fclose(fp) != 0) {
		for (int i = 0; i < magic_square->size; i++) {
			free(*(magic_square->magic_square + i));
		}
		free(magic_square->magic_square);
		free(magic_square);
		printf("File not closed\n");
		exit(1);
	}

	// free allocated memory
	for (int i = 0; i < magic_square->size; i++) {
			free(*(magic_square->magic_square + i));
		}
		free(magic_square->magic_square);
		free(magic_square);
}


/* Generates a magic square of the user specified size and
 * outputs the square to the output filename.
 * 
 * Add description of required CLAs here
 */
int main(int argc, char **argv) {
	// Check input arguments to get output filename
	if (argc != 2) {
		printf("Usage: ./myMagicSquare <output_filename>\n");
		exit(1);
	}

    // Get magic square's size from user
	int size = getSize();

    // Generate the magic square by correctly interpreting 
    // the algorithm(s) in the write-up or by writing or your own.  
    // You must confirm that your program produces a 
    // Magic Sqare as described in the linked Wikipedia page.
	MagicSquare *mgSquare = generateMagicSquare(size);
    
	// Output the magic square
	fileOutputMagicSquare(mgSquare,*(argv + 1));
    return 0;
} 

// S23

