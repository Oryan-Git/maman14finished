
#ifndef FUNCTIONSFORSTRUCTURES_H
#define FUNCTIONSFORSTRUCTURES_H
#include "assembler.h"
/*************** Command-related functions ***************/
int findOppcode(char *command);
int findRegister(char *operand);

/*************** Symbol table functions ***************/
void addSymbole(SymbolTable *table, char *name, int address, SymbolType type,int *has_error,int lineNumber);
Symbol *find_symbol(SymbolTable *table, const char *name);
void free_symbols(SymbolTable *table);
void addSymbolEntry(SymbolTableEntry *table ,char *lable,int *has_error,int lineNumber);
void free_symbolsEntry(SymbolTableEntry *table);
/*************** Code image functions ***************/
void add_code_word(CodeImage *codeImage, int address, unsigned short binary_value, char *lableName);
void free_code_image(CodeImage *codeImage);

/*************** Data image functions ***************/
void add_data_word(DataImage *dataImage, int address, unsigned short binary_value);
void free_data_image(DataImage *dataImage);


#endif /*FUNCTIONSFORSTRUCTURES_H*/
