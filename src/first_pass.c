#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "first_pass.h"
#include "errorsFirstPass.h"
#include "functionsForStructures.h"
#include "second_pass.h"
#include "commands.h"

#define success 1
#define fail 0
#define MAX_LINE_LENGTH 82
#define MAX_COMMAND_LENGTH 4

#define IMMEDIATE 0
#define DIRECT  1
#define MATRIXACCESS 2
#define DIRECTREGISTER 3
#define SIZE 156

int ic = IC, dc = DC;
int has_error = 0;

/*Function that check if the line is comment or empty line*/
int is_empty_or_comment(char *line) {
    char *temp = line;
    int i;
    int len = strlen(temp);
    for (i = 0; i<len ; i++) {
        if (temp[i]== ';') { /*If the first character is ; regardless of the spaces before it Note  */
            return 1;
        }
        else if (temp[i]!=' '&& temp[i]!='\t') {
            return 0;
        }
    }
    return 1;
}

/*Function to delete space from the beginning and end*/
void trim_white_space(char *line) {
    char *start = line;
    int len;
    while (isspace(*start)) start++; /*Skip spaces from the beginning*/
    memmove(line, start, strlen(start) + 1); /*Copy what's left to the beginning*/
    len = strlen(line);
    while (len > 0 && isspace(line[len - 1])) { /*Skip spaces from the end*/
        line[len - 1] = '\0';
        len--;
    }
}

/*A function that checks whether there is an attempt to set a label. */
int is_label_definition(char *line) {
    char *colon = strchr(line, ':');
    if (colon == NULL) return 0;
    return 1;
}

/*A function that checks if the label name is valid*/
int is_valid_label_name(char *name, int line_number) {
    int i;
    if (!isalpha(name[0])) { /*Checks whether the first character is uppercase or lowercase.*/
        printf("Line %d: Invalid label, must start with a letter: '%s'\n", line_number, name);
        has_error = 1;
        return 0;
    }

    for (i = 1; name[i] != '\0'; i++) { /*Checks whether the character is an uppercase or lowercase letter or a number*/
        if (!isalnum(name[i])) {
            printf("Line %d: Invalid label : must contain only letters and digits: '%s'\n", line_number, name);
            has_error = 1;
            return 0;
        }
    }

    for (i = 0; i < sizeof(commands) / sizeof(Command); i++) { /*Make sure it is not the name of an existing command.*/
        if (strcmp(name, commands[i].name) == 0) {
            printf("Line %d: Invalid label : '%s' is a reserved command name\n", line_number, name);
            has_error = 1;
            return 0;
        }
    }
    return 1; /*Valid label name*/
}

/*Function that return the type of the instruction*/
InstructionType get_instruction_type(char *line) {
    if (strncmp(line, ".data", 5) == 0 && isspace(line[5])) return DATA_INSTRUCTION;
    if (strncmp(line, ".string", 7) == 0 && isspace(line[7])) return STRING_INSTRUCTION;
    if (strncmp(line, ".mat", 4) == 0 && (isspace(line[4]) || line[4] == '[')) return MAT_INSTRUCTION;
    if (strncmp(line, ".extern", 7) == 0 && isspace(line[7])) return EXTERN_INSTRUCTION;
    if (strncmp(line, ".entry", 6) == 0 && isspace(line[6])) return ENTRY_INSTRUCTION;

    return CODE_INSTRUCTION;
}

/*A function that accepts a .data directive and isolates each value and inserts it into the data image*/
void handel_data_instruction(char *line, DataImage *dataImage,int *length ,int lineNumber){
    char *endptr;
    char *params = strstr(line,".data");
    int value;
    params = params+5; /*Now params points to the place after .data*/
    while (isspace(*params)) params++; /*Skip spaces until the first parameter*/
    if (*params == '\0') {
        printf("Line %d: Missing numbers after .data\n", lineNumber);
        has_error=1;
        return;
    }
    while (*params != '\0') {
        while (isspace(*params)) params++; /*Deleting spaces between parameters*/
        value = strtol(params, &endptr, 10);
        if (!add_data(value,dataImage,length,lineNumber)) {
            printf("Line %d:Failed to add data to image\n", lineNumber);
        }
        params = endptr; /*Now params points to the next character after the number, either a comma or a whitespace character.*/
        while (isspace(*params)) params++; /*Manually jumps to the next comma if there is one*/
        if (*params == ',') params++;
    }
}

