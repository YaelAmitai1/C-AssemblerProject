/** yael amitai & mali wachholder
 *
 * firatPass.h:
 * -----------------
 * This is the header file for the firstPass.c file, it contain method declaration and definition used on firstPass.c
*/

#ifndef PROJECT_FIRSTPASS_H
#define PROJECT_FIRSTPASS_H
#define isCommentLine(x) (((x)[0])== ';') /*This macro checks if a given line is a comment line (starts with ;)*/
#define NUM_OF_COMMANDS 16 
#define NUM_OF_DIRECTIVES 4  

#include "definitions.h"

typedef enum {DEFINITION,USAGE}labelType;

/**
 * The firstPass function performs the first pass of the assembler, identifying symbols, commands,
 * and directives, and updating counters, the symbol table, and other lists.
 */
void firstPass(FILE *fp, int *IC, int *DC, error_node_ptr* Error_Head);

/**
 * The isLabel function checks if a given string is a valid label, 
 *returning TRUE if it is and FALSE if it isn't. It also updates the error list if necessary. 
 */
int isLabel(char *, int, labelType type, error_node_ptr* Error_Head);

/**
 * Theis function is a modified version of strtok that handles a single character delimiter. It 
 * takes a pointer to the string to tokenize and a pointer to the delimiter character, and returns a pointer 
 * to the next token in the string.
 */
char * tokenizeString(char *str, char const *delims);

/**
 * The isDirective function checks if the given word is a valid directive string. It returns the index of the
 * directive in the DIRECTIVES array if it exists, or FALSE if it does not.
 * return The index of the directive in the DIRECTIVES array, or FALSE if it does not exist.
 */
int isDirective(char *);

/**
 * The isCommand function checks if the given word is a valid command and 
 * returns its index in the COMMAND_STRING array, or FALSE if it is not found. 
 */
int isCommand(char *);

enum DELETE_SPACE_CASES {FIRST_DELETE,NORMAL_DELETE}; /*enumaration for the case to remove for the function deleteSpaces()*/

enum DELETE_SPACE_RESULTS {EMPTY_SPACE,EXTRA_CONTENT,REMOVED_SPACES}; /* enumaration for the result case for the function deleteSpaces()*/

/**
 *This function removes spaces from a given string based on the specified case:
 * - FIRST_DELETE: Removes spaces up to the first non-space character.
 * - NORMAL_DELETE: Removes all spaces in the string.
 * It returns a flag indicating:
 * - EMPTY_SPACE: The string was empty or contained only whitespace.
 * - EXTRA_CONTENT: Additional non-space characters were found after spaces.
 * - REMOVED_SPACES: Spaces were successfully removed.
 * 
 */
int deleteSpaces(char **str, int RemoveCase);

/**
 * The function removes all leading and trailing whitespaces from the string
*/
char* removeBlanks(char* word);

#endif 


