/**
 * SymbolTable.c
 * --------------------------------
 * Implements the SymbolTable as a balanced red-black tree for 
 * efficient storage and management of symbols.
 */


#include "symbolTable.h"
#include "listsFunction.h"

ptrOfSymbol NIL=NULL; /*The Tree NIL pointer which replaces the NULL definition in a red black tree*/
ptrOfSymbol ROOT=NULL;  /* ROOT node of the red-black tree */

/* 
 * Initializes the symbol table by setting up the NIL node,
 * which is used as a sentinel in the red-black tree.
 */
void initializeSymbolTable() 
{
    NIL = (ptrOfSymbol) malloc(sizeof(struct node));
     /* Check if memory allocation failed */
    if(NIL==NULL)
    {
        fprintf(stderr,"Memory allocation failure for the symbols table");
        exit(0);
    }

    strcpy(NIL->symbol,"NIL");
    NIL->color = BLACK;
    NIL->leftSon = NIL;
    NIL->rightSon = NIL;
    ROOT=NIL;
}

/* 
 * Inserts a new symbol into the symbol table.
 * If the symbol table is not initialized, it initializes it first.
 */
void insertToSymbolTable(char *symbol, int ADDRESS, int lineNumber, bool EXT, bool OP, bool complete)
{
    ptrOfSymbol tmp; /*the node to be insert*/
     /* Initialize the symbol table if it's not already initialized */
    if (NIL==NULL && ROOT==NULL)
        initializeSymbolTable();

    tmp= createNode(symbol, ADDRESS, lineNumber, EXT, OP, complete);
    insertNode(&tmp);
}

/* 
 * Creates a new node with the given symbol and attributes.
 * Returns a pointer to the newly created node.
 */
ptrOfSymbol createNode(char *symbol, int ADDRESS, int lineNumber, bool EXT, bool OP, bool complete)
{
    ptrOfSymbol tmp;/*the nose to be create*/
    tmp =(ptrOfSymbol)malloc(sizeof(struct node));
    if(!tmp)
    {
        fprintf(stderr,"Error Allocatin a node in the  Symbols Table\n");
        exit(1);
    }

    strcpy(tmp->symbol,symbol);
    tmp->address=ADDRESS;
    tmp->lineNumber=lineNumber;
    tmp->isExternal=EXT;
    tmp->isOperation=OP;
    tmp->isComplete=complete;

    tmp->parent=NULL;
    tmp->leftSon=NULL;
    tmp->rightSon=NULL;
    return tmp;
}

/*
 * Inserts a node into the Red-Black Tree.
 * Performs standard BST insertion, setting the new node as either a left or right child.
 * Sets the new node's color to RED and calls insertFixup() to maintain tree properties.
 */
void insertNode(ptrOfSymbol *node)
{
    ptrOfSymbol z=*(node); 
    ptrOfSymbol y=NIL; 
    ptrOfSymbol x=ROOT; 
      /* Traverse the tree to find the insertion point */
    while (x!=NIL) {
        y=x;
         /* Compare symbols to decide the direction */
        if(strcmp(z->symbol,x->symbol)>0) 
            x=x->leftSon;
        else 
            x=x->rightSon;
    }

    z->parent=y;
    if(y==NIL) 
        ROOT=z;
    else if(strcmp(z->symbol,y->symbol)>0)
        y->leftSon=z;
    else 
        y->rightSon=z;

    
    z->leftSon=NIL;
    z->rightSon=NIL;
    z->color=RED;
    
    insertFixup(node);
}

/**
 * Fixes violations of the red-black tree properties after inserting a new node.
 * This function ensures that the tree maintains its balancing properties,
 * including correct coloring and tree structure, following the red-black tree rules.
 */
