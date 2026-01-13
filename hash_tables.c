/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include "hashDef.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SymbolEntry *symbolTable[HASH_TABLE_SIZE] = {NULL};
NonTerminalEntry *ntTable[HASH_TABLE_SIZE] = {NULL};
TerminalEntry *tTable[HASH_TABLE_SIZE] = {NULL};
static int ntNum = 0;

const char *TokenTypeStrings[] = {
    "TK_ASSIGNOP",
    "TK_COMMENT",
    "TK_FIELDID",
    "TK_ID",
    "TK_NUM",
    "TK_RNUM",
    "TK_FUNID",
    "TK_RUID",
    "TK_WITH",
    "TK_PARAMETERS",
    "TK_END",
    "TK_WHILE",
    "TK_UNION",
    "TK_ENDUNION",
    "TK_DEFINETYPE",
    "TK_AS",
    "TK_TYPE",
    "TK_MAIN",
    "TK_GLOBAL",
    "TK_PARAMETER",
    "TK_LIST",
    "TK_SQL",
    "TK_SQR",
    "TK_INPUT",
    "TK_OUTPUT",
    "TK_INT",
    "TK_REAL",
    "TK_COMMA",
    "TK_SEM",
    "TK_COLON",
    "TK_DOT",
    "TK_ENDWHILE",
    "TK_OP",
    "TK_CL",
    "TK_IF",
    "TK_THEN",
    "TK_ENDIF",
    "TK_READ",
    "TK_WRITE",
    "TK_RETURN",
    "TK_PLUS",
    "TK_MINUS",
    "TK_MUL",
    "TK_DIV",
    "TK_CALL",
    "TK_RECORD",
    "TK_ENDRECORD",
    "TK_ELSE",
    "TK_AND",
    "TK_OR",
    "TK_NOT",
    "TK_LT",
    "TK_LE",
    "TK_EQ",
    "TK_GT",
    "TK_GE",
    "TK_NE",
    "EPS",
    "TK_ERROR",
    "TK_EOF"
};

/*unsigned int hash(const char* str)
Parameters-
const char* str - the string to be hashed
Output - The hash code of the string - Using the popular djb2 hash algorithm
*/
unsigned int hash(const char *str){
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)){
        hash = ((hash<<5) + hash) + c;
    }
    return hash % HASH_TABLE_SIZE;
}

/*void insertSymbol(const char* lexeme, TokenType token)
Parameters - 
const char* lexeme - The lexeme to be inserted
TokenType token - The type of the lexeme
*/
void insertSymbol(const char* lexeme, TokenType token){
    unsigned int index = hash(lexeme);
    SymbolEntry *entry = (SymbolEntry *)malloc(sizeof(SymbolEntry));

    if(!entry){
        fprintf(stderr, "Malloc error for symbol entry- '%s'\n", lexeme);
        exit(EXIT_FAILURE);
    }

    entry->lexeme = strdup(lexeme);
    entry->token = token;
    entry->next = symbolTable[index];
    symbolTable[index] = entry;
}

/*void initKeywords()
This function adds all the keywords in the language to the symbol table
*/
void initKeywords(){
    insertSymbol("with", TK_WITH);
    insertSymbol("parameters", TK_PARAMETERS);
    insertSymbol("end", TK_END);
    insertSymbol("while", TK_WHILE);
    insertSymbol("union", TK_UNION);
    insertSymbol("endunion", TK_ENDUNION);
    insertSymbol("definetype", TK_DEFINETYPE);
    insertSymbol("as", TK_AS);
    insertSymbol("type",TK_TYPE);    
    insertSymbol("global", TK_GLOBAL);
    insertSymbol("parameter", TK_PARAMETER);
    insertSymbol("list", TK_LIST);
    insertSymbol("input", TK_INPUT);
    insertSymbol("output", TK_OUTPUT);
    insertSymbol("int", TK_INT);
    insertSymbol("real", TK_REAL);
    insertSymbol("endwhile", TK_ENDWHILE);
    insertSymbol("if", TK_IF);
    insertSymbol("then", TK_THEN);
    insertSymbol("endif", TK_ENDIF);
    insertSymbol("read", TK_READ);
    insertSymbol("write", TK_WRITE);
    insertSymbol("return", TK_RETURN);
    insertSymbol("call", TK_CALL);
    insertSymbol("record", TK_RECORD);
    insertSymbol("endrecord", TK_ENDRECORD);
    insertSymbol("else", TK_ELSE);
    insertSymbol("_main", TK_MAIN);
}

