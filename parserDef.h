/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#ifndef PARSER_DEF_H
#define PARSER_DEF_H

#define NUM_RULES 96
#define NUM_TERMINALS 60
#define NUM_NONTERMINALS 53 

#define T_ERROR -1
#define T_SYN -2

#include <stdbool.h>
#include "lexerDef.h"

//production rules structure
typedef struct prodTerm{
    int t_or_nt;
    TokenType t_type;
    int nt_num;
}prodTerm;

typedef struct rule_RHS{
    prodTerm symbol;
    struct rule_RHS* next;
} rule_RHS;

typedef struct prodRule{
    int prodNum;
    int lhs_num;
    rule_RHS* rhs;
}prodRule;

//set structure for first and follow set
typedef struct Set{
    bool contains[NUM_TERMINALS];
}Set;

//parse table
extern int parseTable[NUM_NONTERMINALS][NUM_TERMINALS];
//production rules
extern prodRule productions[NUM_RULES];

//parse tree
typedef struct parseTree{
    prodTerm symbol;
    Token token; //only present if symbol.t_or_nt == 1
    struct parseTree *firstLeftChild;
    struct parseTree *rightSibling;
}parseTree;

typedef struct stackItem{
    prodTerm symbol;
    parseTree *treeLoc;
    struct stackItem *next;
}stackItem;

typedef struct Stack{    
    stackItem* head;
}Stack;

extern Set FIRST[NUM_NONTERMINALS];
extern Set FOLLOW[NUM_NONTERMINALS];

#endif