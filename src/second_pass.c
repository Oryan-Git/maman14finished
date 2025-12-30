#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "first_pass.h"
#include "errorsFirstPass.h"
#include "functionsForStructures.h"
#include "second_pass.h"
#define MAX_LINE_LENGTH 82
#define IS_ENTRY 1
#define A 0
#define E 1
#define R 2
#define TRUE 1
#define FALSE 0
#define BASE 4

/*A function that receives a line that is an entry and marks it as is_entry and checks whether the label is already defined as extern*/
void handel_entry_instruction(char *line,int line_number,int *has_error,SymbolTable *symbolTable) {
    char *lable = strstr(line,".entry");
    Symbol *symbol;
    lable = lable+6; /*Now lable points to the place after .entry*/
    while (isspace(*lable)) lable++;
    if (*lable == '\0') {

        *has_error = TRUE;
        return;
    }
    symbol = search_symbolTable(lable,symbolTable,has_error,line_number,TRUE);/*we search the symbol*/
    if (symbol==NULL) {
        *has_error = TRUE;
        return;
    }
    if (*has_error==FALSE) {/*if in the search we found the symbol is also extern*/
        symbol->is_entry=IS_ENTRY;
    }
}

/*A function that searches the symbol table for the label with the received name and returns it.*/
Symbol* search_symbolTable(char *label, SymbolTable *symbolTable, int *has_error, int line_number, int for_entry) {
    Symbol *temp = symbolTable->head;
    while (temp != NULL) {
        if (strcmp(temp->name, label) == 0) {
            if (for_entry==TRUE) {
                if (temp->type == EXTERNAL) {/*check if it also marked as extern*/
                    *has_error = TRUE;
                    return NULL;
                }
            }
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
/*A function that goes over the code image and wherever we didn't code in the first pass, it completes the coding.*/
void complete_code_image(CodeImage *codeImage,SymbolTable *symbolTable,int *has_error) {
    Symbol *lable;
    CodeWord *temp = codeImage->head;
    while (temp!=NULL) {
        if (temp->lableName[0] != '\0') { /*if we are in lable line*/
            lable = search_symbolTable(temp->lableName,symbolTable,has_error,0,FALSE);/*We are looking for the label with the following name in the symbol table.*/
            if (lable==NULL) {
                printf("the lable : %s doesnt exist\n",temp->lableName);
                *has_error=TRUE;
            }
            else if (*has_error==FALSE) {
                temp->binary_value = binaryValue(lable);/*encoding*/
            }
        }
        temp = temp->next;
    }
}

/*A function that accepts a label and, based on its type, returns the correct encoding for it.*/
unsigned short binaryValue(Symbol *symbol) {
    unsigned short binary = 0;
    binary |= (symbol->address&0xFF)<<2;
    if (symbol->type == EXTERNAL) {
        binary |= (E & 0x3); /*  ERA = 01*/
    } else {
        binary |= (R & 0x3); /*  ERA = 10*/
    }

    return binary;
}


/* A function that creates an ob file and inserts the code image and data into it */
void write_ob_file(char *filename, CodeImage *codeIimage, DataImage *dataImage, int ic, int dc)
{
    FILE *fp;
    char base_ic[BASE+1], base_dc[BASE+1], base_addr[BASE+1], base_val[BASE+2], obFileName[20];
    CodeWord *codeWord=codeIimage->head;
    DataWord *dataWord = dataImage->head;
    sprintf(obFileName,"%s.ob",filename);
    fp = fopen(obFileName, "w");
    if (!fp) {
        printf("Error: cannot open %s for writing\n", filename);
        return;
    }

    to_base4(ic-100, base_ic, 3);
    to_base4(dc, base_dc, 2);
    fprintf(fp, "    %-4s %-4s\n", base_ic, base_dc);
    /* base 4 code image */
    while (codeWord) {
        to_base4(codeWord->address, base_addr, BASE);
        to_base4(codeWord->binary_value, base_val,BASE+1);
        fprintf(fp, "%-4s     %-4s\n", base_addr, base_val);
        codeWord = codeWord->next;
    }
    /* base for data image */
    while (dataWord) {
        to_base4((dataWord->address) +ic, base_addr, BASE);
        to_base4(dataWord->binary_value, base_val, BASE+1);
        fprintf(fp, "%-4s     %-4s\n", base_addr, base_val);
        dataWord = dataWord->next;
    }

    fclose(fp);
}

/*A function that passes a symbolTable and creates an ent file with all the entry labels with their address.*/
void write_ent_file(char *filename, SymbolTable *symbolTable)
{
    FILE *fp;
    char base_addr[BASE+1],entFileName[20];
    Symbol *symbol;
    int has_entries = 0;
    /* Checking if there are any entry labels at all*/
    for (symbol = symbolTable->head; symbol!=NULL; symbol = symbol->next) {
        if (symbol->is_entry) {
            has_entries = 1;
            break;
        }
    }
    if (has_entries==0) return; /* There are no entry labels so no ent file is generated. */
    sprintf(entFileName,"%s.ent",filename);
    fp = fopen(entFileName, "w");
    if (!fp) {
        printf("Error: cannot open %s for writing\n", filename);
        return;
    }

    for (symbol = symbolTable->head; symbol!=NULL; symbol = symbol->next) {
        if (symbol->is_entry) {
            to_base4(symbol->address, base_addr, BASE);
            fprintf(fp, "%s   %s\n", symbol->name, base_addr);
        }
    }
    fclose(fp);
}

/* A function that passes a codeImage and creates an ext file with all the extern labels with their address if they in the codeImage also and . */
void write_ext_file(char *filename,CodeImage *codeImage, SymbolTable *symbolTable,int *has_error)
{
    FILE *fp;
    char base_addr[BASE+1],extFileName[20];
    Symbol *symbol;
    CodeWord *codeWord =  codeImage->head;
    int has_externs = 0;/* if there are any extern labels at all*/
    sprintf(extFileName,"%s.ext",filename);
    fp = fopen(extFileName, "w");
    if (!fp) {
        printf("Error: cannot open %s for writing\n", filename);
        return;
    }
    while (codeWord!=NULL) {
        if (codeWord->lableName[0]!='\0') {/*if we are in lable line*/
             symbol = search_symbolTable(codeWord->lableName, symbolTable, has_error, 0, FALSE);
            if (symbol!=NULL && symbol->type == EXTERNAL) {
                has_externs = 1;
                to_base4(codeWord->address,base_addr,BASE);
                fprintf(fp, "%s   %s\n", symbol->name, base_addr);/*insert to the file the lable name and the adress*/
            }
        }
        codeWord = codeWord->next;
    }
    if (!has_externs) { /* There are no extern labels so no ent file is generated. */
        remove(extFileName);
        return;
    }
    fclose(fp);
}

/*A function that accepts a number and adds the number in base 4 to an array called result. */
void to_base4(int num,char *result,int Number_of_letters_in_base_four) {
    char digits[] = {'a', 'b', 'c', 'd'}; /* a is 0, b is 1, c is 2 and d is 3*/
    int i;
    result[Number_of_letters_in_base_four]='\0';
    for (i = Number_of_letters_in_base_four-1; i >= 0; i--) {
        result[i] = digits[num%BASE]; /*Conversion and insertion into the array*/
        num = num/BASE;
    }
}

int length_of_codeImage(CodeImage *codeImage) {
    int length = 0;
    CodeWord *current = codeImage->head;
    while (current!=NULL) {
        length++;
        current = current->next;
    }
    return length;
}

void second_pass(FILE *source,CodeImage *codeImage,DataImage *dataImage,SymbolTable *symbolTable,int *length ,int ic,int dc,int *has_error, char* sourceName) {
    int line_number = 0;
    char line[MAX_LINE_LENGTH];
    InstructionType instructionType;

    while (fgets(line, MAX_LINE_LENGTH, source)) {
        line_number++;
        line[strcspn(line, "\n")] = '\0'; /*delete /n */
        if (is_empty_or_comment(line)) {
            continue;
        }
        trim_white_space(line);
        if (!is_label_definition(line)) { /*we check if the line is definition of lable*/
            instructionType = get_instruction_type(line);
            if (instructionType == ENTRY_INSTRUCTION) {
                handel_entry_instruction(line,line_number,has_error,symbolTable);
            }
        }

    }
    complete_code_image(codeImage,symbolTable,has_error);
    if (*has_error == FALSE) {
        write_ob_file(sourceName,codeImage,dataImage,ic,dc);
        write_ent_file(sourceName,symbolTable);
        write_ext_file(sourceName,codeImage,symbolTable,has_error);
	printf("\n\nAssembler finished working on %s\n\n", sourceName);


        free_symbols(symbolTable);
        free_code_image(codeImage);
        free_data_image(dataImage);
    } else {
        printf("\nAssembler failed due to previous errors for %s.\n", sourceName);
        free_symbols(symbolTable);
        free_code_image(codeImage);
        free_data_image(dataImage);
    }

}
