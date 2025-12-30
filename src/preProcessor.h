
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_LINE_SIZE 82
#define TRUE 1
#define FALSE 0
/*Creating a type of a macro struct*/
typedef struct macro{
    char* name;
    char* content;
    struct macro* next;

}macro_node;
FILE* createSourceFile(char* sourceName);
int checkLineLength(char* line, int lineNumber, FILE* source);
FILE* createPreProcessedFile(char* sourceName);
macro_node* isExistingMacro(char* line, macro_node* head);
int isMacroLine(char* line, int* didError, int lineNumber);
int isMacroNameValid(char* line, macro_node* head, int lineNumber, int* didError);
macro_node* addMacroToList(char*line, macro_node* head, int* lineNumber, FILE* source, int* didError);
void freeMacroList(macro_node* head);
char* duplicateString(char* line);
char* handleTabsAndSpaces(char* line);
int isEmptyLine(char* line);
int didmcroEndError(char* line, int* didError, int lineNumber);
void deletePreprocessed(char* sourceName);
#endif /*PREPROCESSOR_H*/
