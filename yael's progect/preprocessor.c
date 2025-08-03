/**
 * preprocessor.c
 * ------------------
 * This file contains functions for the preprocessor phase of the input file,
 * which includes parsing and handling macros (MCRs).
 * 
 */

#include "listsFunction.h"
#include "definitions.h"
#include "preprocessor.h"
#include "fileFunctions.h"
#include "firstPass.h"

int preprocessor(FILE *sfp, char *file_name) {
    FILE *dfp; /* File to write the macro-parsed output with ".am" extension */
    mcrNode *head = NULL, *tail = NULL; /* Head and tail of the macro linked list */
    char* command, *command_copy, *mcr_name; /* Full command line, its copy, and the macro name */
    char* tempLine;
    char tempLineStr[250];
    int isInside = 0, mcrInFile = 0; /* Flags to check if inside macro definition and if any macros are present in the file */

    /* Open the file for writing with .am extension */
    dfp = openFile(file_name, "w", am_EXTENTION);

    /* Allocate memory for command and its copy */
    command = (char*)malloc(sizeof(char) * MAX_LINE_LENGTH + 1);
    if (command == NULL)
        return FALSE;

    command_copy = (char*)malloc(sizeof(char) * MAX_LINE_LENGTH + 1);
    if (command_copy == NULL) {
        free(command);
        return FALSE;
    }

    /* Process each line from the source file */
    while (fgets(command, MAX_LINE_LENGTH, sfp) != NULL) {
        strcpy(command_copy, command);
        tempLine = removeBlanks(command_copy);
        strcpy(tempLineStr, tempLine);
        free(tempLine);

        if (isInside) {
            /* Inside a macro definition; add line to macro content until "endmacr" is found */
            if (isOneWord(command) == TRUE && strstr(command, "endmacr")) {
                isInside = 0;
                continue;
            }
            enterMcrContent(command, &head, &tail);
            continue;
        } else if ((strstr(command, "macr") == NULL) || (strstr(tempLineStr, "macr") != tempLineStr)) {
            /* Line does not contain "macr"; write it directly if it is a valid macro name */
            if (isOneWord(command) == TRUE && mcrInFile) {
                if (writeMcrContent(command, head, dfp) == TRUE)
                    continue;
            }
            fprintf(dfp, "%s", command_copy);
            continue;
        } else {
            /* Line contains "macr"; process new macro definition */
            if (isMcr(command_copy, head) == TRUE) {
                mcrInFile = 1;
                isInside = 1;
                if ((mcr_name = takeMcrName(command)) == NULL) {
                    break;
                }
                addNodeMcr(&head, &tail, mcr_name);
                continue;
            } else {
                fprintf(dfp, "%s", command_copy);
                continue;
            }
        }
    }

    /* Free allocated memory and close file */
    free(command);
    free(command_copy);

    if (mcrInFile) {
        freeList(head);
    }
    fclose(dfp);

    return TRUE;
}

void addNodeMcr(mcrNode** head, mcrNode** tail, char* name) {
    mcrNode *new = (mcrNode*)malloc(sizeof(mcrNode)); /* New macro node */
    if (new == NULL)
        return;
    new->name = name;
    new->content = NULL;
    new->next = NULL;

    if (*head == NULL) {
        /* If list is empty, set new node as head */
        *head = new;
    } else if ((*head)->next == NULL) {
        /* If list has one node, add new node after the head */
        (*head)->next = new;
        *tail = (*head)->next;
    } else {
        /* If list has more nodes, append new node to the end */
        (*tail)->next = new;
        *tail = new;
    }
}

void enterMcrContent(char* string, mcrNode** head, mcrNode** tail) {
    mcrNode* ptr; /* Pointer to traverse the macro linked list */
    if (*tail == NULL) {
        ptr = *head;
    } else {
        ptr = *tail;
    }
    if (ptr->content == NULL) {
        /* Allocate and copy content to the new macro node */
        ptr->content = (char*)malloc(strlen(string) + 1);
        if (ptr->content == NULL) {
            return;
        }
        strcpy(ptr->content, string);
    } else {
        /* Reallocate and append new content to existing macro node */
        ptr->content = (char*)realloc(ptr->content, strlen(ptr->content) + 1 + strlen(string) + 1);
        if (ptr->content == NULL) {
            return;
        }
        strcat(ptr->content, string);
    }
}

