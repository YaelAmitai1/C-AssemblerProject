/**
 * secondPass.c:
 * ----------------------------
 * This file contains the secondPas function which is executed after a successful first pass scan
 * by the firstPass function.
 * 
 * The second pass processes the instruction and data lists, performs necessary checks, and manages
 * file size constraints.
 */

#include "listsFunction.h"
#include "definitions.h"

#define MAX_FILE_SIZE 900  /* Maximum allowed file size */

/**
 * Executes the second pass of the file scan.
 * 
 * This function checks if the file size exceeds the predefined memory limit. If it does, an error is recorded.
 * Otherwise, it proceeds to move data from the first pass list to the words list and frees the memory 
 * allocated for the first pass list.
 * 
 * @param IC Current Instruction Counter after the first pass
 * @param DC Current Data Counter after the first pass
 * @param Error_Head Pointer to the head of the error list where errors are recorded
 * @return int Flag indicating success (TRUE) or failure (FALSE) of the second pass
 */
int secondPass(int IC, int DC, error_node_ptr* Error_Head) {
    int flag = TRUE;  /* Flag to indicate if the second pass was successful */

    /* Check if the file size exceeds the allowed limit */
    if ((IC - INITIAL_IC + DC - INITIAL_DC) > MAX_FILE_SIZE) {
        addToErrorList("The file size exceeded memory limits for translation", 0, ERROR, Error_Head);
        flag = FALSE;  /* Set flag to FALSE if file size exceeds limit */
    } else {
        firstPassListMoveToWordsList(); /* Move data from first pass list to the words list */
    }

    firstPasslistFree(); /* Free memory allocated to the first pass list */

    return flag; /* Return the flag indicating whether the second pass was successful */
}

