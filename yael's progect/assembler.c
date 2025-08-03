/** yael amitai & mali wachholder
 *
 * assembler.c
 * -----------------
 * This file includes multiple functions designed to analyze a provided file.
 * The output may either be a list of detected syntax errors in the assembly code or the generation of output files aligned with the assembly syntax. 
 */

#include "definitions.h"
#include "listsFunction.h"
#include "firstPass.h"
#include "assembler.h"
#include "symbolTable.h"
#include "fileFunctions.h"

int runAssembler(FILE *file, char *name_of_file, error_node_ptr* Error_Head)
{
    int flag_to_return=TRUE; /* flag if the first and the second pass succeed*/
    int flag_of_error; 

    int new_IC=INITIAL_IC; 
    int new_DC=INITIAL_DC; 
    firstPass(file, &new_IC, &new_DC, Error_Head);
    if((flag_of_error=checkIfHasError(*Error_Head))!=NOTHING){
        errorListPrinting(name_of_file, *Error_Head);

        if (flag_of_error==ERROR){
            firstPasslistFree();
            freeErrorList(Error_Head);
            flag_to_return=FALSE;
        }
    }

    if (flag_of_error!=ERROR){
	    if (secondPass(new_IC, new_DC) == TRUE){
            GenerateOutFiles(new_IC, new_DC, name_of_file);
        }
        else{
            errorListPrinting(name_of_file, *Error_Head);
            freeErrorList(Error_Head);
            flag_to_return=FALSE;
        }
    }

    freeInstructionslist();
    freeDataList();
    freeSymbolTable();
    entryListFree();
    externListFree();

    return flag_to_return;
}



