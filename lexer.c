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
#include <ctype.h>
#include <math.h>
#include "double_buffer.h"
#include "hash_tables.h"
#include "lexerDef.h"

/*void handleComments()
Reads all characters until the newline (ignores single line comments)
Only call after detecting a comment (%)
*/
void handleComments(){
    while(getNextChar() != '\n');
    ungetChar();
}

/*void handleWhitespaces()
Ignores all whitespaces after the first one (single whitespace still used as lexeme boundary)
Only called after detecting a whitespace
*/
void handleWhitespaces(){
    char c = getNextChar();
    while(c == ' ' || c == '\t') c = getNextChar();
    ungetChar();
}

/*int eval_TK_NUM(char* lexeme)
Evaluates the lexeme to an integer and returns the value
*/
int eval_TK_NUM(char* lexeme){
    return atoi(lexeme);
}

/*double eval_TK_RNUM_no_exponent(char* lexeme)
Evaluates an RNUM lexeme without the exponent and returns the value
*/
double eval_TK_RNUM_no_exponent(char* lexeme){
    int integerPart, decimalPart; 
    sscanf(lexeme, "%d.%d", &integerPart, &decimalPart);
    double res = integerPart;
    res += decimalPart/100.0;
    return res;

}

/*double eval_TK_RNUM_exponent(char* lexeme)
Evaluates an RNUM lexeme with the exponent and returns the value
*/
double eval_TK_RNUM_exponent(char* lexeme){
    int integerPart, decimalPart, exponentPart;
    sscanf(lexeme, "%d.%2dE%d", &integerPart, &decimalPart, &exponentPart);
    double res = integerPart;
    res += decimalPart/100.0;
    res = res * pow(10, exponentPart);
    return res;
}