/*A function that accepts a .string directive and isolates each value and inserts it into the data image*/
void handel_string_instruction(char *line,DataImage *dataImage,int *length ,int lineNumber){
    char *params = strstr(line,".string");
    char *start;
    char *end;
    params = params+7; /*Now params points to the place after .string*/
    while (isspace(*params)) params++; /*Skip spaces until the string*/
    if (*params == '\0') {
        printf("Line %d: Missing string after .string\n", lineNumber);
        return;
    }
    start = params + 1; /* After the opening quote */
    end = strrchr(start, '"');
    *end = '\0';
    if (!add_str(start,dataImage,length,lineNumber)) {
        printf("Line %d:Failed to add data to image\n", lineNumber);
    }
}

/*A function that accepts a .mat directive and isolates each value and inserts it into the data image*/
void handel_mat_instruction(char *line,DataImage *dataImage,int *length,int lineNumber) {
    char *params = strstr(line, ".mat");
    params += 4; /*Now params points to the place after .mat*/
    if (*params == '\0') {
        printf("Line %d: Missing matrix values after .mat\n", lineNumber);
        return;
    }
    if (!add_mat(params,dataImage,length,lineNumber)) {
        printf("Line %d: Failed to add matrix data to image\n", lineNumber);
    }
}

/*Function for add lable from .extern to symbolTable*/
void handel_extern_instruction(char *line,SymbolTable *symbolTable, int lineNumber) {
    char label[MAX_LABEL_SIZE];
    char *params = strstr(line, ".extern");
    params = params+7;
    while (isspace(*params)) params++;

    if (sscanf(params, "%31s", label) != 1) return;
    if (is_valid_label_name(label,lineNumber)) {
        addSymbole(symbolTable,label, 0, EXTERNAL,&has_error,lineNumber);

    }
}

/*Function that get a line code that is not data, string or mat and adds it to the image code*/
void handle_code_instruction(char *line,CodeImage *codeImage,int *length,int lineNumber) {
    char command[MAX_COMMAND_LENGTH];
    char *operandsStart;
    char *srcOperand = NULL, *dstOperand = NULL;
    int opcode;
    int numOperands;
    char *comma;
    int srcMethod, dstMethod;
    while (isspace(*line)) line++;
    if (sscanf(line, "%31s", command) != 1) return;
    opcode = findOppcode(command); /* opcode according to command*/
    numOperands = commands[opcode].num_operands; /* number of operand of the command*/
    operandsStart = line+ strlen(command);
    while (isspace(*operandsStart)) operandsStart++;
    if (numOperands == 2) {
        comma = strchr(operandsStart, ',');
        *comma = '\0'; /*Terminates the first operand */
        srcOperand = operandsStart;
        dstOperand = comma + 1;
        trim_white_space(srcOperand);
        trim_white_space(dstOperand);
        /* Determining the methods of addressing */
        srcMethod = get_addressing_method(srcOperand);
        dstMethod = get_addressing_method(dstOperand);
        add_code_instruction(opcode, srcMethod, dstMethod, srcOperand, dstOperand,codeImage,length,lineNumber);
    }
    else if (numOperands == 1) {
        dstOperand = operandsStart;
        trim_white_space(dstOperand);
        dstMethod = get_addressing_method(dstOperand);
        add_code_instruction(opcode, -1, dstMethod,NULL, dstOperand,codeImage,length,lineNumber);
    }
    else if (numOperands == 0) {
        add_code_instruction(opcode, -1, -1,NULL, NULL,codeImage,length,lineNumber);
    }
}

