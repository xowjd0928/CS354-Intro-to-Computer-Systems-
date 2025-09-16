////////////////////////////////////////////////////////////////////////////////
// Main File:        division.c 
// This File:        division.c 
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
#include <string.h>
#include <stdlib.h>

int count = 0; // count successful division operation

/* This function handles SIGFPE
 * 1. print error message
 * 2. print the number of successful operations before the error
 * 3. terminate the program
 *
 * sig signal number
 */
void handler_SIGFPE(int sig) {
	printf("Error: a division by 0 operation was attempted\n");
	printf("Total number of operations completed successfully: %d\n", count);
	printf("The program will be terminated\n");
	exit(0);
}

/* This function handles SIGINT
 * 1. print the number of successful operations before the error
 * 2. terminate the program
 *
 * sig signal number
 */
void handler_SIGINT(int sig) {
	printf("\nTotal number of operations completed successfully: %d\n", count);
	printf("The program will be terminated\n");
	exit(0);
}

/* Main function
 * 1. get 2 integers from user
 * 2. print the quotient and remainder of two integers
 * 3. print the result
 * 4. keep the count of successful operation
 *
 * argc the number of command line argument
 * argv array of each command line argument
 */
int main(int argc, char *argv[]) {
	char buf[100]; // buffer for user input
	int first;
	int second;
	struct sigaction fpe_action, interrupt_action;

	// initialize SIGFPE handler struct
	memset(&fpe_action, 0, sizeof(fpe_action));
	fpe_action.sa_handler = handler_SIGFPE;
	if (sigaction(SIGFPE, &fpe_action, NULL) != 0) {
		printf("Error: binding SIGFPE handler\n");
		exit(1);
	}

	// initialzie SIGINT handler struct
	memset(&interrupt_action, 0, sizeof(interrupt_action));
	interrupt_action.sa_handler = handler_SIGINT;
	if (sigaction(SIGINT, &interrupt_action, NULL) != 0) {
		printf("Error: binding SIGINT handler\n");
		exit(1);
	}
	
	// get 2 integers from user and print the result
	while(1) {
		printf("Enter first integer: ");
		if (fgets(buf, sizeof(buf), stdin) != NULL) {
			first = atoi(buf);				
		}

		printf("Enter second integer: ");
		if (fgets(buf, sizeof(buf), stdin) != NULL) {
			second = atoi(buf);				
		}

		printf("%d / %d is %d with a remainder of %d\n", first, second,
				first / second, first % second);
		count++;
	}
}
