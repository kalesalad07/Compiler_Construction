/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "double_buffer.h"
#include "lexer.h"
#include "lexerDef.h"
#include "parser.h"
#include "parserDef.h"
#include "hash_tables.h"
#include "grammar_parser.h"
#include "parse_table.h"

/*Uncomment next line to get a csv of the parse table
Similarly defined in parser.c to print out the curretn stack and lookahead position while parsing*/
//#define DEBUG

int line_number = 1;

void Usage(char* src){
    fprintf(stderr, "Usage : %s srcfile.txt outfile.txt\n", src);
    exit(EXIT_FAILURE);
}

void menuOptions(int *out){
    printf("0: Exit\n");
    printf("1: Print cleaned code\n");
    printf("2: Print token list\n");
    printf("3: Parse and print parse tree\n");
    printf("4: Time the lexer and parser\n");
    printf("Choice: ");

    scanf("%d", out);
}

void checkSyntacticCorrectness(FILE* fp){
    parseTree* pt = parse();
    printParseTree(pt, fp);
}

void timeParser(){
    clock_t start_time, end_time;
    double total_CPU_time, total_CPU_time_in_seconds;
    start_time = clock();

    parse();

    end_time = clock();
    total_CPU_time = (double) (end_time - start_time);
    total_CPU_time_in_seconds = total_CPU_time / CLOCKS_PER_SEC;

    printf("Total CPU Time: %0.2lf\nTotal CPU Time in Seconds: %lf seconds\n", total_CPU_time, total_CPU_time_in_seconds);

}

int main(int argc, char* argv[]){
    int choice;
    if(argc != 3) Usage(argv[0]);
    initKeywords();
    parseTxtFirstFollow("grammar.txt");
    init_parseTable();
    #ifdef DEBUG
    printParseTable();    
    #endif
    printf("==================================================\n");
    printf("FIRST and FOLLOW set automated\nBoth lexical and syntax analysis modules implemented\nEverything working as intended.\n"); 
    printf("==================================================\n"); 
    while(1){
        menuOptions(&choice);
        FILE* src = fopen(argv[1], "r");    
        initDoubleBuffer(src);
        line_number = 1;        

        if(choice == 0){
            return 0;
        }
        else if(choice == 1){
            printf("==================================================\n");
            cleanCode(stdout);
            printf("==================================================\n");           
        }
        else if(choice == 2){
            printf("==================================================\n");
            printTokenList();
            printf("==================================================\n");
        }
        else if(choice == 3){
            FILE* out = fopen(argv[2], "w");
            printf("==================================================\n");
            checkSyntacticCorrectness(out);
            printf("==================================================\n");            
        }
        else if(choice == 4){
            printf("==================================================\n");
            timeParser();
            printf("==================================================\n");             
        }
    }    
}