int isOneWord(char* string) {
    char *copy; /* Copy of the input string */
    char *white_space = " \t\v\f\r\n"; /* All possible white spaces */
    copy = (char*)malloc(strlen(string) + 1);
    if (copy == NULL) {
        exit(0);
    }
    strcpy(copy, string);
    /* Check if the string contains only one word */
    if (strtok(copy, white_space) == NULL) {
        free(copy);
        return FALSE;
    }
    if (strtok(NULL, white_space) == NULL) {
        free(copy);
        return TRUE;
    }
    free(copy);
    return FALSE; /* More than one word */
}

int isMcr(char* string, mcrNode* head) {
    char *white_space = " \t\v\f\r"; /* All possible white spaces */
    char *p, *copy; /* p is the result of strtok, copy is a cleaned copy of the input string */
    size_t i;

    copy = removeBlanks(string);

    /* Check for illegal punctuation marks */
    for (i = 0; i < strlen(copy); i++) {
        if (ispunct(copy[i]) && (copy[i] != '_')) {
            free(copy);
            return FALSE;
        }
    }

    /* Validate macro syntax */
    p = strtok(copy, white_space);
    if (strcmp(p, "macr")) {
        free(copy);
        return FALSE;
    }
    if ((p = strtok(NULL, white_space)) == NULL) {
        free(copy);
        return FALSE;
    }

    if (isDirective(p) != FALSE || isCommand(p) != FALSE) {
        free(copy);
        return FALSE;
    }

    if (checkMcrExist(p, head) == FALSE) {
        free(copy);
        return FALSE;
    }

    if ((p = strtok(NULL, white_space)) != NULL) {
        free(copy);
        return FALSE;
    }

    free(copy);
    return TRUE;
}

char* takeMcrName(char* string) {
    char* p, *new_line, *mcr_name; /* p is the result of strtok, new_line is cleaned line, mcr_name is the macro name */
    char *white_space = " \t\v\f\r"; /* All possible white spaces */

    if ((new_line = removeBlanks(string)) == NULL) {
        return NULL;
    }
    mcr_name = (char*)malloc(strlen(new_line) + 1);
    if (mcr_name == NULL) {
        return NULL;
    }
    p = strtok(new_line, white_space);
    p = strtok(NULL, white_space);
    strcpy(mcr_name, p);
    free(new_line);
    return mcr_name;
}

int writeMcrContent(char* string, mcrNode* head, FILE *dfp) {
    mcrNode* ptr = head; /* Pointer to traverse the macro linked list */
    char *white_space = " \t\v\f\r"; /* All possible white spaces */
    char *copy; /* Cleaned copy of the input string */
    copy = removeBlanks(string);
    strtok(copy, white_space);

    /* Find and write the content of the macro to the file */
    while (ptr != NULL) {
        if (!strcmp(ptr->name, copy)) {
            fprintf(dfp, "%s", ptr->content);
            free(copy);
            return TRUE;
        }
        ptr = ptr->next;
    }
    free(copy);
    return FALSE;
}

int checkMcrExist(char* name, mcrNode* head) {
    mcrNode* ptr = head; /* Pointer to traverse the macro linked list */
    if (head == NULL) {
        return TRUE;
    }
    /* Check if the macro name already exists in the list */
    while (ptr != NULL) {
        if (!strcmp(ptr->name, name)) {
            return FALSE;
        }
        ptr = ptr->next;
    }
    return TRUE;
}

void freeList(mcrNode* head) {
    mcrNode* ptr; /* Pointer to traverse and free nodes in the macro linked list */
    while (head != NULL) {
        ptr = head;
        head = head->next;
        free(ptr->name);
        free(ptr->content);
        free(ptr);
    }
}

