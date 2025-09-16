////////////////////////////////////////////////////////////////////////////////
// Main File:        mySigHandler.c 
// This File:        mySigHandler.c 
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
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

const int INTERVAL = 4; // 4 seconds time interval
int count = 0; // count SIGUSR1 handled

/* This function handles SIGALRM
 * 1. print the process id of this program and current date and time
 * 2. alarm the program after 4 seconds
 *
 * sig signal number
 */
void handler_SIGALRM(int sig) {
	time_t t;
	time(&t);
	printf("PID: %d CURRENT TIME: %s", getpid(), ctime(&t));
	alarm(INTERVAL);
}

/* This function handles SIGUSR1
 * 1. count the number of SIGUSR1
 *
 * sig signal number
 */
void handler_SIGUSR1(int sig) {
	count++;
	printf("SIGUSR1 handled and counted!\n");	
}

/* This function handles SIGINT
 * 1. print the number of SIGUSR1 before the error
 * 2. terminate the program
 *
 * sig signal number
 */
void handler_SIGINT(int sig) {
	printf("\nSIGINT handled\n");
	printf("SIGUSR1 was handled %d times. Exiting now.\n", count);
	exit(0);
}
 
/* Main function
 * 1. keep process the program using infinite loop until user input Ctrl-C
 *
 * argc the number of command line argument
 * argv array of each command line argument
 */
int main(int argc, char *argv[]) {
	struct sigaction alarm_action, user1_action, interrupt_action;

	// initialzie SIGALRM handler struct	
	memset(&alarm_action, 0, sizeof(alarm_action));
	alarm_action.sa_handler = handler_SIGALRM;
	if (sigaction(SIGALRM, &alarm_action, NULL) != 0) {
		printf("Error: binding SIGALRM handler\n");
	}

	// initialzie SIGUSR1 handler struct	
	memset(&user1_action, 0, sizeof(user1_action));
	user1_action.sa_handler = handler_SIGUSR1;
	if (sigaction(SIGUSR1, &user1_action, NULL) != 0) {
		printf("Error: binding SIGUSR1 handler\n");
	}

	// initialzie SIGINT handler struct	
	memset(&interrupt_action, 0, sizeof(interrupt_action));
	interrupt_action.sa_handler = handler_SIGINT;
	if (sigaction(SIGINT, &interrupt_action, NULL) != 0) {
		printf("Error: binding SIGINT handler\n");
	}	

	// alarm the program after 4 seconds
	alarm(INTERVAL);
	printf("PID and time print every 4 seconds.\n");
	printf("Type Ctrl-C to end the program\n");
	while(1) {
	}

	return 0;
}
