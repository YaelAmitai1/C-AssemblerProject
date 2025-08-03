/**
 * listsFunction.h:
 * ------------------------------------
 * Header file for listsFunction file.
*/

#include "definitions.h"

/* Enumeration for operand types */
enum OPERAND_TYPES {SOURCE_OPERAND, DEST_OPERAND};

/* Enumeration for encoding types */
enum ENCODING_TYPES {ABSOLUTE_ENCODING, EXTERNAL_ENCODING, RELOCATABLE_ENCODING};

/* Enumeration for word types */
enum WORDS_NUMBER {FIRST_WORD, IMMEDIATE_WORD, REGISTER_WORD};

/* Constant for first word encoding */
#define FIRST_WORD_ENCODING 4

/***************************************DATA LIST***********************************/

/* Pointer type for data linked list nodes */
typedef struct dataNodeStruct *data_ptr;

/* Definition of a data node */
typedef struct dataNodeStruct {
    int address; /* Address of the data */
    unsigned int value:15; /* Binary representation of the data */
    data_ptr next; /* Pointer to the next node in the list */
} Data_node;

/**
 * Inserts a new data node with the given number into the data list.
 * @param number Value to insert
 * @param DC Data counter
*/
void insertToDataList(int number, int DC);

/**
 * Updates the given node to be the head of the data list.
 * @param node Node to set as head
*/
void returnDataHead(data_ptr *node); /* Used only in file fileFunctions.c */

/**
 * Updates the addresses of data entries using the final instruction counter (IC).
 * @param IC Instruction counter
*/
void UpdateDataAddress(int IC);

/**
 * Retrieves the numerical value stored in the given data node.
 * @param node Data node
 * @return Data value
*/
unsigned short getDataValue(data_ptr node); /* Used only in file fileFunctions.c */

/**
 * Returns the next node in the data list from the given node.
 * @param node Current node
 * @return Next node
*/
data_ptr getNextData(data_ptr node); /* Used only in file fileFunctions.c */

/**
 * Retrieves the address of the given data node.
 * @param node Data node
 * @return Address of the node
*/
int getDataAddress(data_ptr node); /* Used only in file fileFunctions.c */

/**
 * Frees the memory allocated for the entire data list.
*/
void freeDataList();

/*******************************ERROR LIST************************************/

/* Enumeration for error types */
typedef enum {ERROR, WARNING, NOTHING} errorTypes;

/* Pointer type for error list nodes */
typedef struct errorNodeStruct *error_node_ptr;

/* Definition of an error node */
struct errorNodeStruct {
    errorTypes type; /* Type of error */
    char errorTxt[MAX_LINE_LENGTH]; /* Error message */
    int lineNumber; /* Line number where the error occurred */
    error_node_ptr next; /* Pointer to the next node */
};

/**
 * Allocates and initializes a new error node.
 * @return Pointer to the new error node
*/
error_node_ptr AllocateNewErrorNode(); 

/**
 * Adds a new error node with the specified details to the error list.
 * @param Msg Error message
 * @param LineNum Line number of the error
 * @param errorType Type of the error
 * @param Error_Head Pointer to the head of the error list
*/
void addToErrorList(char *Msg, int LineNum, errorTypes errorType, error_node_ptr* Error_Head);

/**
 * Prints all error nodes to a specified file.
 * @param fileName Name of the file to which errors will be printed.
 * @param Error_Head Pointer to the head of the error list.
*/
void errorListPrinting(char *fileName, error_node_ptr Error_Head);

/**
 * Checks if there are any errors in the error list.
 * @return NOTHING if no errors are present, ERROR otherwise (even if there are warnings).
 * @param Error_Head Pointer to the head of the error list.
*/
errorTypes checkIfHasError(error_node_ptr Error_Head);

/**
 * Frees the memory allocated for the error list.
 * @param Error_Head Pointer to the head of the error list.
*/
void freeErrorList(error_node_ptr* Error_Head);


/*******************************INSTRUCTION LIST*****************************/

/* Enumeration for addressing methods in assembly instructions */
enum ADDRESSING_TYPES {IMMEDIATE_ADDRESING, DIRECT_ADDRESING, INDIRECT_REGISTER_ADDRESING, DIRECT_REGISTER_ADDRESING, NIL_ADDRESING};

/* Enumeration for jump instruction parameters addressing methods */
enum JMP_PARAMS_ADDRESSING {IMMEDIATE_JMP, LABEL_JMP, NIL_JMP, REGISTER_JMP};