/*A function that receives the opcode and addressing methods of each variable and inserts them into the code image according to the addressing methods and command type (if there is no destination or source variable, we mark the addressing method with -1)*/
void add_code_instruction(int opcode,int srcMethod,int dstMethod,char *srcOperand,char *dstOperand,CodeImage *codeImage,int *length,int lineNumber) {
    /*The first word (which describes the command)*/
    unsigned short binary = 0;
    int register_number1;
    int register_number2;
    char label[MAX_LABEL_SIZE];
    char *temp;
    int lable_length;
    binary |= (opcode & 0xF) << 6;
    if (srcMethod != -1) binary |= (srcMethod & 0x3) << 4;
    if (dstMethod != -1) binary |= (dstMethod & 0x3) << 2;
    add_code_word(codeImage,ic++,binary,NULL);
    if (srcMethod==DIRECTREGISTER && dstMethod==DIRECTREGISTER) {
        register_number1 = atoi(srcOperand + 1);
        register_number2 = atoi(dstOperand + 1);
        if (check_length(length)==success) {
            add_code_word(codeImage,ic++,registersToBinary(register_number1,register_number2),NULL);
            (*length)++;
            return;
        }
        else {
            return;
        }
    }
    else {
        if (check_length(length)==fail) {
            return;
        }
        if (srcMethod==IMMEDIATE) {
            add_code_word(codeImage, ic++, immediateToBinary(atoi(srcOperand + 1)), NULL);
            (*length)++;
        }
        else  if (srcMethod == DIRECT) {
            add_code_word(codeImage,ic++,0,srcOperand);
            (*length)++;
        }
        else if (srcMethod == MATRIXACCESS) {
            temp = strchr(srcOperand,'[');
            lable_length = temp - srcOperand;
            strncpy(label, srcOperand, lable_length);
            label[lable_length] = '\0';
            if (is_valid_label_name(label,lineNumber)&&label[lable_length-1]!= ' ' && label[lable_length-1]!='\t') {
                add_code_word(codeImage,ic++,0,label); /*The ERA will be determined on the second pass.*/
                (*length)++;
                temp++;
                register_number1 = numberOfRegister(temp);
                temp = strchr(temp,']');
                temp = temp+2;
                register_number2 = numberOfRegister(temp);
                if (check_length(length)==success) {
                    add_code_word(codeImage,ic++,registersToBinary(register_number1,register_number2),NULL);
                    (*length)++;
                }
                else {
                    return;
                }
            }
            else {
                printf("Invalid lable name in line %d\n", lineNumber);
                has_error = 1;
            }
        }
        else if (srcMethod==DIRECTREGISTER) {
            register_number1 = atoi(srcOperand + 1);
            add_code_word(codeImage,ic++,registersToBinary(register_number1,-1),NULL);
            (*length)++;
        }
        if (check_length(length)==fail) {
            return;
        }
        if (dstMethod==IMMEDIATE) {
            add_code_word(codeImage, ic++, immediateToBinary(atoi(dstOperand + 1)), NULL);
            (*length)++;
        }
        else if (dstMethod == DIRECT) {
            add_code_word(codeImage,ic++,0,dstOperand);/*The ERA will be determined on the second pass.*/
            (*length)++;
        }
        else  if (dstMethod == MATRIXACCESS) {
            temp = strchr(dstOperand,'[');
            lable_length = temp - dstOperand;
            strncpy(label, dstOperand, lable_length);
            label[lable_length] = '\0';
            if (label[lable_length-1]!= ' ' && label[lable_length-1]!='\t' && is_valid_label_name(label,lineNumber)) {
                add_code_word(codeImage,ic++,0,label); /*The ERA will be determined on the second pass.*/
                (*length)++;
                temp++;
                register_number1 = numberOfRegister(temp);
                temp = strchr(temp,']');
                temp = temp+2;
                register_number2 = numberOfRegister(temp);
                if (check_length(length)==success) {
                    add_code_word(codeImage,ic++,registersToBinary(register_number1,register_number2),NULL);
                    (*length)++;
                }
                else {
                    return;
                }
            }
            else {
                printf("Invalid lable name in line %d\n", lineNumber);
                has_error = 1;
            }
        }
        else if (dstMethod==DIRECTREGISTER) {
            register_number2 = atoi(dstOperand + 1);
            add_code_word(codeImage,ic++,registersToBinary(-1,register_number2),NULL);
            (*length)++;
        }
    }
}

/*Function that get immediate value(number) and make him to binary*/
unsigned short immediateToBinary(int value) {
    /*Conversion to eight bits*/
    unsigned char eightBit = (unsigned char)(value & 0xFF);

    /*Input to bits 9-2 (this is to the left by 2)*/
    unsigned short result = ((unsigned short)eightBit) << 2;

    return result;
}

/*Function that get to registers and make them to binary*/
unsigned short registersToBinary(int register_number1,int register_number2) {
    unsigned short binary = 0;
    if (register_number1 != -1) {
        binary |= (register_number1 & 0xF) << 6;
    }
    if (register_number2 != -1) {
        binary |= (register_number2 & 0xF) << 2;
    }
    return binary;
}