/*Token lex()
This function contains the implementation of the DFA
It reads char by char and goes to the next state until it reaches a final state.
It returns the token on finding it, or reports a lexical error
*/
Token lex() {
    char lexeme[LEXEME_MAX_SIZE];
    int lex_len = 0;
    int state = 1;
    char c;
    Token toRet;
    while(1){        
        switch(state){
            case 1:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'a' >= 0 && c-'z' <= 0){
                    if(c-'b' >= 0 && c-'d' <= 0){
                        state = 4;
                    }
                    else{
                        state = 2;
                    }
                }
                else if(c-'0' >= 0 && c-'9' <=0){
                    state = 9;
                }
                else if(c == '_'){
                    state = 19;
                }
                else if(c == '#'){
                    state = 23;
                }
                else if(c == '<'){
                    state = 26;
                }
                else if(c == '='){
                    state = 32;
                }
                else if(c == '!'){
                    state = 34;
                }
                else if(c == '>'){
                    state = 36;
                }
                else if(c == '-'){
                    state = 39;
                }
                else if(c == '+'){
                    state = 40;                    
                }
                else if(c == ')'){
                    state = 41;
                }
                else if(c == '('){
                    state = 42;
                }
                else if(c == '.'){
                    state = 43;
                }
                else if(c == ':'){
                    state = 44;
                }
                else if(c == '*'){
                    state = 45;                    
                }
                else if(c == '/'){
                    state = 46;
                }
                else if(c == '&'){
                    state = 47;
                }
                else if(c == '@'){
                    state = 50;
                }
                else if(c == '~'){
                    state = 53;
                }
                else if(c == '%'){
                    state = 54;
                }
                else if(c == ']'){
                    state = 55;
                }
                else if(c == '['){
                    state = 56;
                }
                else if(c == ','){
                    state = 57;
                }
                else if(c == ';'){
                    state = 58;
                }
                else if(c == '\n'){
                    state = 59;
                }
                else if(c == ' ' || c == '\t' || c == '\r'){
                    handleWhitespaces();
                    lex_len--;
                    state = 1;
                }
                else if(c == EOF){
                    toRet.type = TK_EOF;
                    return toRet;
                }
                else{
                    fprintf(stderr, "Line number %d: Error: Unknown Symbol <%c>\n", line_number, c);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;

            case 2:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'a' >= 0 && c-'z' <= 0){
                    state = 2;
                }
                else{
                    state = 3;
                }
                break;
            
            case 3:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0'; 
                toRet.type = TK_FIELDID;
                toRet.lexeme = strdup(lexeme);
                toRet.line_num = line_number;
                TokenType table_token;
                if((table_token = lookupSymbol(toRet.lexeme)) == EPS){
                    insertSymbol(toRet.lexeme, toRet.type);
                }
                else{
                    toRet.type = table_token;
                }                
                return toRet;
            
            case 4:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'a' >= 0 && c-'z' <= 0){
                    state = 2;
                }
                else if(c-'2' >= 0 && c-'7' <= 0){
                    state = 5;
                }
                else{
                    state = 3;
                }
                break;
            
            case 5:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'b' >= 0 && c-'d' <= 0){
                    state = 6;
                }
                else if(c-'2' >= 0 && c-'7' <= 0){
                    state = 7;
                }
                else{
                    state = 8;
                }
                break;
            
            case 6:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'b' >= 0 && c-'d' <= 0){
                    state = 6;
                }
                else if(c-'2' >= 0 && c-'7' <= 0){
                    state = 7;
                }
                else{
                    state = 8;
                }
                break;
            
            case 7:
                c = getNextChar();
                lexeme[lex_len++] = c;
                if(c-'2' >= 0 && c-'7' <= 0){
                    state = 7;
                }
                else{
                    state = 8;
                }
                break;
            
            case 8:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                if(lex_len >= 2 && lex_len <= 20){
                    toRet.type = TK_ID;
                    toRet.lexeme = strdup(lexeme);
                    toRet.line_num = line_number;
                    TokenType table_token;
                    if((table_token = lookupSymbol(toRet.lexeme)) == EPS){
                        insertSymbol(toRet.lexeme, toRet.type);
                    }
                    else{
                        toRet.type = table_token;
                    }                
                    return toRet;
                }
                else{
                    toRet.type = TK_ERROR;
                    fprintf(stderr, "Line number %d: Error :Variable Identifier is longer than the prescribed length of 20 characters.\n",line_number);
                    return toRet;
                }
                break;
            
            case 9:
                c = getNextChar();
                lexeme[lex_len++] = c;
                
                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 9;
                }
                else if(c == '.'){
                    state = 11;
                }
                else state = 10;
                break;
            
            case 10:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_NUM;
                toRet.line_num = line_number;
                toRet.value = eval_TK_NUM(lexeme);
                return toRet;
            
            case 11:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 12;
                }
                else{
                    state = 60;                   
                }
                break;
            
            case 12:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 13;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line numbers %d: Error: Unknown Pattern <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 13:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == 'E'){
                    state = 15;
                }
                else state = 14;
                break;
            
            case 14:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_RNUM;
                toRet.line_num = line_number;
                toRet.value = eval_TK_RNUM_no_exponent(lexeme);
                return toRet;
            
            case 15:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '+' || c == '-'){
                    state = 16;
                }
                else if(c-'0' >= 0 && c-'9' <= 0){
                    state = 17;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line numbers %d: Error: Unknown Pattern <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 16:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 17;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line numbers %d: Error: Unknown Pattern <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 17:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 18;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line numbers %d: Error: Unknown Pattern <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 18:
                lexeme[lex_len]= '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_RNUM;
                toRet.line_num = line_number;
                toRet.value = eval_TK_RNUM_exponent(lexeme);
                return toRet;
            
            case 19:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if((c-'a' >= 0 && c-'z' <= 0) || (c-'A' >= 0 && c-'Z' <= 0)){
                    state = 20;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line Number %d: Unrecognized pattern <%s>.\n", line_number, lexeme);
                    toRet.type= TK_ERROR;
                    return toRet;
                }
                break;
            
            case 20:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if((c-'a' >= 0 && c-'z' <= 0) || (c-'A' >= 0 && c-'Z' <= 0)){
                    state = 20;
                }
                else if(c-'0' >= 0 && c-'9' <= 0){
                    state = 21;
                }
                else{
                    state = 22;
                }
                break;
            
            case 21:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'0' >= 0 && c-'9' <= 0){
                    state = 21;
                }
                else{
                    state = 22;
                }
                break;
            
            case 22:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                if(lex_len <= 30){
                    toRet.type = TK_FUNID;
                    toRet.lexeme = strdup(lexeme);
                    toRet.line_num = line_number;
                    TokenType table_token;
                    if((table_token = lookupSymbol(toRet.lexeme)) == EPS){
                        insertSymbol(toRet.lexeme, toRet.type);
                    }
                    else{
                        toRet.type = table_token;
                    }                
                    return toRet;
                }
                else{
                    toRet.type = TK_ERROR;
                    fprintf(stderr, "Line number %d: Error :Function Identifier is longer than the prescribed length of 30 characters.\n",line_number);
                    return toRet;
                }
                break;
            
            case 23:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'a' >= 0 && c-'z' <= 0){
                    state = 24;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    toRet.type = TK_ERROR;
                    fprintf(stderr, "Line number %d: Unrecognized pattern <%s>.\n", line_number, lexeme);
                    return toRet;
                }
                break;
            
            case 24:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c-'a' >= 0 && c-'z' <= 0){
                    state = 24;
                }
                else{
                    state = 25;
                }
                break;
            
            case 25:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_RUID;
                toRet.line_num = line_number;
                return toRet;
            
            case 26:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '-'){
                    state = 27;
                }
                else if(c == '='){
                    state = 30;
                }
                else{
                    state = 31;
                }
                break;
            
            case 27:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '-'){
                    state = 28;
                }
                else{
                    state = 61;
                }
                break;
            
            case 28:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '-'){
                    state = 29;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line Number %d: Error: Unrecognized pattern <%s>.\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 29:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_ASSIGNOP;
                toRet.line_num = line_number;
                return toRet;
            
            case 30:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_LE;
                toRet.line_num = line_number;
                return toRet;
            
            case 31:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_LT;
                toRet.line_num = line_number;
                return toRet;

            case 32:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '='){
                    state = 33;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line Number %d: Unrecognized symbol <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;                
                }
                break;
            
            case 33:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_EQ;
                toRet.line_num = line_number;
                return toRet;
            
            case 34:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '='){
                    state = 35;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';
                    fprintf(stderr, "Line Number %d: Unrecognized symbol <%s>\n", line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;                
                }
                break;
            
            case 35:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_NE;
                toRet.line_num = line_number;
                return toRet;

            case 36:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '='){
                    state = 37;
                }
                else state = 38;
                break;
            
            case 37:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_GE;
                toRet.line_num = line_number;
                return toRet;
            
            case 38:
                ungetChar();
                lex_len--;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_GT;
                toRet.line_num = line_number;
                return toRet;
            
            case 39:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_MINUS;
                toRet.line_num = line_number;
                return toRet;
            
            case 40:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_PLUS;
                toRet.line_num = line_number;
                return toRet;
            
            case 41:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_CL;
                toRet.line_num = line_number;
                return toRet;
            
            case 42:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_OP;
                toRet.line_num = line_number;
                return toRet;
            
            case 43:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_DOT;
                toRet.line_num = line_number;
                return toRet;
            
            case 44:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_COLON;
                toRet.line_num = line_number;
                return toRet;
            
            case 45:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_MUL;
                toRet.line_num = line_number;
                return toRet;
            
            case 46:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_DIV;
                toRet.line_num = line_number;
                return toRet;
            
            case 47:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '&'){
                    state = 48;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';

                    fprintf(stderr, "Line Number %d: Error: Unrecognized Pattern <%s>.\n",line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 48:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '&'){
                    state = 49;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';

                    fprintf(stderr, "Line Number %d: Error: Unrecognized Pattern <%s>.\n",line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 49:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_AND;
                toRet.line_num = line_number;
                return toRet;
                
            case 50:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '@'){
                    state = 51;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';

                    fprintf(stderr, "Line Number %d: Error: Unrecognized Pattern <%s>.\n",line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 51:
                c = getNextChar();
                lexeme[lex_len++] = c;

                if(c == '@'){
                    state = 52;
                }
                else{
                    ungetChar();
                    lex_len--;
                    lexeme[lex_len] = '\0';

                    fprintf(stderr, "Line Number %d: Error: Unrecognized Pattern <%s>.\n",line_number, lexeme);
                    toRet.type = TK_ERROR;
                    return toRet;
                }
                break;
            
            case 52:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_OR;
                toRet.line_num = line_number;
                return toRet;
            
            case 53:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_NOT;
                toRet.line_num = line_number;
                return toRet;

            case 54:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_COMMENT;
                toRet.line_num = line_number;
                handleComments();
                return toRet;
            
            case 55:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_SQR;
                toRet.line_num = line_number;
                return toRet;
            
            case 56:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_SQL;
                toRet.line_num = line_number;
                return toRet;
            
            case 57:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_COMMA;
                toRet.line_num = line_number;
                return toRet;

            case 58:
                lexeme[lex_len] = '\0';
                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_SEM;
                toRet.line_num = line_number;
                return toRet;
            
            case 59:
                lex_len = 0;
                line_number++;
                state = 1;
                break;

            case 60:
                ungetChar();
                ungetChar();
                lex_len -= 2;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_NUM;
                toRet.line_num = line_number;
                toRet.value = eval_TK_NUM(lexeme);
                return toRet;
            
            case 61:
                ungetChar();
                ungetChar();
                lex_len -= 2;
                lexeme[lex_len] = '\0';

                toRet.lexeme = strdup(lexeme);
                toRet.type = TK_LT;
                toRet.line_num = line_number;
                return toRet;
            
            default:
                fprintf(stderr, "Unexpected state");
                toRet.type = TK_ERROR;
                return toRet;
        }
    }
}

/*void cleanCode(FILE* fp)
Parameters: 
FILE* fp - The file to output clean code to (pass stderr for console output)
Prints the code after clearing comments and whitespaces
*/
void cleanCode(FILE* fp){
    char c;
    while((c = getNextChar()) != EOF){

        if(c == ' '){
            fprintf(fp, "%c", c);
            handleWhitespaces();
        } 
        else if(c == '%') handleComments();
        else {
            fprintf(fp, "%c", c);
        }
    }
}

/*Token getNextToken()
This function retrieves the next valid token from the input stream.
Ignores comments and lexical errors.
*/
Token getNextToken(){
    Token t = lex();
    while(t.type == TK_COMMENT || t.type == TK_ERROR) t = lex();
    return t;
}

/*void printTokenList()
Prints a list of recognized tokens, displaying their line number, lexeme, and token type.
*/
void printTokenList(){
    Token t;
    while(1){
        t = lex();
        if(t.type == TK_EOF) break;
        if(t.type != TK_ERROR){
            printf("Line Number %d \tLexeme %15s\t Token %s\n", line_number, t.lexeme, TokenTypeStrings[t.type]);
        }            
    }
}