/* Struct for encoding the first word in an instruction */
typedef struct {
    unsigned int ARE: 3; /* Addressing and encoding type */
    unsigned int DestAddressing: 4; /* Destination addressing mode */
    unsigned int SourceAddressing: 4; /* Source addressing mode */
    unsigned int Opcode: 4; /* Operation code */
} FirstWord;

/* Struct for encoding an immediate value */
typedef struct {
    unsigned int ARE: 3; /* Addressing and encoding type */
    unsigned int Immidiate: 12; /* Immediate value */
} ImmediateWord;

/* Struct for encoding register information */
typedef struct {
    unsigned int ARE: 3; /* Addressing and encoding type */
    unsigned int DestRegister: 3; /* Destination register */
    unsigned int SourceRegister: 3; /* Source register */
} RegisterWord;

/* Union for different types of instruction words */
typedef union {
    FirstWord FIRST; /* First word of the instruction */
    ImmediateWord immediate; /* Immediate value */
    RegisterWord reg; /* Register information */
} word_union;

/* Pointer type for instruction nodes in the list */
typedef struct wnode * instructionsListPtr;

/* Definition of an instruction node */
typedef struct wnode {
    int type; /* Type of word (e.g., first word, immediate, register) */
    int address; /* Address of the instruction */
    word_union current_word; /* Actual word data */
    instructionsListPtr next; /* Pointer to the next instruction node */
} Instruction_node;

/**
 * Adds a command and its operands to the instruction list.
 * @param command Opcode of the command.
 * @param SourceOperand Source operand of the command.
 * @param SourceFlag Addressing mode of the source operand.
 * @param returnValueSource Value of the source operand (register or address).
 * @param DestOperand Destination operand of the command.
 * @param DestFlag Addressing mode of the destination operand.
 * @param returnValueDest Value of the destination operand (register or address).
 * @param LineNum Line number in the source file.
 * @param IC Current instruction counter value.
*/
void addCmdsToWordsList(int command, char *SourceOperand, int SourceFlag, int returnValueSource, char *DestOperand, int DestFlag, int returnValueDest, int LineNum, int IC);

/**
 * Adds a jump command instruction to the instruction list.
 * @param commandNum Opcode of the jump command.
 * @param DestOperand Destination operand of the jump command.
 * @param returnValueDest Value of the destination operand (number or 0 if label).
 * @param param1 Value of the first jump parameter (0 if not used).
 * @param param1_flag Addressing type of the first parameter.
 * @param param1_char String representation of the first parameter (NULL if not a label).
 * @param param2 Value of the second jump parameter (0 if not used).
 * @param param2_flag Addressing type of the second parameter.
 * @param param2_char String representation of the second parameter (NULL if not a label).
 * @param LineNum Line number in the source file.
 * @param IC Current instruction counter value.
*/
void addJumpCmds(int commandNum, char *DestOperand, int returnValueDest, int param1, int param1_flag, char *param1_char, int param2, int param2_flag, char *param2_char, int LineNum, int IC);

/**
 * Updates the given node to be the head of the instructions list.
 * @param node Pointer to the node to be updated as the new head of the list.
 */
void returnInstructionsHeadNode(instructionsListPtr *node); 

/**
 * Sets the register word for a specific operand in the instruction node.
 * @param current Pointer to the current instruction node in the instructions list.
 * @param OperandType Type of the operand (SOURCE_OPERAND or DESTINATION_OPERAND).
 * @param value Value to be set in the register word.
 */
void registerWordSetting(instructionsListPtr current, int OperandType, int value);

/**
 * Sets the immediate word in the instruction node based on various parameters.
 * @param Command_Operand_Flag Addressing mode for the command operand (IMMEDIATE_ADDRESING or DIRECT_ADDRESING).
 * @param Jump_Operand_Flag Addressing mode for the jump operand (IMMEDIATE_JMP or LABEL_JMP).
 * @param Current Pointer to the current instruction node in the instructions list.
 * @param Value Value to be set in the immediate word.
 * @param IC Current instruction counter.
 * @param str String representation of the operand (used only if Jump_Operand_Flag is LABEL_JMP).
 */
void wordSetting(int Command_Operand_Flag, int Jump_Operand_flag, instructionsListPtr Current, int Value, int IC, char *str);

/**
 * Adds a new instruction node to the end of the instructions list.
 * If the list is empty, the new node becomes the head and the tail of the list.
 * If the list is not empty, the new node is added to the end and becomes the new tail.
 * @param node Pointer to the instruction node to be added to the list.
 */
void insertToWordsList(instructionsListPtr node);