/*TokenType lookupSymbol(const char* lexeme)
Parameters - 
const char* lexeme - The lexeme to lookup in the symbol table
Returns the token type if found in the table, else returns NULL
*/
TokenType lookupSymbol(const char* lexeme){
    unsigned int index = hash(lexeme);
    SymbolEntry *entry = symbolTable[index];
    while(entry){
        if( strcmp(entry->lexeme, lexeme) == 0) return entry->token;
        entry = entry->next;
    } 
    return EPS;  
}

/*void addNonTerminal(const char *nt)
Parameters:
const char* nt – The non-terminal string.
Adds a non-terminal to the non-terminal table.
*/
void addNonTerminal(const char* nt){
    unsigned int index = hash(nt);
    NonTerminalEntry *entry = malloc(sizeof(NonTerminalEntry));
    if(!entry){
        fprintf(stderr, "Malloc error for non terminal entry- '%s'\n", nt);
        exit(EXIT_FAILURE);
    }
    entry->next = ntTable[index];
    entry->num = ntNum;
    entry->nt = strdup(nt);
    NonTerminalStrings[ntNum] = strdup(nt);
    ntNum++;
    ntTable[index] = entry;
}

/*int lookupNonTerminal(const char *nt)
Parameters:
const char* nt – The non-terminal to search for.
Returns the numeric ID of a given non-terminal or returns -1
*/
int lookupNonTerminal(const char* nt){
    unsigned int index = hash(nt);
    NonTerminalEntry *entry = ntTable[index];
    while(entry){
        if(strcmp(entry->nt, nt) == 0) return entry->num;
        entry = entry->next;
    } 
    return -1; //not in the non terminals
}

/*void populateNonTerminals(FILE *grammarFile)
Parameters:
FILE *grammarFile – A file pointer to the grammar file.
Reads a grammar file and adds non-terminals to the table.
*/
void populateNonTerminals(FILE *grammarFile){
    char nt[100];
    char c;
    while(c != EOF){
        fscanf(grammarFile, "%s", nt);        
        if(lookupNonTerminal(nt) == -1){
            //printf("Nonterminal %d: %s\n",ntNum, nt);
            addNonTerminal(nt);
        } 
        do {
            c = getc(grammarFile);
        } while (c != EOF && c != '\n');
    }
    
    //printf("Number of non terminals with productions: %d", ntNum);    
}

/*void addTerminal(const char *t, TokenType type)
Parameters:
const char* t – The terminal symbol.
TokenType type – The associated TokenType.
Adds a terminal symbol to the terminal table.
*/
void addTerminal(const char* t, TokenType type){
    unsigned int index = hash(t);
    TerminalEntry *entry = malloc(sizeof(TerminalEntry));
    if(!entry){
        fprintf(stderr, "Malloc error for terminal entry- '%s'\n", t);
        exit(EXIT_FAILURE);
    }
    entry->next = tTable[index];
    entry->type = type;
    entry->t = strdup(t);    
    tTable[index] = entry;
}

/*TokenType lookupTerminal(const char *t)
Parameters:
t – The terminal symbol to search for.
Returns the token type of a given terminal symbol or returns -1.
*/
TokenType lookupTerminal(const char* t){
    unsigned int index = hash(t);
    TerminalEntry *entry = tTable[index];
    while(entry){
        if(strcmp(entry->t, t) == 0) return entry->type;
        entry = entry->next;
    } 
    return -1; //not in the terminals
}

/*void populateTerminals()
Populates the terminal table with all known terminals.
*/
void populateTerminals(){
    for(int i = 0; i < NUM_TERMINALS; i++){
        addTerminal(TokenTypeStrings[i], i);
    }
}