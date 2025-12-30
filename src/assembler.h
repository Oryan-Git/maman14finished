#ifndef ASSEMBLER_H
#define ASSEMBLER_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
/****************************Constant****************************************************/
#define MAX_LABEL_SIZE 31
#define IC 100
#define DC 0
#define TRUE 1
#define FALSE 0
typedef struct Symbol Symbol;
typedef struct SymbolEntry SymbolEntry;
typedef struct CodeWord CodeWord;
typedef struct DataWord DataWord;
/********************Settings for the symbol table****************************************/
typedef enum {
    CODE_INSTRUCTION,DATA_INSTRUCTION,STRING_INSTRUCTION,MAT_INSTRUCTION,
    EXTERN_INSTRUCTION,ENTRY_INSTRUCTION} InstructionType;
/*To easily know what type of label it is*/
typedef enum { CODE, DATA, EXTERNAL, ENTRY } SymbolType;

/* struct for Lable*/
struct Symbol{
    char name [MAX_LABEL_SIZE];
    int address; /*Decimal address*/
    SymbolType type;
    int is_entry;
    Symbol *next; /*Pointer to the next unit*/
};
/*First Lable in SymboleTable*/
typedef struct {
    Symbol *head;
}SymbolTable;

struct SymbolEntry{
    char name [MAX_LABEL_SIZE];
    struct SymbolEntry *next; /*Pointer to the next unit*/
};

typedef struct {
    SymbolEntry *head;
} SymbolTableEntry;

/***************************Structures for the code image************************************/
/*Structure for one line in the code image*/
 struct CodeWord{
    int address; /*IC*/
    unsigned short binary_value; /* We will only use the first 10 bits.*/
    char lableName [MAX_LABEL_SIZE]; /* empty string if it not label and tha name of the lable if it is*/
    struct CodeWord *next;
};

/*First line in Code Image*/
typedef struct {
    CodeWord *head;
}CodeImage;

/***************************Structures for data image**************************************/
/*Structure for one line in the data image*/
struct DataWord {
    int address; /* DC*/
    unsigned short binary_value; /* We will only use the first 10 bits.*/
    struct DataWord *next;
};

/*First line in Code Image*/
typedef struct {
    DataWord *head;
}DataImage;



#endif /* ASSEMBLER_H*/
