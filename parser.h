/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#ifndef PARSER_H
#define PARSER_H

#include "parserDef.h"
//Stack* initStack();
//void push(Stack* s, prodTerm symbol, parseTree* root);
//void pop(Stack* s);
//stackItem* top(Stack* s);

//void expandRule(parseTree* root, int prod_rule, Stack* s);
//void addToTreeandPushToStack(rule_RHS* alpha, parseTree* root, int childNo, Stack* s);
parseTree* parse();
void printParseTree(parseTree* root, FILE* fp);
//void printParseTreeHelper(parseTree* node, parseTree* parent, FILE* fp);

#endif