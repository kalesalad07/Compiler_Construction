/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#ifndef HASH_TABLES_H
#define HASH_TABLES_H

#include <stdio.h>

void insertSymbol(const char* lexeme, int token);
int lookupSymbol(const char* lexeme);
void initKeywords(void);

int lookupNonTerminal(const char* nt);
void populateNonTerminals(FILE* grammarFile);

int lookupTerminal(const char* t);
void populateTerminals();


#endif
