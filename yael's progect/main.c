/*
 * The Final Project in C lungrage
 * students:
 * Yael Amitai-214865834 & Mali Wachholder-214359234
 *
 * main.c-
 * The main function is the entry point of the program. 
 * It takes command line arguments specifying the names of the assembly files to process.
 *
 * The function checks if any file names are provided as arguments; if not, it displays an error message and terminates the program.
 *
 * The preAssembler function performs the macro expansion phase, processing macros and creating a .am file containing the expanded assembly code.
 * After this step is complete, the program begins the first pass, which includes updating the symbol table.
 *
 * Following the first pass, the program performs a second pass, where it processes various definitions, including those marked as extern.
 *
 * Upon successful completion of both passes, the system generates the required output files as specified in the project, including the encoded machine code.
 */

#include "fileFunctions.h"
#include "listsFunction.h"
#include "definitions.h"
#include "assembler.h"
#include "preprocessor.h"

int main(int argumentVector, char * arguments[]){
	int i = 0; 	/*index for argv array*/
	FILE * ifp;	/*the file with .as extension */
	FILE * dfp;	/*the file with .am extension, after the macros parse*/
	error_node_ptr Error_Head = NULL; /*head of error linked list*/
	if(argumentVector<2){
		fprintf(stderr,"Error: No files\n");
		return 1;
	}
	while(arguments[++i]!=NULL){
		ifp = openFile(arguments[i], "r",as_EXTENTION);
		
		if(ifp){
			if(preprocessor(ifp, arguments[i])==FALSE){
				fprintf(stderr,"Error: preprocessor failed\n");
				continue;
			}

			dfp = openFile(arguments[i], "r",am_EXTENTION);	
			
			if(dfp && runAssembler(dfp, arguments[i], &Error_Head)==TRUE){
			       printf("Assembly success for file: \"%s\"\n",arguments[i]);
			}
			else{
			       printf("Assembly failure for file: \"%s\"\n",arguments[i]);
			}
			fclose(ifp);
			fclose(dfp);
		}
		freeErrorList(&Error_Head);
	}
	printf("Program end.\n");
	return 0;
}
