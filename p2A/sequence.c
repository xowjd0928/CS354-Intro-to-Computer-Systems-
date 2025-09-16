//////////////////////////////////////////////////////////////////////////////
// Main File:        sequence 
// This File:        sequence 
// Other Files:      (NONE) 
// Semester:         CS 354 Lecture 002 Spring 2023
// Instructor:       deppeler
// 
// Author:           Taejeong Kim 
// Email:            tkim347@wisc.edu 
// CS Login:         taejeong 
//
/////////////////////////// OTHER SOURCES OF HELP //////////////////////////////
//                   fully acknowledge and credit all sources of help,
//                   other than Instructors and TAs.
//
// Persons:          Identify persons by name, relationship to you, and email.
//                   Describe in detail the the ideas and help they provided.
//
// Online sources:   avoid web searches to solve your problems, but if you do
//                   search, be sure to include Web URLs and description of 
//                   of any information you find.
//////////////////////////// 80 columns wide ///////////////////////////////////

/* This program prints sequence of integer numbers 1-10 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {      
	int track = 0; // track the sequence of number

	// check the CLAs
	if (argc != 5) {
	printf("Usage:./sequence n x0 m b\n");
	exit(1);
	}
	if (atoi(argv[1]) <= 0) {
	printf("n should ne non-zero positive number\n");
	exit(1);
	}

	// assing x0 to track
	track = atoi(argv[2])

	// print the sequence of number;
	printf("%i", result);
	for (int i = 0; i < atoi(argv[1]) - 1; i++) {
	printf(",");
	result = atoi(argv[3]) * result  + atoi(argv[4]);
	printf("%i", result);
	}
	printf("\n");

	return 0;
}
     