void insertFixup(ptrOfSymbol* node)
{
    ptrOfSymbol z = *(node); /* Pointer to the newly inserted node */
    ptrOfSymbol y;           /* Pointer to the uncle of z */

    /* Fix the tree in case the parent of the newly inserted node is red */
    while ((z->parent->color) == RED)
    {
        if (isLeftSon(z->parent))
        {
            y = RightUncle(z); /* Pointer to the right uncle of z */
            if ((y->color) == RED)
            {
                /* Case 1: Both parent and uncle are red - recolor and move up to grandparent */
                (z->parent->color) = BLACK;
                y->color = BLACK;
                (GrandParent(z)->color) = RED;
                z = GrandParent(z);
                *(node) = z;
            }
            else
            {
                if (isRightSon(z))
                {
                    /* Case 2: z is a right son - perform left rotation */
                    z = z->parent;
                    *(node) = z;
                    rotateLeft(*node);
                }
                /* Case 3: z is a left son - recolor and perform right rotation */
                z->parent->color = BLACK;
                (GrandParent(z)->color) = RED;
                rotateRight(GrandParent(z));
            }
        }
        else if (isRightSon(z->parent))
        {
            y = LeftUncle(z); /* Pointer to the left uncle of z */
            if ((y->color) == RED)
            {
                /* Case 1: Both parent and uncle are red - recolor and move up to grandparent */
                (z->parent->color) = BLACK;
                y->color = BLACK;
                (GrandParent(z)->color) = RED;
                z = GrandParent(z);
                *(node) = z;
            }
            else
            {
                if (isLeftSon(z))
                {
                    /* Case 2: z is a left son - perform right rotation */
                    z = z->parent;
                    *(node) = z;
                    rotateRight(*node);
                }
                /* Case 3: z is a right son - recolor and perform left rotation */
                z->parent->color = BLACK;
                (GrandParent(z)->color) = RED;
                rotateLeft(z->parent->parent);
            }
        }
    }
    ROOT->color = BLACK; /* Always set the root color to black */
}


/**
 * Performs a left rotation around the given node x.
 * 
 * This operation rebalances the subtree rooted at x by making its right
 * child (node y) the new root of the subtree. Node x becomes the left
 * child of y, and the parent pointers are updated accordingly.
 */
void rotateLeft(ptrOfSymbol x)
{
    ptrOfSymbol y = x->rightSon;  /* Set y as x's right child */
    x->rightSon = y->leftSon;     /* Move y's left child to x's right */

    if (y->leftSon != NIL)        /* If y's left child exists, update its parent to x */
        y->leftSon->parent = x;

    y->parent = x->parent;        /* Update y's parent to x's parent */
    
    if (x->parent == NIL)         /* If x was the root, set y as the new root */
        ROOT = y;
    else if (isLeftSon(x))        /* If x was a left child, update the parent's left child to y */
        x->parent->leftSon = y;
    else                          /* If x was a right child, update the parent's right child to y */
        x->parent->rightSon = y;

    y->leftSon = x;               /* Make x the left child of y */
    x->parent = y;                /* Update x's parent to y */
}

/**
 * Performs a right rotation around the given node x.
 * 
 * This operation makes the left child of x (node y) the new root of the
 * subtree, with x becoming the right child of y. Parent pointers are updated
 * accordingly to maintain the tree structure.
 */

void rotateRight(ptrOfSymbol x)
{
    ptrOfSymbol y = x->leftSon;  /* Left child of x */
    x->leftSon = y->rightSon;    /* Move y's right child to x's left */

    if (y->rightSon != NIL)      /* Update parent of y's right child */
        y->rightSon->parent = x;

    y->parent = x->parent;       /* Update y's parent */

    if (x->parent == NIL)        /* If x was the root, update root */
        ROOT = y;
    else if (isRightSon(x))      /* Update parent's right child */
        x->parent->rightSon = y;
    else                        /* Update parent's left child */
        x->parent->leftSon = y;

    y->rightSon = x;             /* Make x the right child of y */
    x->parent = y;               /* Set y as the parent of x */
}


ptrOfSymbol SearchSymbol(char* symbol)
{
    /* Search for a symbol in the tree starting from the root */
    return Search(ROOT, symbol);
}


/**
 * Sets the address of the given symbol.
 */
void SetSymbolAdress(ptrOfSymbol Symbol, int add)
{
   Symbol->address=add;
}

/**
 * Sets the completion status of the given symbol.
 */
void SetSymbolComplete(ptrOfSymbol Symbol, bool isComplete)
{
    Symbol->isComplete=isComplete;
}

