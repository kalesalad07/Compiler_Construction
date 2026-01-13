/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"
#include "parserDef.h"


prodRule productions[NUM_RULES] = {0};
Set FIRST[NUM_NONTERMINALS] = {0};
Set FOLLOW[NUM_NONTERMINALS] = {0};
char* NonTerminalStrings[NUM_NONTERMINALS] = {NULL};

/*void populate(char *grammarFile)
Parameters:
grammarFile – Path to the grammar file.
Reads a grammar file and populates terminal and non-terminal symbols.
*/
void populate(char *grammarFile){
    FILE *fp = fopen(grammarFile, "r");
    populateNonTerminals(fp);
    populateTerminals();
}

/*void processProductions(char *grammarFile)
Parameters:
grammarFile – Path to the grammar file.
Parses the grammar file to construct production rules.
*/
void processProductions(char *grammarFile){
    FILE *fp = fopen(grammarFile, "r");
    char line[120];
    char *token;
    int prod_num = 0;
    int nt_num;
    while(fgets(line, 120, fp) != NULL){
        if (strspn(line, "\t\r\n") == strlen(line)) continue;
        token = strtok(line, " ");

        productions[prod_num].prodNum = prod_num;     

        // Symbol not in non terminals
        if((nt_num = lookupNonTerminal(token)) == -1){
            fprintf(stderr, "Error in Grammar Rule %d", prod_num);
            exit(EXIT_FAILURE);
        }
        productions[prod_num].lhs_num = nt_num;

        token = strtok(NULL, " ");

        if(strcmp("===>", token) != 0){
            fprintf(stderr, "Error in Grammar Rule %d", prod_num);
            exit(EXIT_FAILURE);
        }
        productions[prod_num].rhs = (rule_RHS *)malloc(sizeof(rule_RHS));
        rule_RHS* current = productions[prod_num].rhs;
        token = strtok(NULL, " ");
        prodTerm term;
        while(token != NULL){
            token[strcspn(token, "\r\n")] = '\0';          
            
            if(lookupTerminal(token) == -1){
                term.t_or_nt = 0;
                term.nt_num = lookupNonTerminal(token);
            }
            else{
                term.t_or_nt = 1;
                term.t_type = lookupTerminal(token);
            }
            current->symbol = term;            
            
            token = strtok(NULL, " ");
            if (token != NULL) {
                // Allocate the next node in the chain.
                current->next = (rule_RHS *)malloc(sizeof(rule_RHS));                
                current = current->next;
                current->next = NULL;
            } else {
                // End of production; terminate the list.
                current->next = NULL;
            }
        }        
        prod_num++;

        if(prod_num > NUM_RULES){
            fprintf(stderr, "More grammar rules than specified in source code\n");
            exit(EXIT_FAILURE);
        }
    }
}

/*void printProductions(prodRule productions[])
Parameters:
prodRule productions[] - List of production rules
Prints all procution rules in the production array
*/
void printProductions(prodRule productions[]){
    rule_RHS* curr;
    printf("===============================\n");
    for(int i = 0; i < NUM_RULES; i++){
        printf("N:%d ==> ", productions[i].lhs_num);
        curr = productions[i].rhs;
        while(curr != NULL){
            if(curr->symbol.t_or_nt == 1){
                printf("%s ", TokenTypeStrings[curr->symbol.t_type]);
            }
            else{
                printf("N%d ", curr->symbol.nt_num);
            }
            curr = curr->next;
        }
        printf("\n");
    }
    printf("===============================\n");
}

/*bool addToSet(Set *s, TokenType terminal)
Parameters: 
Set *s - Set containing terminals
TokenType terminal - Token to be added
Return false if the token was already there else add the token and return true
*/
bool addToSet(Set *s, TokenType terminal){
    if(!s->contains[terminal]){
        s->contains[terminal] = true;
        return true;
    }
    return false;
}

/*Set computeFirstofRule(int prodNum)
Parameters:
int prodNum: Integer referring to the production
Returns the FIRST set of the production rule
*/
Set computeFirstofRule(int prodNum){
    Set first = {0};
    prodRule rule = productions[prodNum];

    rule_RHS* alpha = rule.rhs;
    bool canEpsilon = true;
    while(alpha != NULL && canEpsilon){
        if(alpha->symbol.t_or_nt == 1){ //terminal
            if(addToSet(&first, alpha->symbol.t_type)) ;
            canEpsilon = false;
        }
        else{ //nonterminal
            int B = alpha->symbol.nt_num;
            for(int t = 0; t < NUM_TERMINALS; t++){
                if(t != EPS && FIRST[B].contains[t]){
                    if(addToSet(&first, t)) ;
                }
            }
            if(!FIRST[B].contains[EPS]) canEpsilon = false;                        
        }
        alpha = alpha->next;
    }
    if(canEpsilon){
        if(addToSet(&first, EPS)) ;
    }

    return first;
}

