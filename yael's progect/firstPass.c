/** yael amitai & mali wachholder
 *
 * firstPass.c
 * ------------------
 * A file that includes various functions for performing the "first pass" on a given file.
*/

#include "listsFunction.h"
#include "firstPass.h"
#include "definitions.h"
#include "symbolTable.h"
#include "firstPassHelper.h"


void firstPass(FILE *file, int *newIC, int *newDC, error_node_ptr* Error_Head)
{

    char line[MAX_LINE_LENGTH]; /*a line in the given file*/
    char *currentWord; /*specipic word in a line in the given file*/
    char* labelBuffer; /*temporary label name saver*/
    char* tempLine; /*temporary line saver*/
    int lineCounter = 0; /*count the line number*/
    int flag; /*represent the type of directive or command.*/
    int n; /*store the length of a line*/
    char charRead; /*used to read and discard characters from the file*/
    ptrOfSymbol newTempSymble; /*a pointer to a symbol in the symbol table.*/

    while (fgets(line, MAX_LINE_LENGTH+1, file)){
        lineCounter++;
        tempLine=line;
        if (isCommentLine(line) || deleteSpaces(&tempLine, FIRST_DELETE) == EMPTY_SPACE){
            continue;
        }

        n=strlen(line);
        if(n==MAX_LINE_LENGTH){
            addToErrorList("Line exceeded the length limit", lineCounter, ERROR, Error_Head);
	    charRead=(char)getc(file);
            while(charRead!='\n'){
                charRead=(char)getc(file);
            }
            continue;
        }

	currentWord = tokenizeString(tempLine, " \t\n");

        if ((flag=isDirective(currentWord)) != FALSE){
            directiveManager(flag, lineCounter, newDC, FALSE, newIC, Error_Head);
        }
	else if ((flag=isCommand(currentWord)) != FALSE){
	            cmdManager(flag, lineCounter, newIC, Error_Head);
        }
	else if (isLabel(currentWord, lineCounter, DEFINITION, Error_Head) != FALSE){
            labelBuffer=currentWord;
            newTempSymble=SearchSymbol(labelBuffer);
            currentWord = tokenizeString(NULL, "\n");
            if (deleteSpaces(&currentWord, FIRST_DELETE) == EMPTY_SPACE){
                addToErrorList("No input detected after label Definition", lineCounter, ERROR, Error_Head);
                continue;
            }

            currentWord = tokenizeString(currentWord, " \t");

            if((flag=isCommand(currentWord)) != FALSE){

                if (!newTempSymble){
                    insertToSymbolTable(labelBuffer, *newIC, lineCounter, FALSE, TRUE, TRUE);
                }

                else{
                    if (isExternalSymbol(newTempSymble)==TRUE){
                        addToErrorList("Defining a label which is External", lineCounter, ERROR, Error_Head);
                        continue;
                    }
                    SetSymbolAdress(newTempSymble, *newIC);
                    SetSymbolComplete(newTempSymble, TRUE);
                    SetSymbolOP(newTempSymble, TRUE);
                }

                cmdManager(flag, lineCounter, newIC, Error_Head);
            }

            else if((flag=isDirective(currentWord)) != FALSE){

                if (!newTempSymble){
                    insertToSymbolTable(labelBuffer, *newDC, lineCounter, FALSE, FALSE, TRUE);
                }
                else{
                    SetSymbolAdress(newTempSymble, *newDC);
                    SetSymbolComplete(newTempSymble,TRUE);
                }

                directiveManager(flag, lineCounter, newDC, TRUE, newIC, Error_Head);
            }
            else{
                addToErrorList("Unrecognized second operator", lineCounter, ERROR, Error_Head);
            }
        }
    }

    UpdateSymbols(*newIC);

    if ((newTempSymble=find_missing())){
        while(newTempSymble){
            addToErrorList("Undeclared Symbol", symbolLineNum(newTempSymble), ERROR, Error_Head);
            newTempSymble=find_missing();
        }
    }
    else{
        UpdateDataAddress(*newIC);
        UpdateEntryList();
    }
}

int isDirective(char * word){
	static char* DIRECTIVES[NUM_OF_DIRECTIVES] = { ".data",".string",".entry",".extern" };

	int k;
    for(k=0;k<NUM_OF_DIRECTIVES;k++)
        if (strcmp(word,DIRECTIVES[k])==0)
            return k;
    return FALSE;
}

