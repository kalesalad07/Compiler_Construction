/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include <stdio.h>
#include <stdlib.h>
#include "hashDef.h"
#include "grammar_parser.h"
#include "parserDef.h"

int parseTable[NUM_NONTERMINALS][NUM_TERMINALS];

/*void init_parseTable()
Initializes the parsing table and populates it based on the grammar's FIRST and FOLLOW sets.
*/
void init_parseTable(){
    Set rule_first;
    int lhs_num;

    for(int i = 0; i < NUM_NONTERMINALS; i++){
        for(int j = 0; j < NUM_TERMINALS; j++){
            parseTable[i][j] = T_ERROR;
        }
    }

    for(int i = 0; i < NUM_RULES; i++){
        rule_first = computeFirstofRule(i);        
        lhs_num = productions[i].lhs_num;
        
        for (int t = 0; t < NUM_TERMINALS; t++) {
            if (rule_first.contains[t] && t != EPS) {
                parseTable[lhs_num][t] = i;
            }
        }
        if(rule_first.contains[EPS]){
            for (int t = 0; t < NUM_TERMINALS; t++) {
                if (FOLLOW[lhs_num].contains[t] && t != EPS) {
                    parseTable[lhs_num][t] = i;
                }
            }
        }
        
    }

    TokenType synSet[] = {TK_EOF, TK_SEM, TK_ENDRECORD, TK_ENDUNION, TK_ENDIF, TK_END, TK_ENDWHILE, TK_ELSE, TK_CL, TK_SQL};
    //error and syn
    for(int i = 0; i < NUM_NONTERMINALS; i++){
        for(int j = 0; j < 10; j++){
            if(parseTable[i][synSet[j]] == T_ERROR) parseTable[i][synSet[j]] = T_SYN;
        }
        for(int j = 0; j < NUM_TERMINALS; j++){
            if(parseTable[i][j] == T_ERROR && FOLLOW[i].contains[j]){
                parseTable[i][j] = T_SYN;
            }
        }
    }
}

/*void printParseTable()
Prints the parse table to a parse_table.csv(creates it if it doesn't exist) for debugging and analysis.
*/
void printParseTable(){
    FILE* fp = fopen("parse_table.csv", "w");
    fprintf(fp, "%-15s,", "Non-terminal");
    for(int i = 0; i < NUM_TERMINALS; i++){
        fprintf(fp, "%-6s,", TokenTypeStrings[i]);
    }
    fprintf(fp,"\n");
    int prod;
    for(int i = 0; i < NUM_NONTERMINALS; i++){
        fprintf(fp,"%-15s,", NonTerminalStrings[i]);
        for(int j = 0; j < NUM_TERMINALS; j++){
            prod = parseTable[i][j];
            if(prod >= 0){
                fprintf(fp,"%-6d,", prod);
            }
            else if(prod == -1) fprintf(fp,"%-6s,", "Error");
            else fprintf(fp,"%-6s,", "Syn");
        }
        fprintf(fp,"\n");
    }   
    fclose(fp);

}
