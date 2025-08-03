/** yael amitai & mali wachholder
 *
 * firstPassHelper.h:
 * ----------------------------------------------------
 * Header file for firstPassHelper.c, which includes function declarations for use in other files.
 * 
 * firstPassHelper.c provides functions for analyzing lines based on their type, such as directives or commands, after an initial case has been determined.
 */

#ifndef PROJECT_COMMANDS_H
#define PROJECT_COMMANDS_H
#define MAX_NUM_IMMEDIATE (4096)   /*maximum and Minimum possible integer on 12 bits*/
#define MIN_NUM_IMMEDIATE (-4096) 
#define REGISTERS_NUM 8 
#define BASE_NUM 10 /*base of a regular number*/

#include "definitions.h"

enum COMMAND_TYPE {NO_OPERANDS,ONE_OPERAND,TWO_OPERANDS} ;
enum COMMAND_ENUM { MOVE_COMMAND, CMP_COMMAND, ADD_COMMAND, SUB_COMMAND, LEA_COMMAND,CLR_COMMAND,NOT_COMMAND,INC_COMMAND,
    DEC_COMMAND,JMP_COMMAND,BNE_COMMAND,RED_COMMAND,PRN_COMMAND, JSR_COMMAND,RTS_COMMAND,STOP_COMMAND} ;
enum DIRECTIVE_ENUM {DATA_DIRECTIVE,STRING_DIRECTIVE,ENTRY_DIRECTIVE,EXTERN_DIRECTIVE};

void directiveManager(int directive, int line_counter, int *newDC, bool ifHasLabelFlag, int *newIC, error_node_ptr* Error_Head);

/**
 * This function is responsible for managing commands in the assembly code. 
 */
void cmdManager(int commandNumber, int LineNumber, int *IC, error_node_ptr* Error_Head);

/**
 * Checks if a given word is a name of register.
 */
int IsDirectRegister(char * str);

/**
 * Checks if a given word is a name of register whith *
 */

int checkIfIsIndirectRegister(char* word);
/**
 * Verifies whether a given string represents an immediate value and returns the value if it does.
 * return The immediate value if mystr is a valid immediate value, or MAX_NUM_IMMEDIATE + 1 if it's not.
 */
int checkIfIsImmediate(char *str, int line_counter, error_node_ptr* Error_Head);

/**
 * Determines if a given string includes any whitespace characters..
 */
bool isHasSpace(char * str);

/**
 * Determines the number of commas present in a given string.
 */
int commasNumber(char* str);

#endif 