/**
 * Allocates memory for a new instruction node, initializes its fields with the given address,
 * and returns a pointer to the newly created node.
 * @param address Address to be set for the new instruction node.
 * @return Pointer to the newly created instruction node.
 */
instructionsListPtr allocateNewInstuctionNode(int address);

/**
 * Retrieves the binary value of the word stored in the specified instruction node.
 * @param node Pointer to the instruction node.
 * @return Pointer to the binary value of the word.
 */
unsigned short int *getBinaryValueOfWord(instructionsListPtr node);

/**
 * Retrieves the next instruction node in the list after the given node.
 * @param node Pointer to the current instruction node.
 * @return Pointer to the next instruction node.
 */
instructionsListPtr getNextInstruction(instructionsListPtr node);

/**
 * Retrieves the address of the specified instruction node.
 * @param node Pointer to the instruction node.
 * @return Address of the instruction node.
 */
int getInstructionAddress(instructionsListPtr node);

/**
 * Frees the memory allocated for the entire instructions list.
 */
void freeInstructionslist();

        /*******************************FIRST PASS LIST********************************/

typedef struct { 
    int commandNumber;                /* Command number as defined by the commands enum. */
    char DestOperand[MAX_SYMBOL_SIZE];/* String to hold the destination operand. */
    int returnValueDest;              /* Numerical value of the destination operand (if not a label, register, or immediate). */
    int DestFlag;                    /* Flag indicating the addressing method for the destination operand. */
    char SourceOperand[MAX_SYMBOL_SIZE];/* String to hold the source operand. */
    int SourceFlag;                  /* Flag indicating the addressing method for the source operand. */
    int returnValueSource;           /* Numerical value of the source operand (if not a label, register, or immediate). */
    int LineNumber;                  /* Line number in the .as file from which the command was read. */
    int IC;                          /* Instruction counter for the word. */
} CmdFlags;

typedef struct {
    int commandNumber;                /* Command number as defined by the commands enum. */
    char DestOperand[MAX_SYMBOL_SIZE];/* String to hold the destination operand. */
    int returnValueDest;              /* Numerical value or flag indicating whether the destination symbol is complete. */
    int param1;                       /* Value of the first parameter (label, register, or immediate). */
    int param1_flag;                 /* Encoding for the first parameter (jump or label). */
    char param1_char[MAX_SYMBOL_SIZE];/* String representation of the first parameter if it's a label. */
    int param2;                       /* Value of the second parameter (label, register, or immediate). */
    int param2_flag;                 /* Encoding for the second parameter (jump or label). */
    char param2_char[MAX_SYMBOL_SIZE];/* String representation of the second parameter if it's a label. */
    int LineNumber;                  /* Line number in the .am file from which the command was read. */
    int IC;                          /* Instruction counter for the word. */
} jumpFlagsNode;

typedef union { 
    jumpFlagsNode jump_command;     /* Represents a jump command. */
    CmdFlags command;                /* Represents a regular command. */
} cmdListNode;

typedef struct cmdNumStruct* firstPassListPtr;  /* Pointer to a node in the first pass list. */

typedef struct cmdNumStruct {
    bool isJump;                    /* Flag indicating if the command is a jump type. */
    cmdListNode current;            /* Union holding the command data. */
    firstPassListPtr next;          /* Pointer to the next node in the list. */
} numberOfCmdNode;

/**
 * Adds a jump type command to the First Pass List with the given attributes.
 * @param commandNum Command number of the jump type command.
 * @param DestOperand String representing the destination operand.
 * @param returnValueDest Numerical value or flag indicating the status of the destination operand.
 * @param param1 Value of the first parameter (label, register, or immediate).
 * @param param1_flag Encoding of the first parameter (jump or label).
 * @param param1_char String representation of the first parameter if it's a label.
 * @param param2 Value of the second parameter (label, register, or immediate).
 * @param param2_flag Encoding of the second parameter (jump or label).
 * @param param2_char String representation of the second parameter if it's a label.
 * @param LineNum Line number where the command was found.
 * @param IC Instruction counter for the command.
 */
void addFirstPassJump(int commandNum, char *DestOperand, int returnValueDest, int param1, int param1_flag, char *param1_char, int param2, int param2_flag, char *param2_char, int LineNum, int IC);