/**
 * Sets the external flag of the given symbol.
 */
void SetSymbolExt(ptrOfSymbol Symbol, bool isExt)
{
    Symbol->isExternal=isExt;
}

/**
 * Sets the operation flag of the given symbol.
 */
void SetSymbolOP(ptrOfSymbol Symbol, bool isOP)
{
    Symbol->isOperation=isOP;
}

/**
 * Searches for a symbol in the binary search tree.
 * 
 * Returns the node containing the symbol if found, or NULL if not found.
 */

ptrOfSymbol Search(ptrOfSymbol x, char* symbol)
{
    int temp; /* Holds the result of the strcmp function */

    /* Traverse the tree to find the symbol */
    while ((x != NIL) && ((temp = strcmp(symbol, x->symbol)) != 0)) 
    {
        if (temp > 0) 
            x = x->leftSon;   /* If symbol is greater, move to the left child */
        else 
            x = x->rightSon;  /* If symbol is smaller, move to the right child */
    }

    /* If x is NIL, the symbol was not found */
    if (x == NIL) 
        x = NULL;

    return x; /* Return the found node or NULL if not found */
}


/**
 * Updates all symbols in the tree with the given instruction count (IC).
 */
void UpdateSymbols(int IC)
{
    Update(ROOT,IC);
}

/**
 * Updates the address of nodes in the subtree by adding the instruction count (IC),
 * if the node meets certain criteria.
 */
void Update(ptrOfSymbol node, int IC)
{

    if (node != NIL)
    {
        if (node->isComplete == TRUE && node->isExternal == FALSE && node->isOperation == FALSE)
        {
            node->address += IC;
        }
        Update(node->leftSon, IC);
        Update(node->rightSon, IC);
    }

}

/**
 * Finds and returns a missing symbol in the tree.
 */
ptrOfSymbol find_missing()
{
    return find(ROOT);
}

/**
 * Recursively searches for an incomplete node in the subtree.
 * 
 * Returns the first incomplete node found, or NULL if all nodes are complete.
 */
ptrOfSymbol find(ptrOfSymbol node)
{
    ptrOfSymbol tmp;
    if (node != NIL)
    {
        if ( node->isComplete==FALSE) {/* if the node is not complete- set its complet to TRUE for the next time the find_missing function is called*/
            node->isComplete=TRUE;
	        return node;
		}
        else if (!(tmp=find(node->leftSon)))/*run the method on the left son*/
            return find(node->rightSon); /*if not found run on the right sub tree and get the right son*/
        else /*a node was found in the left sub tree*/
            return tmp;
    }
    else
        return NULL;
}

/**
 * Returns the line number of the given symbol node.
 */
int symbolLineNum(ptrOfSymbol label_node)
{
    return label_node->lineNumber;
}

/**
 * Checks if the given symbol node is complete.
 * 
 * Returns true if the symbol is complete, false otherwise.
 */
bool isCompleteSymbol(ptrOfSymbol symbol_node)
{
    return symbol_node->isComplete;
}

/**
 * Returns the address of the given symbol node.
 */
int symbolAddress(ptrOfSymbol label_node)
{
    return label_node->address;
}

/**
 * Checks if the given symbol node is external.
 * 
 * Returns true if the symbol is external, false otherwise.
 */
bool isExternalSymbol(ptrOfSymbol symbol_node)
{
    return symbol_node->isExternal;
}

/**
 * Recursively frees all nodes in the binary search tree starting from the given root.
 * 
 * Deallocates memory for each node and its subtrees.
 */
void freeTable(ptrOfSymbol root)
{
    ptrOfSymbol lt, rt;
    if (root!= NIL)
    {
        lt=root->leftSon;
        rt=root->rightSon;
        free(root);
        freeTable(lt);
        freeTable(rt);

    }
}

/**
 * Frees all nodes in the symbol table and deallocates associated memory.
 * 
 * Calls `freeTable` to free all nodes starting from the root, and then frees
 * the NIL node. Sets the root and NIL pointers to NULL.
 */
void freeSymbolTable()
{
    freeTable(ROOT);
    free(NIL);
    ROOT=NULL;
    NIL=NULL;
}


