/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include "lexer.h"
#include "hashDef.h"
#include "parserDef.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #define DEBUG
Token lookahead;
int last_line_reported = -1;

/*void printStack(Stack *s)
Parameters:
Stack *s - Stack used for parsing
Prints the current contents of the parsing stack.
*/
void printStack(Stack *s){
    printf("Stack: ");
    stackItem* current = s->head;
    while(current){
        if(current->symbol.t_or_nt == 1){
            printf("%s ", TokenTypeStrings[current->symbol.t_type]);
        }
        else{
            printf("%s ", NonTerminalStrings[current->symbol.nt_num]);
        }
        current = current->next;
    }
    printf("\n");
}
/*void printLookahead()
Displays the current lookahead token.
*/
void printLookahead(){
    printf("Lookahead: %s %d\n", TokenTypeStrings[lookahead.type], lookahead.line_num);
}

/*void showStackAndLookahead(Stack* s)
Parameters:
Stack *s - Stack used for parsing
Prints both the stack and lookahead token for debugging.
*/
void showStackAndLookahead(Stack* s){
    printStack(s);
    printLookahead();
}

/*Stack* initStack()
Initializes and returns an empty stack for parsing
*/
Stack* initStack(){
    Stack* s = malloc(sizeof(Stack));
    s->head = NULL;
    return s;
}

/*void push(Stack* s, prodTerm symbol, parseTree* root)
Parameters:
Stack *s - Stack used for parsing
prodTerm symbol - Production Term to be pushed onto the stack
parseTree* root - Parse tree node asscoiated with the symbol to be pushed
Pushes a grammar symbol onto the stack, associating it with a parse tree node.
*/
void push(Stack* s, prodTerm symbol, parseTree* root){
    stackItem* node = malloc(sizeof(stackItem));    
    node->symbol = symbol;
    node->treeLoc = root;
    stackItem* next = s->head;
    s->head = node;
    node->next = next;
}

/*void pop(Stack *s)
Parameters:
Stack *s - Stack used for parsing
Checks if the stack is non empty and then pops from the stack
*/
void pop(Stack *s){
    stackItem* top = s->head;
    if(top != NULL){
        s->head = top->next;        
    }
}

/*stackItem* top(Stack *s)
Parameters:
Stack *s - Stack used for parsing
Returns the stackItem at the top of the Stack
*/
stackItem* top(Stack *s){
    stackItem* top = s->head;
    return top;
}

/*int isEmpty(Stack *s)
Parameters:
Stack *s - Stack used for parsing
Returns 1 if stack is empty or only contains EOF terminal, else returns 0
*/
int isEmpty(Stack *s){
    if(s->head == NULL) return 1;
    if(s->head->symbol.t_or_nt == 1 && s->head->symbol.t_type == TK_EOF) return 1;
    return 0;
}

/*void addToTreeandPushToStack(rule_RHS* alpha, parseTree *root, int childNo, Stack* s)
Parameters: 
rule_RHS* alpha - Production terms on the rhs of the production rule
parseTree *root - Node of parse tree relative to which the new node would be inserted
int childNo - Integer denoting where to insert the new node based on the given node
Stack* s - Stack used for parsing
Adds a node to the parse tree and pushes its corresponding grammar symbol onto the stack.
*/
void addToTreeandPushToStack(rule_RHS* alpha, parseTree *root, int childNo, Stack* s){
    parseTree *newNode = malloc(sizeof(parseTree));    
    newNode->symbol = alpha->symbol;
    //newNode->token = NULL;
    newNode->firstLeftChild = NULL;
    newNode->rightSibling = NULL;

    if(alpha->symbol.t_or_nt == 1 && alpha->symbol.t_type == EPS){
        Token eps;
        eps.type = EPS;
        eps.lexeme = strdup("eps");
        eps.line_num = -1;
        newNode->token = eps;
        root->firstLeftChild = newNode;
        return;
    }
    
    if(childNo == 0){
        root->firstLeftChild = newNode;
    }
    else{
        root->rightSibling = newNode;
    }

    if(alpha->next != NULL){
        addToTreeandPushToStack(alpha->next, newNode, 1, s);
    }

    push(s, alpha->symbol, newNode);    
}

