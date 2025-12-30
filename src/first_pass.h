
#ifndef FIRST_PASS_H
#define FIRST_PASS_H
#include "assembler.h"


extern int has_error;
int is_empty_or_comment(char *line);
void trim_white_space(char *line);
int is_label_definition(char *line);
int is_valid_label_name(char *name, int line_number);
InstructionType get_instruction_type(char *line);
void handel_data_instruction(char *line,DataImage *dataImage,int *length, int lineNumber);
void handel_string_instruction(char *line,DataImage *dataImage,int *length, int lineNumber);
void handel_mat_instruction(char *line,DataImage *dataImage,int *length, int lineNumber);
void handel_extern_instruction(char *line,SymbolTable *symbolTable, int lineNumber);
void handle_code_instruction(char *line,CodeImage *codeImage,int *length, int lineNumber);
void add_code_instruction(int opcode, int srcMethod, int dstMethod, char *srcOperand, char *dstOperand,CodeImage *codeImage,int *length,int lineNumber);
unsigned short immediateToBinary(int value);
unsigned short registersToBinary(int register_number1, int register_number2);
int numberOfRegister(char *str);
int get_addressing_method(char *operand);
int add_data(int value,DataImage *dataImage,int *length,int lineNumber);
int add_str(char *str,DataImage *dataImage,int *length,int lineNumber);
int add_mat(char *line,DataImage *dataImage,int *length,int lineNumber);
void handle_instruction(char *line, InstructionType instruction,SymbolTable *symbolTable,CodeImage *codeImage, DataImage *dataImage  ,int *length, int lineNumber, char *lableName);
int check_length(int *length);
void first_pass(FILE *source, char* sourceName);

#endif /*FIRST_PASS_H*/
