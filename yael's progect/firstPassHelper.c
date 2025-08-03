/**
 * firstPassHelper.c
 * ------------------
 * A file containing several function for the handler functions that analysed a given line to determine if it maches any
 * of the criteria for.
*/

#include "listsFunction.h"
#include "firstPassHelper.h"
#include "definitions.h"
#include "firstPass.h"
#include "symbolTable.h"



/**
 * Manages directives like .data, .string, .entry, and .extern by updating data and instruction counters,
 * handling labels, and logging errors if necessary. 
 */
void directiveManager(int directive, int line_counter, int* newDC, bool ifHasLabelFlag, int* newIC, error_node_ptr* Error_Head) 
{
	char* currentChar; 
	bool flag = TRUE; /*Boolean flag indicating whether a specific condition has been met.*/
	int flagRemove; /*an integer variable used to indicate the result of the `deleteSpaces` function. */

	/*DATA*/
	if (directive == DATA_DIRECTIVE) {
		int numOfCommas; 
		int num_of_data_words = 0; 
		int tmp_num;

		
		if (ifHasLabelFlag == FALSE) {
			addToErrorList("Data directive without a label", line_counter, WARNING, Error_Head);
		}

		
		currentChar = tokenizeString(NULL, "\n");
		if (deleteSpaces(&currentChar, FIRST_DELETE) == EMPTY_SPACE) {
			addToErrorList("directive with no input", line_counter, ERROR, Error_Head);
		}
		else {
			
			numOfCommas = commasNumber(currentChar);
			
			currentChar = tokenizeString(currentChar, ",");
			if ((flagRemove = deleteSpaces(&currentChar, NORMAL_DELETE)) != REMOVED_SPACES) {
				if (flagRemove == EMPTY_SPACE) {
					addToErrorList("Comma detected before first number in .data directive", line_counter, ERROR, Error_Head);
				}
				else {
					addToErrorList("No comma after number in .data directive", line_counter, ERROR, Error_Head);
				}
			}
			else {
				/* loop through the different data words */
				while (flag != FALSE && currentChar) {
					/* check that the token is a valid number */
					tmp_num = checkIfIsImmediate(currentChar, line_counter, Error_Head);
					if (tmp_num < MAX_NUM_IMMEDIATE
						) {
						if (currentChar[0] == '#') {
							addToErrorList("numbers of data directive are written without the # sign", line_counter, ERROR, Error_Head);
							flag = FALSE;
						}
						else {
							insertToDataList(tmp_num, (*newDC)++);
							num_of_data_words++;
							currentChar = tokenizeString(NULL, ",");
							/* checking for errors */
							if (currentChar) {
								if ((flagRemove = deleteSpaces(&currentChar, NORMAL_DELETE)) != REMOVED_SPACES) {
									flag = FALSE;
									if (flagRemove == EMPTY_SPACE) {
										addToErrorList("Double comma (',') detected in .data directive", line_counter, ERROR, Error_Head);
									}
									else {
										addToErrorList("No comma after number in .data directive", line_counter, ERROR, Error_Head);
									}
								}
							}
						}
					}
					else {
						flag = FALSE;
						addToErrorList("Not a valid number detected at .data directive", line_counter, ERROR, Error_Head);
					}
				}
				/* checking for errors */
				if (flag == TRUE && numOfCommas >= num_of_data_words) {
					addToErrorList("Comma detected after the last data number", line_counter, ERROR, Error_Head);
				}
			}
		}
	}

	/* string */
	else if (directive == STRING_DIRECTIVE) {
		if (ifHasLabelFlag == FALSE) {
			
			addToErrorList("String directive without a label", line_counter, WARNING, Error_Head);
		}
		
		currentChar = tokenizeString(NULL, "\n");
		if (deleteSpaces(&currentChar, FIRST_DELETE) != REMOVED_SPACES) {
			addToErrorList(".string operand with no given string", line_counter, ERROR, Error_Head);
		}
		else {
			int i = 0;
			/* check that the string starts with double quotes */
			if (currentChar[i] != '\"') {
				addToErrorList("A string in the string directive needs to begin with double quoets", line_counter, ERROR, Error_Head);
			}
			else {
				i++;
				/* loop through the string characters */
				while (currentChar[i] != '\0' && currentChar[i] != '\"') {
					insertToDataList(currentChar[i], (*newDC)++);
					i++;
				}
				/* check that the string ends with double quotes */
				if (currentChar[i] != '\"') {
					addToErrorList("A string in the string directive needs to end with double quoets", line_counter, ERROR, Error_Head);
				}
				else {
					i++;
					/* check that there is no extra content after the string */
					while (currentChar[i] != '\0' && flag == TRUE) {
						if (isspace(currentChar[i])) {
							i++;
						}
						else {
							addToErrorList("Extrenaous content after .string directive", line_counter, ERROR, Error_Head);
							flag = FALSE;
						}
					}
					/* terminate the string with null character */
					if (flag == TRUE) {
						insertToDataList('\0', (*newDC)++);
					}
				}
			}
		}
	}
	/* entry */
	else if (directive == ENTRY_DIRECTIVE) {
		ptrOfSymbol tmpLabel; /*temporary label pointer*/
		currentChar = tokenizeString(NULL, "\n");

		/* check for errors */
		if (ifHasLabelFlag == TRUE) {
			addToErrorList("Label definition before  .enty directive is meaningless", line_counter, WARNING, Error_Head);
		}


		if ((flagRemove = deleteSpaces(&currentChar, NORMAL_DELETE)) != REMOVED_SPACES) {
			if (flagRemove == EXTRA_CONTENT) {
				addToErrorList("Extrenaous content after  label", line_counter, ERROR, Error_Head);
			}
			else {
				addToErrorList("No Label detected for .entry directive", line_counter, ERROR, Error_Head);
			}
		}
		else {
			/* update the entry table */
			tmpLabel = SearchSymbol(currentChar);
			if (!tmpLabel) {
				insertToSymbolTable(currentChar, *newIC, line_counter, FALSE, FALSE, FALSE);
			}
			addNewToEntryList(currentChar, *newIC, line_counter, Error_Head);
		}
	}

	/* extern */
	else if (directive == EXTERN_DIRECTIVE) {
		ptrOfSymbol tmpLabel; /*temporary label pointer*/
		currentChar = tokenizeString(NULL, "\n");


		if (ifHasLabelFlag == TRUE) {
			addToErrorList("Label definition before of .extern directive is meaningless", line_counter, WARNING, Error_Head);
		}

		if ((flagRemove = deleteSpaces(&currentChar, NORMAL_DELETE)) != REMOVED_SPACES) {
			if (flagRemove == EXTRA_CONTENT) {
				addToErrorList("Extrenaous content after label in extetn directive", line_counter, ERROR, Error_Head);
			}
			else {
				addToErrorList("No Label detected for .extern directive", line_counter, ERROR, Error_Head);
			}
		}
		else {
			/* insert the external label symbol into the symbol table */
			if ((isLabel(currentChar, line_counter, USAGE, Error_Head) == TRUE)) {
				tmpLabel = SearchSymbol(currentChar);
				if (!tmpLabel) {
					insertToSymbolTable(currentChar, 0, line_counter, TRUE, FALSE, TRUE);
				}
				else {
					if (isExternalSymbol(tmpLabel) == TRUE) {
						addToErrorList("Extern directive is already defined!", line_counter, ERROR, Error_Head);
					}
					else {
						SetSymbolAdress(tmpLabel, 0);
						SetSymbolExt(tmpLabel, TRUE);
						SetSymbolComplete(tmpLabel, TRUE);
					}
				}
			}
		}
	}
}