/*void computeFirst(prodRule productions[])
Parameters:
prodRule productions[] - List of production rules
Computes the FIRST set of all non-terminals in the grammar
*/
void computeFirst(prodRule productions[]){
    bool changed;
    do{
        changed = false;
        for(int i = NUM_RULES-1; i >= 0; i--){
            int A = productions[i].lhs_num;
            rule_RHS* alpha = productions[i].rhs;
            bool canEpsilon = true;
            while(alpha != NULL && canEpsilon){
                if(alpha->symbol.t_or_nt == 1){ //terminal
                    if(addToSet(&FIRST[A], alpha->symbol.t_type)) changed = true;
                    canEpsilon = false;
                }
                else{ //nonterminal
                    int B = alpha->symbol.nt_num;
                    for(int t = 0; t < NUM_TERMINALS; t++){
                        if(t != EPS && FIRST[B].contains[t]){
                            if(addToSet(&FIRST[A], t)) changed = true;
                        }
                    }
                    if(!FIRST[B].contains[EPS]) canEpsilon = false;                        
                }
                alpha = alpha->next;
            }
            if(canEpsilon){
                if(addToSet(&FIRST[A], EPS)) changed = true;
            }
        }
    } while(changed);
}

/*void computeFollow(prodRule productions[])
Parameters:
productions[] – Array of production rules.
Computes the FOLLOW set for all non-terminals in the grammar.
*/
void computeFollow(prodRule productions[]){
    addToSet(&FOLLOW[0], TK_EOF);

    bool changed;
    do{
        changed = false;
        for(int i = 0; i < NUM_RULES; i++){
            int A = productions[i].lhs_num;
            rule_RHS* alpha = productions[i].rhs;
            
            while(alpha != NULL){
                if (alpha->symbol.t_or_nt == 0){
                    int B = alpha->symbol.nt_num;

                    rule_RHS* beta = alpha->next;
                    Set temp = {0};
                    bool betaEps = true;
                    while(beta != NULL && betaEps){
                        if(beta->symbol.t_or_nt == 1){
                            addToSet(&temp, beta->symbol.t_type);
                            betaEps = false;                            
                        }
                        else{
                            int C = beta->symbol.nt_num;
                            for(int t = 0; t < NUM_TERMINALS; t++){
                                if(t != EPS && FIRST[C].contains[t]) addToSet(&temp, t);
                            }
                            if(!FIRST[C].contains[EPS]) betaEps = false;
                        }
                        beta = beta->next;
                    }
                    temp.contains[EPS] = false;

                    for(int t = 0; t < NUM_TERMINALS; t++){
                        if(temp.contains[t]){
                            if(addToSet(&FOLLOW[B], t)) changed = true;
                        }
                    }

                    if(betaEps){
                        for(int t = 0; t < NUM_TERMINALS; t++){
                            if(FOLLOW[A].contains[t]){
                                if(addToSet(&FOLLOW[B], t)) changed = true;
                            }
                        }
                    }
                }
                alpha = alpha->next;
            }
        }
    } while(changed);
}


/*void parseTxtFirstFollow(char *grammarFile)
Parameters:
grammarFile – Path to the grammar file.
Processes a grammar file, computes FIRST and FOLLOW sets.
*/
void parseTxtFirstFollow(char *grammarFile){
    populate(grammarFile);    
    processProductions(grammarFile);
    //printProductions(productions);
    computeFirst(productions);
    computeFollow(productions);
}

/*void printSet(const char *setName, Set s)
Parameters:
setName – Name of the set (FIRST or FOLLOW).
s – Set to print.
Prints a given FIRST or FOLLOW set.
*/
void printSet(const char *setName, Set s) {
    printf("%s: { ", setName);
    for (int t = 0; t < NUM_TERMINALS; t++) {
        if (s.contains[t]) {
            // You may want to print a string for each terminal
            printf("%s, ", TokenTypeStrings[t]); // or TokenTypeStrings[t] if appropriate
        }
    }
    printf("}\n");
}

/*void printFirstAndFollow()
Prints the FIRST and FOLLOW sets for all non-terminals.
*/
void printFirstAndFollow() {
    for (int A = 0; A < NUM_NONTERMINALS; A++) {
        printf("Nonterminal %s\n", NonTerminalStrings[A]);
        printSet("  FIRST", FIRST[A]);
        printSet("  FOLLOW", FOLLOW[A]);
    }
}


// int main(){   
//     parseTxtFirstFollow("modified_grammar.txt");
//     printFirstAndFollow();
// }

