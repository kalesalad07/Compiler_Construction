/*Group Number: 41
Ishaan Kale - 2022A7PS0084P
Adithya Chittem - 2022A7PS0012P
Deepan Roy - 2022A7PS0004P
Ashish Goel - 2022A7PS0009P
Aryan Raju Mandapati - 2022A7PS0158P
Vandit Shah - 2022A7PS0153P*/

#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 50
static char buffer[2][BUFFER_SIZE];
static int bufferCount[2] = {0, 0};
static int bufferStatus[2] = {0, 0}; // 0: needs reload, 1: loaded
static int currentBuffer = 0;
static int forwardIndex = 0;
static FILE *source = NULL;

/*size_t loadBuffer(int bufIndex)
Parameters:
int bufIndex - The buffer to be loaded
Output : The number of characters read from file
*/
static size_t loadBuffer(int bufIndex){
    size_t n = fread(buffer[bufIndex], sizeof(char), BUFFER_SIZE, source);
    bufferStatus[bufIndex] = 1;
    bufferCount[bufIndex] = n;
    return n;
}

/*void initDoubleBuffer(FILE *fp)
Parameters:
FILE* fp - The source file used to load the buffers (sets the global variable)
This function sets up the double buffer scheme and loads both the buffers
*/
void initDoubleBuffer(FILE *fp){
    source = fp;
    currentBuffer = 0;
    forwardIndex = 0;

    loadBuffer(0);
    loadBuffer(1);
}

/*char getNextChar()
Reads a character from the buffer and returns it.
Also handles switching and loading the buffer
*/
char getNextChar(){
    if (forwardIndex >= bufferCount[currentBuffer]){
        bufferStatus[currentBuffer] = 0;
        currentBuffer = 1 - currentBuffer;
        forwardIndex = 0;

        if(bufferStatus[currentBuffer] == 0)loadBuffer(currentBuffer);

        if(bufferCount[currentBuffer] == 0) return EOF;
    }

    return buffer[currentBuffer][forwardIndex++];
}

/*void ungetChar()
Moves the forwardIndex back. Used for retraction
*/
void ungetChar(){
    if(forwardIndex == 0){
        currentBuffer = 1 - currentBuffer;
        forwardIndex = BUFFER_SIZE;
    }
    forwardIndex--;
}