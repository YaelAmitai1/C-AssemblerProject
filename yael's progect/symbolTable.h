/*
 * SymbolTable.h:
 * ----------------------------------------------------
 * This header file for SymbolTable.c defines the red-black binary search tree
 * used as a symbol table for file scanning operations.
 * It includes declarations and definitions of functions, data structures,
 * and macros that are implemented in symbolTable.c.
 */


#ifndef PROJECT_SYMBOLTABLE_H
#define PROJECT_SYMBOLTABLE_H

#include "definitions.h"

#define GrandParent(x) ((x)->parent->parent) /* Get the grandparent of a node */
#define RightUncle(x) ((x)->parent->parent->rightSon) /* Get the right uncle of a node */
#define LeftUncle(x) ((x)->parent->parent->leftSon) /* Get the left uncle of a node */
#define isLeftSon(x) ((x) == (x)->parent->leftSon) /* Check if a node is the left child */
#define isRightSon(x) ((x) == (x)->parent->rightSon) /* Check if a node is the right child */


typedef struct node* ptrOfSymbol; /* Pointer to a node in the tree */
typedef enum {BLACK,RED}colors; /* Colors used in the red-black tree */

struct node {
    char symbol[MAX_SYMBOL_SIZE]; /* Symbol value */
    int address; /* Address of the symbol */
    int lineNumber; /* Line number where the symbol was first found */
    bool isExternal; /* Indicates if the symbol is external */
    bool isOperation; /* Indicates if the symbol is associated with an operation */
    bool isComplete; /* Indicates if the symbol's definition is complete */
    colors color; /* Node color */
    ptrOfSymbol parent; /* Pointer to the node's parent */
    ptrOfSymbol leftSon; /* Pointer to the node's left child */
    ptrOfSymbol rightSon; /* Pointer to the node's right child */
};

/**
 * Initializes the symbol table by creating the root node as NIL.
 */
void initializeSymbolTable(); 

/**
 * Inserts a symbol with its details into the symbol table.
 * @param symbol The symbol to insert
 * @param address The address associated with the symbol
 * @param lineNumber The line number where the symbol was found
 * @param EXT Flag indicating if the symbol is external
 * @param OP Flag indicating if the symbol is associated with an operation
 * @param complete Flag indicating if the symbol definition is complete
 */
void insertToSymbolTable(char *symbol, int address, int lineNumber, bool EXT, bool OP, bool complete);

/**
 * Retrieves the address of the given symbol node.
 * @param symbol_node The node whose address is to be retrieved
 * @return The address of the symbol
 */
int symbolAddress(ptrOfSymbol symbol_node);

/**
 * Checks if the given symbol is complete.
 * @param symbol_node The node to check
 * @return True if the symbol is complete, false otherwise
 */
bool isCompleteSymbol(ptrOfSymbol symbol_node);

/**
 * Checks if the given symbol is external.
 * @param symbol_node The node to check
 * @return True if the symbol is external, false otherwise
 */
bool isExternalSymbol(ptrOfSymbol symbol_node);

/**
 * Retrieves the line number of the given symbol node.
 * @param symbol_node The node whose line number is to be retrieved
 * @return The line number of the symbol
 */
int symbolLineNum(ptrOfSymbol symbol_node);

/**
 * Searches for a symbol in the symbol table by its name.
 * @param symbol The name of the symbol to search for
 * @return A pointer to the symbol node, or NULL if not found
 */
ptrOfSymbol SearchSymbol(char* symbol); 

/**
 * Updates the addresses of symbols related to .data or .string directives.
 * @param IC The final instruction counter value
 */
void UpdateSymbols(int IC);

/**
 * Sets a new address for the given symbol node.
 * @param symbol The symbol node to update
 * @param address The new address to set
 */
void SetSymbolAdress(ptrOfSymbol symbol, int address);

/**
 * Sets the isComplete flag for the given symbol node.
 * @param symbol The symbol node to update
 * @param isComplete The new value for the isComplete flag
 */
void SetSymbolComplete(ptrOfSymbol symbol, bool isComplete); 

/**
 * Sets the isExternal flag for the given symbol node.
 * @param symbol The symbol node to update
 * @param isExt The new value for the isExternal flag
 */
void SetSymbolExt(ptrOfSymbol symbol, bool isExt);

/**
 * Sets the isOperation flag for the given symbol node.
 * @param symbol The symbol node to update
 * @param isOP The new value for the isOperation flag
 */
void SetSymbolOP(ptrOfSymbol symbol, bool isOP); 

/*********************** Internal methods for maintaining the table **********************/

/**
 * Recursively updates the addresses of symbols related to .data or .string directives.
 * @param IC The final instruction counter value
 * @param node The node to update
 */
void Update(ptrOfSymbol node, int IC); 

/**
 * Searches for a symbol in the symbol table by name.
 * @param symbol The node to start the search from
 * @param name The name of the symbol to search for
 * @return A pointer to the symbol node, or NULL if not found
 */
ptrOfSymbol Search(ptrOfSymbol symbol, char* name);

/**
 * Inserts a node into the symbol table.
 * @param symbol The node to insert
 */
void insertNode(ptrOfSymbol *symbol);

/**
 * Fixes the red-black tree properties after inserting a node.
 * @param symbol The node to fix
 */
void insertFixup(ptrOfSymbol* symbol);

/**
 * Performs a left rotation around the given node.
 * @param symbol The node to rotate
 */
void rotateLeft(ptrOfSymbol symbol);

/**
 * Performs a right rotation around the given node.
 * @param symbol The node to rotate
 */
void rotateRight(ptrOfSymbol symbol);

/**
 * Creates a new tree node with the given values.
 * @param symbol The symbol's name
 * @param address The symbol's address
 * @param lineNumber The line number where the symbol was defined
 * @param EXT Flag indicating if the symbol is external
 * @param OP Flag indicating if the symbol is associated with an operation
 * @param complete Flag indicating if the symbol's definition is complete
 * @return The newly created symbol node
 */
ptrOfSymbol createNode(char *symbol, int address, int lineNumber, bool EXT, bool OP, bool complete);

/**
 * Recursively finds the first incomplete symbol in the table.
 * @param symbol The node to start the search from
 * @return A pointer to the first incomplete symbol, or NULL if not found
 */
ptrOfSymbol find(ptrOfSymbol symbol);

/**
 * Finds the first incomplete symbol in the table.
 * Calls the internal find() method.
 * @return A pointer to the first incomplete symbol, or NULL if not found
 */
ptrOfSymbol find_missing(); 

/**
 * Frees the entire symbol table.
 * Calls the internal freeTable() method.
 */
void freeSymbolTable();

/**
 * Recursively frees all nodes in the symbol table.
 * @param root The root of the symbol table
 */
void freeTable(ptrOfSymbol root);

#endif