void cmdManager(int commandNumber, int line_counter, int* newIC, error_node_ptr* Error_Head)
{
	char* sourceOperand = NULL; 
	char* destinationOperand = NULL;
	char* prm1chr = NULL, * prm2chr = NULL; /*representing the first and the second parameter*/
	int returnSrcValue = FALSE, returnDestValue = FALSE; /*representing the value of the source and the destination operands for return*/
	int ICfirst = *newIC; /*representing the value of the first instruction counter value*/
	int flagRemove; /*representing whether spaces exists in the line*/
	ptrOfSymbol symbol;
	int currentFlag = TRUE, srcFlag = NIL_ADDRESING, DestFlag = NIL_ADDRESING, bothFlags = TWO_OPERANDS; /*addresing method reset*/
	char* tempString; 
	int prm1 = FALSE, prm2 = FALSE, prm1flag = FALSE, prm2flag = FALSE; /*representing the first and the second paramters and their flags*/

	if (commandNumber == JMP_COMMAND || commandNumber == BNE_COMMAND || commandNumber == JSR_COMMAND) {
		destinationOperand = tokenizeString(NULL, "(");

		if (!(tempString = tokenizeString(NULL, ","))) {
			if ((flagRemove = deleteSpaces(&destinationOperand, NORMAL_DELETE)) != REMOVED_SPACES) {
				currentFlag = FALSE;
				if (flagRemove == EXTRA_CONTENT) {
					addToErrorList("Invalid label for command of type 'jump'", line_counter, ERROR, Error_Head);
				}
				else {
					addToErrorList("No label was detected for the .extern directive", line_counter, ERROR, Error_Head);
				}
			}
		}

		else {
			if ((flagRemove = deleteSpaces(&destinationOperand, FIRST_DELETE)) != REMOVED_SPACES) {
				currentFlag = FALSE;
				if (flagRemove == EXTRA_CONTENT) {
					addToErrorList("Invalid label for command of type 'jump'", line_counter, ERROR, Error_Head);
				}
				else {
					addToErrorList("No label was detected for the .extern directive", line_counter, ERROR, Error_Head);
				}
			}

			if (isHasSpace(destinationOperand) == TRUE) {
				currentFlag = FALSE;
				if (tempString) {
					addToErrorList("A space was detected in the Label of the 'jump' command type", line_counter, ERROR, Error_Head);
				}
				else {
					addToErrorList("Extrenaous content after the 'jump' command type", line_counter, ERROR, Error_Head);
				}
			}
		}

		if (currentFlag == TRUE) {
			if (isLabel(destinationOperand, line_counter, USAGE, Error_Head) != FALSE) {
				(*newIC) += 2;
				symbol = SearchSymbol (destinationOperand);
				if (!symbol) {
					insertToSymbolTable (destinationOperand, *newIC, line_counter, FALSE, FALSE, FALSE);
					returnDestValue = FALSE;
				}
				else {
					returnDestValue = isCompleteSymbol(symbol);
				}

				if (tempString) {
					if (isHasSpace(tempString) == TRUE) {
						addToErrorList("Space in parameter 1 section of the 'Jump' command type", line_counter, ERROR, Error_Head);
					}
					else {
						(*newIC) += 2;
						if ((prm1 = checkIfIsImmediate(tempString, line_counter, Error_Head)) < MAX_NUM_IMMEDIATE
							) {
							if (tempString[0] != '#') {
								addToErrorList("An immediate number must be written with a # sign", line_counter, ERROR, Error_Head);
							}
							else {
								prm1flag = IMMEDIATE_JMP;
							}
						}
						else if ((prm1 = IsDirectRegister(tempString)) != FALSE) {
							prm1flag = REGISTER_JMP;
						}
						else if ((prm1 = isLabel(tempString, line_counter, USAGE, Error_Head)) != FALSE) {
							prm1flag = LABEL_JMP;
							prm1chr = tempString;
							symbol = SearchSymbol(prm1chr);
							if (!symbol) {
								insertToSymbolTable(prm1chr, *newIC, line_counter, FALSE, FALSE, FALSE);
							}
						}
						tempString = tokenizeString(NULL, "\n");
						if (!tempString) {
							addToErrorList("There is no second operator for the 'jump' type command", line_counter, ERROR, Error_Head);
						}
						else if (!strchr(tempString, ')')) {
							addToErrorList("The sign ')' is after the second operand", line_counter, ERROR, Error_Head);
						}
						else {
							tempString = tokenizeString(tempString, ")");
							if (isHasSpace(tempString) == TRUE) {
								addToErrorList("Space in parameter 2 section of the 'jump' type command", line_counter, ERROR, Error_Head);
							}
							else {
								if ((prm2 = checkIfIsImmediate(tempString, line_counter, Error_Head)) < MAX_NUM_IMMEDIATE
									) {
									if (tempString[0] != '#') {
										addToErrorList("An immediate number must be written with a # sign", line_counter, ERROR, Error_Head);
									}
									else {
										prm2flag = IMMEDIATE_JMP;
									}
								}
								else if ((prm2 = IsDirectRegister(tempString)) != FALSE) {
									prm2flag = REGISTER_JMP;
									if (prm1flag == REGISTER_JMP) {
										(*newIC) -= 1;
									}
								}
								else if ((prm2 = isLabel(tempString, line_counter, USAGE, Error_Head)) != FALSE) {
									prm2flag = LABEL_JMP;
									prm2chr = tempString;
									symbol = SearchSymbol(prm2chr);
									if (!symbol) {
										insertToSymbolTable(prm2chr, *newIC, line_counter, FALSE, FALSE, FALSE);
									}
								}

								tempString = tokenizeString(NULL, "\n");
								if ((deleteSpaces(&tempString, FIRST_DELETE)) != EMPTY_SPACE) {
									addToErrorList("Extrenaous content after the 'jump' command type", line_counter, ERROR, Error_Head);
								}
							}
						}
					}
				}
				else {
					prm1flag = NIL_JMP;
					prm2flag = NIL_JMP;
				}

				addFirstPassJump(commandNumber, destinationOperand, returnDestValue, prm1, prm1flag, prm1chr, prm2, prm2flag, prm2chr, line_counter, ICfirst);
			}
		}
	}
	else {
		if (commandNumber == STOP_COMMAND || commandNumber == RTS_COMMAND) {
			sourceOperand = tokenizeString(NULL, "\n");
			bothFlags = NO_OPERANDS;
			(*newIC) += 1;

			if (deleteSpaces(&sourceOperand, NORMAL_DELETE) != EMPTY_SPACE) {
				addToErrorList("Foreign content without operand commands", line_counter, ERROR, Error_Head);
				currentFlag = FALSE;
			}
		}
		else if (commandNumber == NOT_COMMAND || commandNumber == CLR_COMMAND || commandNumber == INC_COMMAND ||
			commandNumber == DEC_COMMAND || commandNumber == RED_COMMAND || commandNumber == PRN_COMMAND) {
			sourceOperand = tokenizeString(NULL, "\n");
			bothFlags = ONE_OPERAND;
			flagRemove = deleteSpaces(&sourceOperand, NORMAL_DELETE);

			if (flagRemove != REMOVED_SPACES) {
				currentFlag = FALSE;
				if (flagRemove == EMPTY_SPACE) {
					addToErrorList("No destination operand detected for", line_counter, ERROR, Error_Head);
				}
				else {
					addToErrorList("Extrenaous content detected after one operand", line_counter, ERROR, Error_Head);
				}
			}
		}
		if (currentFlag == TRUE && bothFlags != NO_OPERANDS) {
			if (bothFlags == TWO_OPERANDS) {
				sourceOperand = tokenizeString(NULL, ",");
				if ((flagRemove = deleteSpaces(&sourceOperand, NORMAL_DELETE)) != REMOVED_SPACES) {
					currentFlag = FALSE;
					if (flagRemove == EXTRA_CONTENT) {
						addToErrorList("No comma was detected after the first operand of the command", line_counter, ERROR, Error_Head);
					}
					else {
						addToErrorList("A comma was detected before the first operand of the command", line_counter, ERROR, Error_Head);
					}
				}
			}

			if (currentFlag == TRUE) {
				if ((returnSrcValue = IsDirectRegister(sourceOperand)) != FALSE) {
					srcFlag = DIRECT_REGISTER_ADDRESING;
				}
				else if ((returnSrcValue = checkIfIsIndirectRegister(sourceOperand)) != FALSE) {
					srcFlag = INDIRECT_REGISTER_ADDRESING;
				}
				else if ((returnSrcValue = checkIfIsImmediate(sourceOperand, line_counter, Error_Head)) < MAX_NUM_IMMEDIATE) {
					if (sourceOperand[0] != '#') {
						addToErrorList("An immediate number must be written with a # sign", line_counter, ERROR, Error_Head);
						currentFlag = FALSE;
					}
					else {
						srcFlag = IMMEDIATE_ADDRESING;
					}
				}
				else if (isLabel(sourceOperand, line_counter, USAGE, Error_Head) != FALSE) {
					srcFlag = DIRECT_ADDRESING;
					symbol = SearchSymbol(sourceOperand);
					if (!symbol) {
						insertToSymbolTable(sourceOperand, *newIC, line_counter, FALSE, FALSE, FALSE);
					}
				}
				else {
					addToErrorList("Unrecognized operand", line_counter, ERROR, Error_Head);
					currentFlag = FALSE;
				}

				if (currentFlag == TRUE && commandNumber == LEA_COMMAND && srcFlag != DIRECT_ADDRESING) {
					addToErrorList("The source operand of the LEA command must be a label", line_counter, ERROR, Error_Head);
					currentFlag = FALSE;
				}

				if (currentFlag == TRUE) {
					if (bothFlags == ONE_OPERAND) {
						if (srcFlag == IMMEDIATE_ADDRESING && commandNumber != PRN_COMMAND) {
							addToErrorList("An immediate address cannot be obtained for this command",
								line_counter, ERROR, Error_Head);
							currentFlag = FALSE;
						}
						else {
							destinationOperand = sourceOperand;
							DestFlag = srcFlag;
							returnDestValue = returnSrcValue;

							sourceOperand = NULL;
							srcFlag = NIL_ADDRESING;
							returnSrcValue = FALSE;

							(*newIC) += 2;
						}
					}
					else {
						destinationOperand = tokenizeString(NULL, "\n");

						if (strchr(destinationOperand, ',')) {
							currentFlag = FALSE;
							addToErrorList("Extra comma is found after second operand", line_counter, ERROR, Error_Head);
						}
						else  if ((flagRemove = deleteSpaces(&destinationOperand, NORMAL_DELETE)) != REMOVED_SPACES) {
							currentFlag = FALSE;
							if (flagRemove == EXTRA_CONTENT) {
								addToErrorList("External content after second operand of command", line_counter, ERROR, Error_Head);
							}
							else {
								addToErrorList("No second operand found", line_counter, ERROR, Error_Head);
							}
						}
					}
				}
				if (currentFlag == TRUE && bothFlags == TWO_OPERANDS) {
					(*newIC) += 3;
					if ((returnDestValue = IsDirectRegister(destinationOperand)) != FALSE) {
						DestFlag = DIRECT_REGISTER_ADDRESING;
						if (srcFlag == DIRECT_REGISTER_ADDRESING || srcFlag == INDIRECT_REGISTER_ADDRESING) {
							(*newIC)--;
						}
					}
					else if ((returnDestValue = IsDirectRegister(destinationOperand)) != FALSE) {
						DestFlag = INDIRECT_REGISTER_ADDRESING;
						if (srcFlag == INDIRECT_REGISTER_ADDRESING || srcFlag == DIRECT_REGISTER_ADDRESING) {
							(*newIC)--;
						}
					}
					else if ((returnDestValue = checkIfIsImmediate(destinationOperand, line_counter, Error_Head)) < MAX_NUM_IMMEDIATE
						) {
						if (destinationOperand[0] != '#') {
							addToErrorList("An immediate number must be written with a # sign", line_counter, ERROR, Error_Head);
							currentFlag = FALSE;
						}
						else  if (commandNumber != CMP_COMMAND) {
							addToErrorList("The second operand of an instruction cannot be immediate", line_counter, ERROR, Error_Head);
							currentFlag = FALSE;
						}
						else {
							DestFlag = IMMEDIATE_ADDRESING;
						}
					}
					else if (isLabel(destinationOperand, line_counter, USAGE, Error_Head) != FALSE) {
						DestFlag = DIRECT_ADDRESING;
						symbol = SearchSymbol(destinationOperand);
						if (!symbol) {
							insertToSymbolTable(destinationOperand, ICfirst, line_counter, FALSE, FALSE, FALSE);
							returnDestValue = FALSE;
						}
						else {
							returnDestValue = isCompleteSymbol(symbol);
						}
					}
					else {
						addToErrorList("The second operand of not a valid operand", line_counter, ERROR, Error_Head);
						currentFlag = FALSE;
					}
				}

				if (currentFlag == TRUE && commandNumber == LEA_COMMAND && DestFlag == IMMEDIATE_ADDRESING) {
					addToErrorList("The Destination Operand of the LEA instruction must be a label or a register", line_counter, ERROR, Error_Head);
					currentFlag = FALSE;
				}
			}
		}
		if (currentFlag == TRUE) {
			addCmdsFirstPass(commandNumber, sourceOperand, srcFlag, returnSrcValue, destinationOperand, DestFlag, returnDestValue, line_counter, ICfirst);
		}
	}
}

