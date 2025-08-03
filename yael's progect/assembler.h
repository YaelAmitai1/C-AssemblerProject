/** yael amitai & mali wachholder
 *
 *  assembler.h:
 * ------------------------
 * This file is header for assembler.c.
*/

#ifndef LATEST_ASSEMBLER_C_H
#define LATEST_ASSEMBLER_C_H

#include "definitions.h"

/**
 * Executes the assembler program on a given file using two passes.
 * It builds the symbol table, translates instructions to machine code,
 * generates output files, and frees allocated memory.
 * Returns TRUE if successful, FALSE otherwise.
 */
int runAssembler(FILE *file, char *name_of_file, error_node_ptr* Error_Head);

/**
 * Performs the second pass of the assembler.
 * Calculates file size, checks for size limits, and handles errors if necessary.
 * Converts data from the first pass into a word list and frees allocated memory.
 * Returns TRUE if successful, otherwise FALSE.
 */
int secondPass(int IC, int DC);

#endif

