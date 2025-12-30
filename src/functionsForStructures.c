#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "commands.h"

#define NUMBER_OF_COMMAND 16
#define NUMBER_OF_REGISTERS 8

#include "functionsForStructures.h"

#include "first_pass.h"

/*****************************************Functions for command ****************/
int findOppcode(char *command) {
    int i;
    for (i = 0; i < NUMBER_OF_COMMAND; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            return commands[i].opcode;
        }
    }
    return -1;
}
int findRegister(char *operand) {
    /* רגיסטר חוקי: r + ספרה 0-7*/
    if (operand[0] == 'r' && strlen(operand) == 2 &&
        operand[1] >= '0' && operand[1] <= '7') {
        return 1;
        }
    return 0;
}




/*****************************************Functions for symbol table****************/
/*Function for add Lable for SymbolTable*/
void addSymbole(SymbolTable *table,char *name, int address, SymbolType type,int *has_error,int lineNumber){
    Symbol *new_symbol = (Symbol *)malloc(sizeof(Symbol));
    Symbol *current;
    if (!new_symbol) {
        printf("Memory allocation failed for symbol.\n");
        exit(1);
    }
    strncpy(new_symbol->name, name, MAX_LABEL_SIZE);
    if (strcmp(new_symbol->name,name)!=0) {
        printf("line %d:The symbol name is too long.\n",lineNumber);
    }
    new_symbol->address = address;
    new_symbol->type = type;
    new_symbol->is_entry=0;
    new_symbol->next = NULL;

    if (table->head == NULL) {
        table->head = new_symbol;
    }
    else {
        current = table->head;
        while (current->next != NULL) {
            if (strcmp(current->name,new_symbol->name) == 0) {
                printf("line %d:Symbol already exists.\n",lineNumber);
                *has_error = 1;
                exit(1);
            }
            current = current->next;
        }
        current->next = new_symbol;
    }
}
/*Function for search lable on SymnolTable*/
Symbol *find_symbol(SymbolTable *table, const char *name){
    Symbol *current = table->head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/*Function to free the memory of each element in a list*/
void free_symbols(SymbolTable *table){
    Symbol *current = table->head;
    Symbol *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}

void addSymbolEntry(SymbolTableEntry *table ,char *lable,int *has_error,int lineNumber) {
    SymbolEntry *new_symbol_entry = (SymbolEntry *)malloc(sizeof(SymbolEntry));
    SymbolEntry *current;
    if (!new_symbol_entry) {
        printf("Memory allocation failed for symbol.\n");
        exit(1);
    }
    strncpy(new_symbol_entry->name, lable, MAX_LABEL_SIZE);
    if (strcmp(new_symbol_entry->name,lable)!=0) {
        printf("line %d:The symbol name is too long.\n",lineNumber);
    }
    new_symbol_entry->next = NULL;

    if (table->head == NULL) {
        table->head = new_symbol_entry;
    }
    else {
        current = table->head;
        while (current->next != NULL) {
            if (strcmp(current->name,new_symbol_entry->name) == 0) {
                printf("line %d:Symbol already declared.\n",lineNumber);
                *has_error = 1;
                exit(1);
            }
            current = current->next;
        }
        current->next = new_symbol_entry;
    }
}

/*Function to free the memory of each element in a list*/
void free_symbolsEntry(SymbolTableEntry *table){
    SymbolEntry *current = table->head;
    SymbolEntry *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}

/******************Functions for code image**************************************/
/*Function to add a line to the code image according to its parameter values*/
void add_code_word(CodeImage *codeImage, int address, unsigned short binary_value, char *lableName){
    CodeWord *NewCodeWord = (CodeWord *)malloc(sizeof(CodeWord));
    CodeWord *current;
    if (!NewCodeWord) {
        printf("Memory allocation failed for CodeWord.\n");
        exit(1);
    }
    if (lableName && strlen(lableName) > 0)
        strncpy(NewCodeWord->lableName, lableName, MAX_LABEL_SIZE);
    else
        NewCodeWord->lableName[0] = '\0';
    NewCodeWord->address = address;
    NewCodeWord->binary_value = binary_value;
    NewCodeWord->next = NULL;

    if (codeImage->head == NULL) {
        codeImage->head = NewCodeWord;
    }
    else {
        current = codeImage->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = NewCodeWord;
    }
}

/*Function to free the memory of each element in a list*/
void free_code_image(CodeImage *codeImage){
    CodeWord *current = codeImage->head;
    CodeWord *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}

/******************Functions for data image**************************************/
/*Function to add a line to the data image according to its parameter values*/
void add_data_word(DataImage *dataImage, int address, unsigned short binary_value){
    DataWord *NewDataWord = (DataWord *)malloc(sizeof(DataWord));
    DataWord *current;
    if (!NewDataWord) {
        printf("Memory allocation failed for DataWord.\n");
        exit(1);
    }
    NewDataWord->address = address;
    NewDataWord->binary_value = binary_value;
    NewDataWord->next = NULL;

    if (dataImage->head == NULL) {
        dataImage->head = NewDataWord;
    }
    else {
        current = dataImage->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = NewDataWord;
    }
}

/*Function to free the memory of each element in a list*/
void free_data_image(DataImage *dataImage){
    DataWord *current = dataImage->head;
    DataWord *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}
