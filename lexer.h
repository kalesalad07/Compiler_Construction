/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#ifndef LEXER_H
#define LEXER_H

#include "lexerDef.h"
#include <stdio.h>

Token getNextToken();
void cleanCode(FILE* fp);
void printTokenList();

#endif