/*Function that return the number of register in the string [ri]*/
int numberOfRegister(char *str) {
    int reg;
    while (isspace(*str)) str++;
    if (*str == 'r' && isdigit(str[1])) {
        reg = str[1] - '0';
        if (reg >= 0 && reg <= 7) {
            return reg;
        }
    }
    printf("Invalid register format in matrix operand: %s\n", str); /*We will never get here.*/
    return -1;
}

/*A function that returns the addressing method*/
int get_addressing_method(char *operand) {
    if (operand[0] == '#') { /* Immediate */
        return IMMEDIATE;
    }
    else if (strchr(operand, '[') != NULL && strchr(operand, ']') != NULL) { /*MATRIXACCESS*/
        return MATRIXACCESS;
    }
    else if (findRegister(operand)) { /* Direct Register */
        return DIRECTREGISTER;
    }
    else { /* Direct */
        return DIRECT;
    }
}


/*Function for add value from .data to dataImage*/
int add_data(int value,DataImage *dataImage,int *length ,int lineNumber) {
    unsigned short binary_value;
    if (check_length(length)==fail) {
        return fail;
    }

    if (value < -512 || value > 511) {
        printf("Value %d is out of 10-bit signed range (-512 to 511) in line %d.\n", value,lineNumber);
        has_error=1;
        return fail;
    }

    binary_value = (((unsigned int)value) & 0x3FF);

    add_data_word(dataImage, dc, binary_value);
    dc++;
    (*length)++;
    return success; /*Passed successfully*/
}

/*Function for add string from .string to dataImage*/
int add_str(char *str,DataImage *dataImage,int *length,int lineNumber) {
    while (*str) {
        if (add_data((int)(*str),dataImage,length,lineNumber)==fail) {
            return fail;
        }
        str++;
    }
    add_data(0,dataImage,length,lineNumber); /* Add null terminator */
    return success;
}
/*A function that takes the matrix and the values from the first brackets and inserts the values into the data image and zeros if not enough numbers were entered.*/
int add_mat(char *line, DataImage *dataImage,int *length, int lineNumber) {
    int rows = 0, cols = 0, counter = 0;
    char *endptr, *p = line;
    int value;
    while (isspace(*p)) p++;
    p++; /* *p was on [ ,now he is inside the []*/
    while (isspace(*p)) p++;
    rows = strtol(p, &endptr, 10);
    p = endptr;
    while (isspace(*p)) p++;
    if (*p == ']') p++; /* mow * p on the second [ */
    p++;
    while (isspace(*p)) p++;
    p++;
    while (isspace(*p)) p++;
    cols = strtol(p, &endptr, 10);
    p = endptr;
    while (isspace(*p)) p++;
    if (*p == ']') p++;
    /* Reading the values of the matrix*/
    while (*p != '\0') {
        while (isspace(*p)) p++;
        if (*p == '\0') break;
        value = strtol(p, &endptr, 10);
        if (add_data(value,dataImage,length, lineNumber)==fail) {
            return fail;
        }
        counter++;
        p = endptr;
        while (isspace(*p)) p++;
        if (*p == ',') p++;
    }
    /*Zero padding if values are missing */
    while (counter < rows * cols) {
        if (add_data(0,dataImage,length, lineNumber)==fail) {
            return fail;
        }
        counter++;
    }
    return success;
}



/*Function that get the line and the instruction type and handel her*/
void handle_instruction(char *line, InstructionType instruction,SymbolTable *symbolTable,CodeImage *codeImage, DataImage *dataImage, int *length,int lineNumber,char *lableName) {
    if (instruction == DATA_INSTRUCTION || instruction == STRING_INSTRUCTION || instruction == MAT_INSTRUCTION) {
        addSymbole(symbolTable, lableName, dc, DATA,&has_error,lineNumber); /* Always DATA for these */
    } else if (instruction == CODE_INSTRUCTION) {
        addSymbole(symbolTable, lableName, ic, CODE,&has_error,lineNumber);
    }

    switch (instruction) {
        case DATA_INSTRUCTION:
            handel_data_instruction(line,dataImage,length,lineNumber);
            break;
        case STRING_INSTRUCTION:
            handel_string_instruction(line,dataImage,length,lineNumber);
            break;
        case MAT_INSTRUCTION:
            handel_mat_instruction(line,dataImage,length,lineNumber);
            break;
        case EXTERN_INSTRUCTION:
            break;
        case ENTRY_INSTRUCTION: /*In the first pass we are skipping on entry*/
            break;
        case CODE_INSTRUCTION:
            handle_code_instruction(line,codeImage,length,lineNumber);
            break;
        default:
            printf("Line %d: Unknown instruction type\n", lineNumber);
            break;
    }
}