/*void expandRule(parseTree* root, int prod_rule, Stack* s)
Parameters:
parseTree* root - Node of parse tree relative to which the new node would be inserted
int prod_rule - Integer denoting the production rule to be expanded
Stack* s - Stack used for parsing
Expands a non-terminal symbol using the given production rule and updates the parse tree.
*/
void expandRule(parseTree* root, int prod_rule, Stack* s){
    prodRule rule = productions[prod_rule];
    rule_RHS* rhs = rule.rhs;

    addToTreeandPushToStack(rhs, root,0, s);
    //showStackAndLookahead(s);
}

/*void panic(Stack* s)
Parameters:
Stack *s - Stack used for parsing
Handles error recovery using panic-mode parsing:
-If an epsilon production exists, it discards the stack top.
-Otherwise, it skips tokens until a valid production is found.
*/
void panic(Stack* s){    
    stackItem *t = top(s);
    int prod_num = parseTable[t->symbol.nt_num][lookahead.type];    
    if(prod_num == T_ERROR){       
        if(last_line_reported < lookahead.line_num){
            fprintf(stdout, "Line Number %d Error: Invalid token %s encountered with value %s stack top %s\n", lookahead.line_num, TokenTypeStrings[lookahead.type], lookahead.lexeme, NonTerminalStrings[t->symbol.nt_num]);
            last_line_reported = lookahead.line_num;
        }
        lookahead = getNextToken();
        prod_num = parseTable[t->symbol.nt_num][lookahead.type];
               
    }
    if(prod_num == T_SYN){
        if(lookahead.type != TK_EOF && last_line_reported < lookahead.line_num){
            fprintf(stdout, "Line Number %d Error: Invalid token %s encountered with value %s stack top %s\n", lookahead.line_num, TokenTypeStrings[lookahead.type], lookahead.lexeme, NonTerminalStrings[t->symbol.nt_num]);
            last_line_reported = lookahead.line_num;
        }        
        pop(s);
        free(t);        
    }
}

/*parseTree* parse()
Implements the main parsing algorithm:
-Initializes the parse tree and stack.
-Reads tokens from the lexer.
-Expands non-terminals and matches terminals.
-Reports syntax errors when encountered.
*/
parseTree* parse(){
    parseTree* parse_tree_root = malloc(sizeof(parseTree));
    Stack* s = initStack();

    /*Token*/ lookahead = getNextToken();  

    prodTerm eof;
    eof.t_or_nt = 1;
    eof.t_type = TK_EOF;
    push(s, eof, NULL);

    prodTerm startSymbol;
    startSymbol.t_or_nt = 0;
    startSymbol.nt_num = 0;

    parse_tree_root->symbol = startSymbol;
    parse_tree_root->firstLeftChild = NULL;
    parse_tree_root->rightSibling = NULL;
    push(s, startSymbol, parse_tree_root);

      
    int accepted = 0;
    int error_detected = 0;
    int prod_num;
    while(!accepted){
        #ifdef DEBUG
        showStackAndLookahead(s);
        #endif        
        stackItem* t = top(s);      

        if(t->symbol.t_or_nt == 0){
            prod_num = parseTable[t->symbol.nt_num][lookahead.type];
            #ifdef DEBUG
            printf("Production for %s: %d, Lookahead:%s\n",NonTerminalStrings[t->symbol.nt_num],prod_num,TokenTypeStrings[lookahead.type]);
            #endif            

            if(prod_num < 0) panic(s);
            else{
                pop(s);
                expandRule(t->treeLoc, prod_num, s);
                free(t);
            }
            
        }
        else{
            if(t->symbol.t_type == TK_EOF && lookahead.type == TK_EOF){
                accepted = 1;
                break;
            }            

            if(t->symbol.t_type == lookahead.type){
                t->treeLoc->token = lookahead;
                pop(s);
                free(t);
                lookahead = getNextToken();
            }
            else{                
                if(lookahead.type != TK_EOF && last_line_reported < lookahead.line_num){
                    fprintf(stdout, "Line Number %d Error: The token %s for lexeme %s does not match the expected token %s\n", lookahead.line_num, TokenTypeStrings[lookahead.type], lookahead.lexeme, TokenTypeStrings[t->symbol.t_type]);
                    last_line_reported = lookahead.line_num;
                }
                pop(s);
                free(t);
                error_detected = 1;
            }
            
        }        
    }

    if(error_detected == 1){
        printf("Program is not syntactically correct\n");        
    }
    else printf("Program is syntactically correct\n");

    return parse_tree_root;
}

