
#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "assembler.h"

void handel_entry_instruction(char *line, int line_number, int *has_error, SymbolTable *symbolTable);
Symbol* search_symbolTable(char *label, SymbolTable *symbolTable, int *has_error, int line_number, int for_entry);
void complete_code_image(CodeImage *codeImage, SymbolTable *symbolTable, int *has_error);
unsigned short binaryValue(Symbol *symbol);
void write_ext_file(char *fileName, CodeImage *codeImage, SymbolTable *symbolTable, int *has_error);
void write_ent_file(char *fileName, SymbolTable *symbolTable);
void to_base4(int num,char *result,int Number_of_letters_in_base_four);
int length_of_codeImage( CodeImage *codeImage);
void second_pass(FILE *source, CodeImage *codeImage, DataImage *dataImage, SymbolTable *symbolTable,int *length ,int ic,int dc,int *has_error, char* sourceName);
#endif /*SECOND_PASS_H*/