int check_length(int *length) {
    if (*length >= SIZE) {
        printf("to much ×¦emory words in the code\n");
        has_error = 1;
        return fail;
    }
    return success;
}

void addIcf(SymbolTable *symbolTable) {
    Symbol *temp =  symbolTable->head;
    while (temp!=NULL) {
        if (temp->type == DATA) {
            temp->address = temp->address+ic;
        }
        temp = temp->next;
    }
}


void first_pass(FILE *source, char* sourceName) {
    int length=0; /*Length of code and data image */
    CodeImage codeImage = {NULL};
    DataImage dataImage = {NULL};
    SymbolTable symbolTable = {NULL};
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    char *colon;
    int label_length;
    char label_name[MAX_LABEL_SIZE];
    char *after_label;
    InstructionType type;
    
    ic = IC;
    dc = DC;
    has_error = 0;

    while (fgets(line, MAX_LINE_LENGTH, source)) {
        if (check_length(&length)==fail) {
            break;
        }
        lineNumber++;
        line[strcspn(line, "\n")] = '\0'; /*delete /n */
        if (is_empty_or_comment(line)) {
            continue;
        }
        else {
            trim_white_space(line);
            if (is_label_definition(line)) { /*we check if the line is definition of lable*/
                colon = strchr(line, ':'); /*in colon We have a pointer to the end of the label name*/
                label_length = colon - line;
                if (label_length >= MAX_LABEL_SIZE) {
                    printf("Line %d: Label name too long (max %d characters).\n", lineNumber, MAX_LABEL_SIZE - 1);
                    has_error = 1;
                    continue;
                }
                else {
                    strncpy(label_name, line, label_length);
                    label_name[label_length] = '\0';
                    if (!is_valid_label_name(label_name,lineNumber)){ /*Checking whether the label name is valid*/
                        printf("Line %d: Invalid label name '%s'\n", lineNumber, label_name);
                        continue;
                    }
                    after_label = colon + 1; /*The function after the label name*/
                    trim_white_space(after_label);
                    if (isCommandLineValid(after_label, lineNumber)) { /*check if the function in the lable is legally*/
                        if (has_error==0) {
                            handle_instruction(after_label ,get_instruction_type(after_label),&symbolTable, &codeImage,&dataImage,&length,lineNumber,label_name);
                        }
                        else {
                            continue;
                        }
                    }
		    else{
			has_error = 1;
			continue;
		    }
                }

            }
            else if (isCommandLineValid(line, lineNumber)) {/*check if the functionis legally*/
                if (has_error==0) {
                    type = get_instruction_type(line);
                    switch (type) {
        		case DATA_INSTRUCTION:
            		    handel_data_instruction(line,&dataImage,&length,lineNumber);
            		    break;
        		case STRING_INSTRUCTION:
            		    handel_string_instruction(line,&dataImage,&length,lineNumber);
           		    break;
    			case MAT_INSTRUCTION:
    			    handel_mat_instruction(line,&dataImage,&length,lineNumber);
      			    break;
        		case EXTERN_INSTRUCTION:
            		    handel_extern_instruction(line,&symbolTable,lineNumber);
        		case ENTRY_INSTRUCTION: /*In the first pass we are skipping on entry*/
            		    break;
        		case CODE_INSTRUCTION:
            		     handle_code_instruction(line,&codeImage,&length,lineNumber);
            		    break;
        		default:
            		printf("Line %d: Unknown instruction type\n", lineNumber);
            		    break;
    		   }
                }
                else {
                    continue;
                }

            }
	    else{
		has_error = 1;
		continue;
	    }

        }
    }

    addIcf(&symbolTable);
    rewind(source);
    second_pass(source,&codeImage,&dataImage,&symbolTable,&length,ic,dc,&has_error, sourceName);
}