/**
 * Adds a non-jump type command to the First Pass List with the given attributes.
 * @param commandNumber Command number of the command.
 * @param SourceOperand String representing the source operand.
 * @param SourceFlag Flag indicating the addressing method for the source operand.
 * @param returnValueSource Numerical value or flag for the source operand.
 * @param DestOperand String representing the destination operand.
 * @param DestFlag Flag indicating the addressing method for the destination operand.
 * @param returnValueDest Numerical value or flag for the destination operand.
 * @param LineNumber Line number where the command was found.
 * @param IC Instruction counter for the command.
 */
void addCmdsFirstPass(int commandNumber, char *SourceOperand, int SourceFlag, int returnValueSource, char *DestOperand, int DestFlag, int returnValueDest, int LineNumber, int IC);

/**
 * Converts the data in the first-pass list to machine code instructions and stores them in the instructions list.
 */
void firstPassListMoveToWordsList();

/**
 * Adds a node from the First Pass List to the Instructions List, converting it to assembly word format.
 * @param node Pointer to the node to be added to the Instructions List.
 */
void addFirstpassToInstructions(firstPassListPtr node);

/**
 * Frees the memory allocated for the First Pass List when it is no longer needed.
 */
void firstPasslistFree();


        /****************************ENTRY LIST********************************/

typedef struct entry_node_struct * entry_node_ptr; /* Pointer to an entry node. */

typedef struct entry_node_struct {  /* Node in the linked list for entry labels. */
    int address;                    /* Address of the symbol. */
    char symbol[MAX_SYMBOL_SIZE];   /* Name of the symbol. */
    entry_node_ptr next;            /* Pointer to the next node in the list. */
} Entry_node;

/**
 * Inserts a new entry node with the given symbol and address into the entry list.
 * @param symbol The symbol name to be stored in the new entry node.
 * @param address The address to be stored in the new entry node.
 * @param LineNumber The line number in the source file where the entry directive was encountered.
 * @param Error_Head A pointer to the head of the error list (for error handling).
 * @return A boolean flag indicating whether the insertion was successful.
 */
void addNewToEntryList(char *symbol, int address, int LineNumber, error_node_ptr* Error_Head);

/**
 * Returns the head node of the entry list.
 * @param node Pointer to a variable that will store the head node of the entry list.
 */
void returnEntryHeadNode(entry_node_ptr *node);

/**
 * Updates the addresses of all entry nodes in the entry list based on their corresponding symbols in the symbol table.
 */
void UpdateEntryList(); 

/**
 * Gets the symbol stored in the given entry node.
 * @param node Pointer to the entry node.
 * @return The symbol stored in the given entry node.
 */
char* getSymbolEntry(entry_node_ptr node); 

/**
 * Gets the address stored in the given entry node.
 * @param node Pointer to the entry node.
 * @return The address stored in the given entry node.
 */
int getTheEntryAddress(entry_node_ptr node);

/**
 * Gets the next node after the given entry node.
 * @param node Pointer to the entry node.
 * @return Pointer to the next node in the list (can be NULL if no next node exists).
 */
entry_node_ptr getNextNodeEntry(entry_node_ptr node);

/**
 * Frees the memory allocated for the entry list.
 */
void entryListFree();

/****************************EXTERN LIST*************************/

typedef struct ext_node_struct * extern_node_ptr; /* Pointer to an extern node. */

typedef struct ext_node_struct { /* Node in the linked list for extern labels. */
    int address;                    /* Address of the symbol. */
    char symbol[MAX_SYMBOL_SIZE];   /* Name of the symbol. */
    extern_node_ptr next;           /* Pointer to the next node in the list. */
} ExternNode;

/**
 * Creates a new external symbol node and inserts it into the external symbols list.
 * @param symbol The external symbol name to be added.
 * @param address The address of the external symbol.
 */
void addToExternList(char* symbol, int address);

/**
 * Returns a pointer to the head of the external symbols list.
 * @param node Pointer to a variable that will store the head of the external symbols list.
 */
void returnExternNodeHead(extern_node_ptr *node);

/**
 * Gets the symbol name from the given external symbol node.
 * @param node Pointer to the external symbol node.
 * @return The symbol name stored in the external symbol node.
 */
char* getTheExternSymbol(extern_node_ptr node); 

/**
 * Gets the address from the given external symbol node.
 * @param node Pointer to the external symbol node.
 * @return The address stored in the external symbol node.
 */
int getExternNodeAddress(extern_node_ptr node); 

/**
 * Gets the next external symbol node in the list.
 * @param node Pointer to the current external symbol node.
 * @return Pointer to the next external symbol node in the list, or NULL if there is no next node.
 */
extern_node_ptr getNextNodeExtern(extern_node_ptr node);

/**
 * Frees all nodes in the external symbols list.
 */
void externListFree(); 

