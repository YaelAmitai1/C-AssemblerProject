/**
 * preprocessor.h:
 * ---------------------------------
 * Header file for the preprocessor.c source file.
 * Contains declarations for functions and data structures used in preprocessor.c.
 * 
 */

typedef struct node_m { /* Node structure for Macro (MCR) */
    char* name; /* Name of the macro */
    char* content; /* Content of the macro */
    struct node_m* next; /* Pointer to the next node in the list */
} mcrNode;

/**
 * Parses macros (MCRs) from a source file and processes them.
 * 
 * @param sfp Pointer to the source file to be processed
 * @param file_name Name of the file without extension
 * @return TRUE if the parsing and processing were successful, FALSE otherwise
 */
int preprocessor(FILE *sfp, char *file_name);

/**
 * Adds a new node to the end of the macro (MCR) linked list.
 * 
 * @param head Pointer to the head of the macro list
 * @param tail Pointer to the tail of the macro list
 * @param name Name of the macro to be added
 */
void addNodeMcr(mcrNode **head, mcrNode **tail, char *name);

/**
 * Inserts content into an existing macro (MCR) node in the linked list.
 * 
 * @param string Content to be inserted into the macro node
 * @param head Pointer to the head of the macro list
 * @param tail Pointer to the tail of the macro list
 */
void enterMcrContent(char *string, mcrNode **head, mcrNode **tail);

/**
 * Checks if a given string consists of a single word.
 * 
 * @param string String to be checked
 * @return TRUE if the string contains only one word, FALSE otherwise
 */
int isOneWord(char *string);

/**
 * Verifies if a given word is a valid macro (MCR) name.
 * 
 * @param word Word to be checked
 * @param head Pointer to the head of the macro list
 * @return TRUE if the word is a valid macro name, FALSE otherwise
 */
int isMcr(char *word, mcrNode *head);

/**
 * Extracts the macro (MCR) name from a full line command.
 * 
 * @param string Full line command to extract the macro name from
 * @return Pointer to the extracted macro name, NULL if extraction fails
 */
char* takeMcrName(char *string);

/**
 * Checks if a given macro (MCR) name already exists in the macro list.
 * 
 * @param name Macro name to be checked
 * @param head Pointer to the head of the macro list
 * @return TRUE if the name does not exist in the list, FALSE otherwise
 */
int checkMcrExist(char *name, mcrNode *head);

/**
 * Writes the content of a macro (MCR) to a specified file.
 * 
 * @param string Name of the macro to find in the list
 * @param head Pointer to the head of the macro list
 * @param dfp Pointer to the file to write the macro content to
 * @return TRUE if writing the macro content was successful, FALSE otherwise
 */
int writeMcrContent(char *string, mcrNode *head, FILE *dfp);

/**
 * Frees all nodes in the macro (MCR) linked list.
 * 
 * @param head Pointer to the head of the macro list
 */
void freeList(mcrNode *head);