int IsDirectRegister(char* word) {
	static char* REGISTERS_ARR[REGISTERS_NUM] = { "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7" };
	int i; 
	for (i = 0; i < REGISTERS_NUM; i++)
		if (strcmp(word, REGISTERS_ARR[i]) == 0)
			return i;
	return FALSE;
}

int checkIfIsIndirectRegister(char* word) {
	static char* REGISTERS_ARR[REGISTERS_NUM] = { "*r0", "*r1", "*r2", "*r3", "*r4", "*r5", "*r6", "*r7" };
	int k; 
	for (k = 0; k < REGISTERS_NUM; k++)
		if (strcmp(word, REGISTERS_ARR[k]) == 0)
			return k;
	return FALSE;
}

int checkIfIsImmediate(char* mystr, int line_counter, error_node_ptr* Error_Head) {
	char* endptr = NULL;
	int tmp_num;

	if (mystr[0] == '#') {
		tmp_num = strtol(mystr + 1, &endptr, BASE_NUM);
	}
	else {
		tmp_num = strtol(mystr, &endptr, BASE_NUM);
	}

	if (*endptr != '\0') {
		tmp_num = MAX_NUM_IMMEDIATE
			+ 1;
	}
	else if ((tmp_num < MIN_NUM_IMMEDIATE) || (tmp_num > MAX_NUM_IMMEDIATE)) {
		addToErrorList("Exceeded the allowed size", line_counter, ERROR, Error_Head);
		tmp_num = MAX_NUM_IMMEDIATE + 1;
	}
	return tmp_num;
}

bool isHasSpace(char* strArr) {
	int len = strlen(strArr);
	int k;
	for (k = 0; k < len; k++) {
		if (isspace(strArr[k])) {
			return TRUE;
		}
	}
	return FALSE;
}

int commasNumber(char* strArr) {
	int k;
	int len;
	int counter = 0;
	len = strlen(strArr);
	for (k = 0; k < len; k++) {
		if (strArr[k] == ',') {
			counter++;
		}
	}
	return counter;
}

