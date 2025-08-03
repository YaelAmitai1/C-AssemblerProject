/** yael amitai & mali wachholder
 *
 * fileFunctions.h:
 * ------------------
 * Header file for fileFunctions.c. Contains function declarations for file manipulation used by other files.
 */

#ifndef PROJECT_FUNCTIONSMAIN_H
#define PROJECT_FUNCTIONSMAIN_H
#include "definitions.h"
#define NUM_OF_EXTENTIONS 5  
#define WORD_SIZE 15 

/**
 * Opens a file with the given name and mode. Appends an extension if specified.
 * Returns a pointer to the file, or NULL if the file cannot be opened or is empty (for read mode).
 */
FILE * openFile(char *name_of_file, char *mode_to_open_file, int extension_of_file);

/**
 * Generates the output files needed for the assembly program in the specified format.
 * Uses the instruction and data counters along with the input file name.
 */

void GenerateOutFiles(int IC, int DC, char *name);


void print_weird(FILE *object, unsigned short int x); 

enum FILE_EXTENTIONS_ENUM {as_EXTENTION,am_EXTENTION,ob_EXTENTION,ext_EXTENTION,ent_EXTENTION}; /*enumeration for the file extension type*/

#endif 

