/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#ifndef HASH_DEF_H
#define HASH_DEF_H

#define HASH_TABLE_SIZE 64

#include "lexerDef.h"
#include "parserDef.h"

//symbol table entry (hashset)
typedef struct SymbolEntry {
    char* lexeme;
    TokenType token;
    struct SymbolEntry* next;
} SymbolEntry;

//non terminal entry (hashset)
typedef struct NonTerminalEntry {
    char* nt;
    int num;
    struct NonTerminalEntry* next;
} NonTerminalEntry;

//terminal entry (hashset)
typedef struct TerminalEntry {
    char *t;
    TokenType type;
    struct TerminalEntry* next;
} TerminalEntry;

extern SymbolEntry *symbolTable[HASH_TABLE_SIZE];
extern NonTerminalEntry *ntTable[HASH_TABLE_SIZE];
extern TerminalEntry *tTable[HASH_TABLE_SIZE];

extern char* NonTerminalStrings[NUM_NONTERMINALS];



#endif