/*void printParseTreeHelper(parseTree* node, parseTree* parent, FILE* fp)
Parameters:
parseTree* node - Given Parse tree nose
parseTree* parent - Parse tree node passed to differentiate the ROOT from other nodes
FILE *fp - File in which Parse tree is printed
Recursively prints the parse tree to the specified file.
*/
void printParseTreeHelper(parseTree* node, parseTree* parent, FILE* fp){
    if(node == NULL) return;
    parseTree* firstChild = node->firstLeftChild;
    printParseTreeHelper(firstChild,node, fp);

    char lexeme[50];
    char currentNode[50];
    int line;
    char tokenName[50];
    char value[50];
    char parentNodeSymbol[50];
    char isLeaf[10];
    char nodeSymbol[50];

    if(parent == NULL) sprintf(parentNodeSymbol, "ROOT");
    else sprintf(parentNodeSymbol, "%s", NonTerminalStrings[parent->symbol.nt_num]);
    if(node->symbol.t_or_nt == 1){
        sprintf(lexeme, "%s", node->token.lexeme);
        sprintf(currentNode, "%s", TokenTypeStrings[node->token.type]);
        line = node->token.line_num;
        sprintf(tokenName, "%s", TokenTypeStrings[node->token.type]);
        if(node->token.type == TK_NUM || node->token.type == TK_RNUM){
            sprintf(value, "%lf", node->token.value);
        }
        else{
            sprintf(value, " ");
        }
        sprintf(isLeaf, "yes");
        sprintf(nodeSymbol, " ");

    }
    else {
        sprintf(lexeme, "-----");
        sprintf(currentNode, "%s", NonTerminalStrings[node->symbol.nt_num]);
        line = -1;
        sprintf(tokenName, " ");
        sprintf(value, " ");
        sprintf(isLeaf, "no");
        sprintf(nodeSymbol, "%s", NonTerminalStrings[node->symbol.nt_num]);
    }

    fprintf(fp, "%-20s %-30s %-8d %-25s %-15s %-30s %-15s %-30s\n",
    lexeme, currentNode, line, tokenName, value, parentNodeSymbol, isLeaf, nodeSymbol);
    
    while(firstChild != NULL){
        printParseTreeHelper(firstChild->rightSibling, node, fp);
        firstChild = firstChild->rightSibling;
    }
    
}

/*void printParseTree(parseTree* root, FILE* fp)
Parameters:
parseTree* root - Root of the Parse tree
FILE *fp - File in which parse tree is printed
Formats and prints the parse tree, showing details such as:
-Lexeme and token information
-Parent node symbol
-Leaf/non-leaf status
-Node symbol
*/
void printParseTree(parseTree* root, FILE* fp){
    fprintf(fp, "%-20s %-30s %-8s %-25s %-15s %-30s %-15s %-30s\n",
        "lexeme", "currentNode", "line", "tokenName", "value", "parentNodeSymbol", "isLeaf", "nodeSymbol");
    
    printParseTreeHelper(root, NULL, fp);    
}