int isCommand(char * word){
	static char* COMMAND_STRING[NUM_OF_COMMANDS] = { "mov","cmp","add","sub","lea","clr","not","inc","dec","jmp","bne","red","prn","jsr","rts","stop" }; 
	int i;
    for(i=0;i<NUM_OF_COMMANDS;i++)
        if (strcmp(word,COMMAND_STRING[i])==0)
            return i; 
    return FALSE;
}

int isLabel(char *temp_string, int lineCounter, labelType typeOfLabel, error_node_ptr* Error_Head){
	int k; 
	int len=strlen(temp_string);/*length of the label name*/
	int flag =TRUE; /*flag to return if the given string is label or not*/

	if(!isalpha(temp_string[0])){
	   	addToErrorList("Label definition without an opening letter", lineCounter, ERROR, Error_Head);
		flag =FALSE;
	}
	else if(typeOfLabel==DEFINITION &&temp_string[len-1]!= ':'){
   		addToErrorList("Label without \":\" character", lineCounter, ERROR, Error_Head);
		flag=FALSE;
	}
 	else if(typeOfLabel==DEFINITION){
		len--;
		temp_string[len]= '\0';
	}
	else if(typeOfLabel==USAGE && temp_string[len-1]== ':'){
		addToErrorList("Label usage must be without \":\" character", lineCounter, ERROR, Error_Head);
		flag=FALSE;
	}
	else{
		if (len>MAX_SYMBOL_SIZE){
			addToErrorList("Label length exceeds the limit", lineCounter, ERROR, Error_Head);
			flag=FALSE;
        	}
		else{
			k=1;
			while (flag==TRUE && k<len){
				if (!isalpha(temp_string[k]) && !isdigit(temp_string[k])){
					addToErrorList("A label must be comprised form letters and digits only", lineCounter, ERROR, Error_Head);
					flag=FALSE;
				}
 				k++;
			}
		}
	}
	return flag;
}

char *tokenizeString(char *word, char const *delimiters)
{
	static char  *soruce = NULL; /*source string*/
	char  *ptr,  *stringToReturn = 0; /*pointer to string to return*/
	if (word != NULL){
		soruce = word;
	}
	if (soruce == NULL || soruce[0]=='\n'){
		return NULL;
	}
	else if ((ptr = strpbrk (soruce, delimiters)) != NULL){
		*ptr  = 0; 
		stringToReturn = soruce;
		soruce = ++ptr;
	}
	else if (*soruce){
		stringToReturn = soruce;
		soruce = NULL;
	}
	return stringToReturn;
}

int deleteSpaces(char **word, int RemoveCase)
{
	char *charPtr;/* A pointer to a character, utilized to step through each character in the given string.*/
	int flag=REMOVED_SPACES;

	if (*word==NULL){
		flag=EMPTY_SPACE;
	}
	else{
		charPtr=*word;
		while((*charPtr)!='\"' && isspace(*charPtr)){
			charPtr++;
		}
		if (charPtr[0]=='\0'){
			flag=EMPTY_SPACE;
		}
		else{
			*word=charPtr;
			if (RemoveCase!=FIRST_DELETE){
				while(!isspace(*charPtr) && *charPtr!='\0'){
					charPtr++;
				}
				if (*charPtr!='\0'){
					*charPtr=0;
					charPtr++;
					while(isspace(*charPtr)){
						charPtr++;
					}
					if (*charPtr!='\0'){
						flag=EXTRA_CONTENT;
					}
 				}
			}
		}
	}
	return flag;
}

char* removeBlanks(char* word)
{
	int start=0, end=0;
	int wordLength = (int)strlen(word), i;
	char *new_word;    /* Pointer to a character array intended to hold the modified string.*/

	new_word = (char*)malloc(wordLength+1);
	if(new_word==NULL)
		return NULL;

	for(i=0; i<wordLength; i++){
		if(!isspace(word[i])){
			start=i;	
			break;
		}
	}
	for(i=wordLength-1; i>=0; i--){
		if(!isspace(word[i])){
			end=i;	
			break;
		}
	}
	memcpy(new_word,&word[start],end-start+1);
	new_word[end-start+1] = '\0';
	return new_word;
}

