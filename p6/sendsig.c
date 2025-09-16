////////////////////////////////////////////////////////////////////////////////
// Main File:        sendsig.c 
// This File:        sendsig.c 
// Other Files:      (NONE)
// Semester:         CS 354 Spring 2023
// Instructor:       deppeler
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
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

/* Main function
 * 1. get 2 arguments from user
 * 2. send signal to another program
 * 
 * argc the number of command line argument
 * argv array of each command line argument
 */
int main(int argc, char *argv[]) {
	// check the number of command line argument
	if (argc != 3) {
		printf("Usage: sendsig <signal type> <pid>");
	}
	
	// change the second argument string to integer
	int pid = atoi(argv[2]);

	// send signal depending on the first argument
	if (strcmp(argv[1], "-i") == 0) {
		kill(pid, SIGINT);
	}
	if (strcmp(argv[1], "-u") == 0) {
		kill(pid, SIGUSR1);
	}

	return 0;
}
