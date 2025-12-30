#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "preProcessor.h"
#include "commands.h"


/* Check if operands are correctly separated with commas */
int areOperandsSplitWithCommas(char* line, int lineNumber) {
    char* lineCopy;
    int isLastSpace = FALSE; /* Flag to track last character being space */
    int isLastComma = FALSE; /* Flag to track last character being comma */
    char* ptr; /* Pointer to check the line */


    lineCopy = duplicateString(line); /* Duplicate input line */
    if (lineCopy == NULL) {
        return FALSE;
    }
    ptr = lineCopy;
    strtok(ptr, " \t"); /* Skip the first part of the line */
    ptr = strtok(NULL, ""); /* Get the rest of the line */



    /* No operands */
    if (ptr == NULL) {
        free(lineCopy);
        return TRUE;
    }
    /*Get to the first charachter*/
    while (*ptr != '\0' && (*ptr == ' ' || *ptr == '\t')) {
        ptr++;
    }
    /* Check character-by-character to check comma separation */
    while(*ptr != '\n' && *ptr != '\0') {
        if (*ptr == ' ' || *ptr == '\t') {
            isLastSpace = TRUE; /* Mark space found */
        }
        else if (*ptr == ',') {
            isLastComma = TRUE; /* Mark comma found */
        }
        else {
            /* If a space is found between operands without a comma, error */
            if (isLastSpace && !isLastComma) {
                printf("ERROR: in line %d there is no comma between the values on .am file \n", lineNumber);
                free(lineCopy);
                return FALSE;
            }
            isLastComma = FALSE;
            isLastSpace = FALSE;
        }
        ptr++;
    }
    free(lineCopy);
    return TRUE;
}


/* Check the line for proper comma placement */
int checkLineCommas(char* line, int lineNumber) {
    char* lineCopy;
    char* firstPart;
    char* secondPart;
    int isLastComma = FALSE; /* Flag for detecting two commas in a row*/
    int i;
    int didError = FALSE; /* Flag if operand check failed */


    lineCopy = duplicateString(line); /* Duplicate input line */
    if (lineCopy == NULL) {
        return FALSE;
    }
    firstPart = strtok(lineCopy, " \t"); /* Extract first part */
    secondPart = strtok(NULL, ""); /* Extract rest of the line */


    /* Check if operands are properly comma separated */
    if (!areOperandsSplitWithCommas(line, lineNumber)) {
        didError = TRUE;
    }

    /* If there is no operation, it's a valid line */
    if(firstPart == NULL) {
        free(lineCopy);
        return TRUE;
    }

    /* Check for commas in the first part of the line*/
    for(i = 0;firstPart[i] != '\0'; i++) {
        if (firstPart[i] == ',') {
            printf("ERROR: in line %d there is a comma in the wrong place on .am file\n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
    }

    /* If there are no operands, return true
     */
    if(secondPart == NULL) {
        free(lineCopy);
        return TRUE;
    }

    /* Check if operand part starts with a comma (not allowed) */
    i = 0;
    while (secondPart[i]== ' ' || secondPart[i] == '\t') {
        i++;
    }
    if (secondPart[i]==',') {
        printf("ERROR: in line %d there is a comma in the wrong place on .am file\n", lineNumber);
        free(lineCopy);
        return FALSE;
    }

    /* Loop through operand part to detect comma issues */
    i = 0;
    while(secondPart[i]!='\n' && secondPart[i]!= '\0') {
        if(secondPart[i]==',') {
            if (isLastComma) {
                printf("ERROR: in line %d there are two commas in a row on .am file\n", lineNumber);
                free(lineCopy);
                return FALSE;
            }
            else {
                isLastComma = TRUE;
            }
        }
        else if (secondPart[i]!=' ' && secondPart[i] != '\t'){
            isLastComma = FALSE; /* Reset flag when a non-space non-comma char appears */
        }
        i++;
    }

    /* If line ends with comma, it's an error */
    if (isLastComma) {
        free(lineCopy);
        printf("ERROR: in line %d there is an unneeded comma on .am file\n", lineNumber);
        return FALSE;
    }

    /* If operand check failed earlier, return false */
    if (didError) {
        free(lineCopy);
        return FALSE;
    }

    free(lineCopy);
    return TRUE;
}
/*Count the amount of operands*/
int countOperands(char* lineOperandPart) {
    char* lineCopy;/*Line copy*/
    char* c;/*A pointer to travel the operand part with*/
    int operandCount;/*Operand counter*/
    /*Return 0 if no operands*/
    if (lineOperandPart == NULL) {
        return 0;
    }
    operandCount = 1;/*Set counter to one since there is at least one currently*/
    lineCopy = duplicateString(lineOperandPart);

    if (lineCopy == NULL) {
        return -1;
    }
    c = lineCopy;/*Set the pointer*/
    /*Count the operands based on the number of commas*/
    while (*c != '\0') {
        if (*c == ',') {
            operandCount++;
        }
        c++;
    }
    free(lineCopy);
    return operandCount;

}



/*Check if matrix operand is well written*/
int checkMatrixOperand(char* operand, int lineNumber) {
    char* c = operand;/*Pointer to travel the operand string with*/
    /*Check if first character is a digit (illegal)*/
    if(*c >= '0' && *c <='9') {
        printf("in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    while (*c == ' ' || *c == '\t') {
        c++;
    }

    if (*c == '[') {
        printf("in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    /*Get to the first [ while checking the mat name validity*/
    while (*c!='[') {
        if (!((*c>='0' && *c<='9') || *c == '_' || (*c>='a' && *c<='z') || (*c>='A' && *c<='Z'))) {
            printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
            return FALSE;
        }
        c++;
    }
    c++;
    /*There has to be a register inside the []*/
    if (*c != 'r') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    if (*c != '0' && *c != '1' && *c != '2' && *c != '3' && *c != '4' && *c != '5' && *c != '6' && *c != '7') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    if (*c != ']') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    if (*c != '[') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    /*There has to be a register inside the []*/
    if (*c != 'r') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    if (*c != '0' && *c != '1' && *c != '2' && *c != '3' && *c != '4' && *c != '5' && *c != '6' && *c != '7') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;
    if (*c != ']') {
        printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    c++;

    /*Check for extra characters*/
    while (*c != '\0') {
        if (*c != ' ' && *c != '\t') {
            printf("in line %d operand is not valid on .am file \n", lineNumber);
            return FALSE;
        }
        c++;
    }

    return TRUE;/*Return true*/


}


/*Check if immediate operand is well written*/
int checkImmediateOperand(char* operand, int lineNumber) {
    char* c = operand;/*Pointer to travel the operand string with*/
    c++;
    if (*c == '\0') {
        printf("in line %d operand is not valid on .am file \n", lineNumber);
        return FALSE;
    }
    else if (*c == '-' || *c == '+') {
        c++;
    }
    /*Making sure that thereare only numbers after the #*/
    while (*c != '\0' && *c != ' ' && *c != '\t') {
        if (!(*c>='0' && *c<='9')) {
            printf("in line %d operand is not valid on .am file \n", lineNumber);
            return FALSE;
        }
        c++;
    }
    return TRUE;

}

/*Check if direct operand is well written*/
int checkDirectOperand(char* operand, int lineNumber) {
    char* c = operand;/*Pointer to travel the operand string with*/
    /*First character cant be a digit*/
    if (operand[0]>='0' && operand[0]<='9') {
        printf("ERROR: in line %d operand not valid on .am file\n", lineNumber);
        return FALSE;
    }
    /*Check that the label is well written, only with lower cases letters and digits*/
    while(*c!='\0') {
        if (!((*c>='0' && *c<='9') || *c == '_' || (*c>='a' && *c<='z') || (*c>='A' && *c<='Z'))) {
            printf("ERROR: in line %d operand is not valid on .am file \n", lineNumber);
            return FALSE;
        }
        c++;
    }
    return TRUE;

}



/*Find what is the kind of the source operand in a function that requires one*/
int findSrcOperandKind(char* lineOperandPart, int lineNumber) {
    char* lineCopy; /* Make a copy of the operand string */
    char* firstOperand;     /* Get the first operand */
    char* c;
    int i;
    char* registers[8] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"};/*Registers*/

    lineCopy = duplicateString(lineOperandPart); /* Make a copy of the operand string */
    if (lineCopy == NULL) {
        return -1;
    }
    firstOperand = strtok(lineCopy, " ,\t");     /* Get the first operand */
    c = firstOperand;

    if (firstOperand[0] == '#') { /* Check if it's an immediate */
        if (!checkImmediateOperand(firstOperand, lineNumber)) {
            free(lineCopy);
            return -1;
        }
        free(lineCopy);
        return 0;
    }

    while (*c != '\0') {
        if (*c == '[') { /* Check if it's a matrix operand */
            if (!checkMatrixOperand(firstOperand, lineNumber)) {
                free(lineCopy);
                return -1;
            }
            free(lineCopy);
            return 2;
        }
        c++;
    }

    for (i = 0; i < 8; i++) {
        if (strcmp(firstOperand, registers[i]) == 0) { /* Check if it's a register */
            free(lineCopy);
            return 3;
        }
    }
    if (!checkDirectOperand(firstOperand, lineNumber)) {
        free(lineCopy);
        return -1;
    }
    free(lineCopy);
    return 1; /*direct*/
}







/*Find what is the kind of the destanation operand in a function that requires one*/
int findDstOperandKind(char* lineOperandPart, int lineNumber) {
    char* lineCopy;
    char* operand;
    char* c;
    char* firstOperand;
    int i;
    char* registers[8] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"};/*Registers*/

    lineCopy = duplicateString(lineOperandPart); /* Copy operand part */
    if (lineCopy == NULL) {
        return -1;
    }
    firstOperand = strtok(lineCopy, " ,\t");     /* Get first operand */

    operand = strtok(NULL, " ,\t");                    /* Try to get second operand */

    if (operand == NULL) {
        operand = firstOperand; /* If no second, use first */
    }

    c = operand;
    

    if (operand[0] == '#') { /* Immediate*/
        if (!checkImmediateOperand(operand, lineNumber)) {
            free(lineCopy);
            return -1;
        }
        free(lineCopy);
        return 0;
    }

    while (*c != '\0') {
        if (*c == '[') { /* Matrix operand */
            if (!checkMatrixOperand(operand, lineNumber)) {
                free(lineCopy);
                return -1;
            }
            free(lineCopy);
            return 2;
        }
        c++;
    }

    for (i = 0; i < 8; i++) {
        if (strcmp(operand, registers[i]) == 0) { /* Register check */
            free(lineCopy);
            return 3;
        }
    }
    if (!checkDirectOperand(operand, lineNumber)) {
        free(lineCopy);
        return -1;
    }
    free(lineCopy);
    return 1; /* Direct */
}

/*Check if .data line is valid*/
int checkdataLine(char* operandPart, char* line, int lineNumber) {
    char* operandPartCopy;
    char* c;
    int canBeSign = TRUE;

    if (operandPart == NULL) {
        printf("ERROR: no values given in line %d on .am file \n", lineNumber);
        return FALSE;
    }


    operandPartCopy = duplicateString(operandPart);
    if (operandPartCopy == NULL) {
        return FALSE;
    }
    c = operandPartCopy;

    while (*c == ' ' || *c == '\t') {
        c++;
    }

    if (*c == '\0') {
        printf("ERROR: no values given in line %d on .am file \n", lineNumber);
        free(operandPartCopy);
        return FALSE;
    }

    if (!checkLineCommas(line, lineNumber)) { /* Check if commas are valid */
        free(operandPartCopy);
        return FALSE;
    }

    while (*c != '\0') {
        if (*c == '-' || *c == '+') {
            if (!canBeSign || !(*(c + 1) >= '0' && *(c + 1) <= '9')) { /* Check for validation of signs */
                printf("ERROR: one of the operands is not valid for .data in line %d on .am file \n", lineNumber);
                free(operandPartCopy);
                return FALSE;
            }
            canBeSign = FALSE;
        }
        else if (*c == ',') {
            canBeSign = TRUE;
        }
        /* Check for invalid characters */
        else if (!( *c == ',' || *c == ' ' || *c == '\t' || *c == '\n' || (*c >= '0' && *c <= '9') )) {
            printf("ERROR: one of the operands is not valid for .data in line %d on .am file \n", lineNumber);
            free(operandPartCopy);
            return FALSE;
        }
        c++;
    }

    free(operandPartCopy);
    return TRUE;
}
/*Check if the .string line is valid*/
int checkStringLine(char* operandPart, int lineNumber) {
    char* operandPartCopy;
    char* c;

    if (operandPart == NULL) {
        printf("ERROR: no string given in line %d on .am file \n", lineNumber);
        return FALSE;
    }

    operandPartCopy = duplicateString(operandPart);
    if (operandPartCopy == NULL) {
        return FALSE;
    }
    c = operandPartCopy;


    while (*c != '\0' && (c[0] == ' ' || c[0] == '\t' || c[0] == '\n')) {
        c++;
    }
    /*Check if there was a string parameter*/
    if (*c == '\0') {
        printf("ERROR: no string added for .string in line %d on .am file \n", lineNumber);
        free(operandPartCopy);
        return FALSE;
    }
    /*Check if the string is well structured*/
    if (*c != '\"' ) {
        printf("ERROR: string is not valid in line %d on .am file \n", lineNumber);
        free(operandPartCopy);
        return FALSE;
    }
    c++;
    while (*c != '\"' ) {
        if (*c == '\0') {
            printf("ERROR: string is not valid in line %d on .am file \n", lineNumber);
            free(operandPartCopy);
            return FALSE;
        }
        c++;
    }
    c++;
    if (strtok(c, " \t\n") != NULL) {
        printf("ERROR: there are excessive charachters after the string in .string in line  %d on .am file \n", lineNumber);
        free(operandPartCopy);
        return FALSE;
    }

    free(operandPartCopy);
    return TRUE;


}
/*Check if the .mat line is valid*/
int checkMatLine(char* line, int lineNumber) {
    char* lineCopy = duplicateString(line);
    char* oldLine = lineCopy;
    int canBeSign = TRUE;
    int didFindNumber =- FALSE;
    char* c = lineCopy;
    /*For finding the matrix holding capacity*/
    int rows = 0;
    int cols = 0;
    char* cPtr;
    int totalOperands;

    char* operandPart;

    if (lineCopy == NULL) {
        return FALSE;
    }

    /*Check if the matrix is well structured*/
    c+=4;
    if (!(*c == ' ' || *c == '\t')) {
        printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
        free(lineCopy);
        return FALSE;
    }
    while (*c == ' ' || *c == '\t') {
        c++;
    }


    /*Get to the first [*/
    while (*c != '[') {
        if (*c == '\0' || (*c != ' ' && *c != '\t')) {
            printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        c++;
    }
    c++;
    while (*c == ' ' || *c == '\t') {
        c++;
    }
    /*For calculating the values maximum legal amount*/
    if (*c>='0' && *c<='9') {
        rows*=10;
        rows += (*c-'0');
    }
    else {
        printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
        free(lineCopy);
        return FALSE;
    }
    c++;
    /* Get to the first ]*/
    while (*c != ']') {
        if (*c == '\0') {
            printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        if (*c>='0' && *c<='9') {
            if (didFindNumber) {
                printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
                free(lineCopy);
                return FALSE;
            }
            rows*=10;
            rows += (*c-'0');

        }
        else if (*c == ' ' || *c == '\t') {
            didFindNumber = TRUE;
        }
        else {
            printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        c++;
    }
    didFindNumber = FALSE;;
    c++;
    /* There has to be a ] after the [*/
    if (*c != '[') {
        printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
        free(lineCopy);
        return FALSE;
    }

    c++;

    while (*c == ' ' || *c == '\t') {
        c++;
    }


    if (*c>='0' && *c<='9') {
        cols*=10;
        cols += (*c-'0');
    }
    else {
        printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
        free(lineCopy);
        return FALSE;
    }
    c++;
    /*Get to the ] while checking the mat validation*/
    while (*c != ']') {
        if (*c == '\0') {
            printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        if (*c>='0' && *c<='9') {
            if (didFindNumber) {
                printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
                free(lineCopy);
                return FALSE;
            }
            cols*=10;
            cols += (*c-'0');
        }
        else if (*c == ' ' || *c == '\t') {
            didFindNumber = TRUE;
        }
        else {
            printf("ERROR: matrix declaration is invalid for .mat in line %d on .am file \n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        c++;
    }
    c++;
    totalOperands = rows*cols;/*Calculate the total amount of operands*/

    /*Check the commas and count them, if count is bigger, error*/

    operandPart = c;
    lineCopy = duplicateString(line);
    cPtr = lineCopy;
    while (*cPtr != ']') {
        cPtr++;
    }
    cPtr++;
    while (*cPtr != ']') {
        cPtr++;
    }
    if (!checkLineCommas(cPtr, lineNumber)) {
        free(oldLine);
        free(lineCopy);
        return FALSE;
    }

    /*Check if more values were given then what the matrix can hold*/
    if (countOperands(operandPart) > totalOperands) {
        printf("ERROR: the amount of values given are more then the matrix is capable of holding for .mat in line %d on .am file \n", lineNumber);
        free(oldLine);
        free(lineCopy);
        return FALSE;
    }
    while (*c != '\0') {
        if (*c == '-' || *c == '+'){
            if (!canBeSign || !(*(c+1) >= '0' && *(c+1) <= '9')) {
                printf("ERROR: one of the values given to the matrix is not valid in line %d on .am file \n", lineNumber);
                free(oldLine);
                free(lineCopy);
                return FALSE;
            }
            canBeSign = FALSE;
        }
        else if (*c == ',') {
            canBeSign = TRUE;
        }

        if (*c != ',' && *c != '-' && *c != '+' && *c != ' ' && *c != '\t' && !(*c >= '0' && *c <= '9')) {
            printf("ERROR: one of the values given to the matrix is not valid in line %d on .am file \n", lineNumber);
            free(oldLine);
            free(lineCopy);
            return FALSE;
        }
        c++;
    }
    free(oldLine);
    free(lineCopy);
    return TRUE;



}





/*Check if the .entry or .extern line is valid*/
int checkEntryAndExternLine(char* parameterPart,int lineNumber) {
    char* parameterPartCopy;
    char* c;
    char* checkEnd;
    int dstOperandKind;

    if (parameterPart == NULL) {
        printf("ERROR: no label given in line %d on .am file \n", lineNumber);
        return FALSE;
    }
    parameterPartCopy = duplicateString(parameterPart);
    if (parameterPartCopy == NULL) {
        return FALSE;
    }
    c = parameterPartCopy;
    while (*c == ' ' || *c == '\t') {
        c++;
    }
    if (*c == '\0') {
        printf("ERROR: no label given in line %d on .am file \n", lineNumber);
        free(parameterPartCopy);
        return FALSE;
    }

    strtok(parameterPartCopy, " \t");
    checkEnd = strtok(NULL, "");
    dstOperandKind = findDstOperandKind(parameterPart, lineNumber);
    /*Check if there are extra characters/values given*/
    if (checkEnd != NULL) {
        printf("ERROR: there are excessive charachters after the given parameter in line %d on .am file \n", lineNumber);
        free(parameterPartCopy);
        return FALSE;
    }
    /*Check if the value kind is indeed a valid label*/
    if (dstOperandKind == -1) {
        free(parameterPartCopy);
        return FALSE;
    }
    if(dstOperandKind != 1) {
        printf("ERROR: wrong kind of parameter given in line  %d on .am file \n", lineNumber);
        free(parameterPartCopy);
        return FALSE;
    }
    /*Check that there are no commas*/
    free(parameterPartCopy);
    parameterPartCopy = duplicateString(parameterPart);
    c = parameterPartCopy;
    while (*c != '\0') {
        if (*c == ',') {
            printf("ERROR: in line %d there is a comma in the wrong place on .am file\n", lineNumber);
            free(parameterPartCopy);
            return FALSE;
        }
        c++;
    }
    free(parameterPartCopy);
    return TRUE;

}

int isCommandLineValid(char* line, int lineNumber) {
    int i;/*For indexes*/
    char* lineCopy;
    char* firstWord;
    char* secondPart;
    int operandsGiven;
    int numOfOperands;/*Number of operands*/
    int* legalSrcMethods;/*Array of legal source methods*/
    int* legalDstMethods;/*Array of legal destination methods*/
    int didFindOperation = FALSE;/*Flag for if found first word as an operation*/
    int srcOperandKind;/*Source operand kind*/
    int dstOperandKind;/*Destination operand kind*/
    char* c;/*A char pointer to travel the line with*/

    lineCopy = duplicateString(line);/*Copy the line*/
    if (lineCopy == NULL) {
        return FALSE;
    }
    firstWord = strtok(lineCopy, " \t"); /* Get the command name */
    if (firstWord==NULL) {
        printf("ERROR: in line %d there is an emty line after the label .am file\n", lineNumber);
        free(lineCopy);
        return FALSE;
    }
    c = firstWord;
    secondPart = strtok(NULL, "");/*Get the rest*/



    while (*c != '\0') {
        if (*c == ',') { /* Check for unneeded comma */
            printf("ERROR: in line %d there is a comma in the wrong place, it is not placed in between values on .am file\n", lineNumber);
            free(lineCopy);
            return FALSE;
        }
        c++;
    }

    /*Look if it is an operation line*/
    for (i = 0; i <= 15; i++) {
        if (strcmp(firstWord, commands[i].name) == 0) { /* Look for command */
            didFindOperation = TRUE;
            numOfOperands = commands[i].num_operands;
            legalSrcMethods = commands[i].legal_src_methods;
            legalDstMethods = commands[i].legal_dst_methods;
            break;
        }
    }
    /*If found it is an operation line*/
    if (didFindOperation) {
        /*Check if commas are well organaized*/
        if (!checkLineCommas(line, lineNumber)) { /* Comma check again */
            free(lineCopy);
            return FALSE;
        }


        /*Chek if the number of operands recived is valid for the operation */
        operandsGiven = countOperands(secondPart);
        if (operandsGiven == -1) {
            free(lineCopy);
            return FALSE;
        }
        if (numOfOperands != operandsGiven) { /* Operand count mismatch */
            printf("ERROR: number of operands does not match number of operands required for %s in line %d on .am file \n", firstWord, lineNumber);
            free(lineCopy);
            return FALSE;
        }
        /*Check source operand*/
        if (numOfOperands == 2) {
            srcOperandKind = findSrcOperandKind(secondPart, lineNumber);
            if (srcOperandKind == -1) {
                free(lineCopy);
                return FALSE;
            }
            if (legalSrcMethods[srcOperandKind] != 1) { /* Invalid source type */
                printf("ERROR: the type of the source operand is not valid for %s in line %d on .am file \n", firstWord, lineNumber);
                free(lineCopy);
                return FALSE;
            }
        }
        /*Check destination operand*/
        if (numOfOperands > 0) {
            dstOperandKind = findDstOperandKind(secondPart, lineNumber);
            if (dstOperandKind == -1) {
                free(lineCopy);
                return FALSE;
            }
            if (legalDstMethods[dstOperandKind] != 1) { /* Invalid dest type */
                printf("ERROR: the type of the destination opernad is not valid for %s in line %d on .am file \n", firstWord, lineNumber);
                free(lineCopy);
                return FALSE;
            }
        }
    }
    /*Check .data*/
    else if (strcmp(firstWord, ".data") == 0) {
        if (!checkdataLine(secondPart, line, lineNumber)) { /* Validate .data line */
            free(lineCopy);
            return FALSE;
        }
    }
    /*Check .string*/
    else if (strcmp(firstWord, ".string") == 0) {
        if (!checkStringLine(secondPart, lineNumber)) { /* Validate .data line */
            free(lineCopy);
            return FALSE;
        }
    }
    /*Check .entry and .extern*/
    else if (strcmp(firstWord, ".entry") == 0 || strcmp(firstWord, ".extern") == 0) {
        if (!checkEntryAndExternLine(secondPart, lineNumber)) { /* Validate .data line */
            free(lineCopy);
            return FALSE;
        }
    }
    /*Check .mat*/
    else if (firstWord[0] == '.' && firstWord[1] == 'm' && firstWord[2] == 'a' && firstWord[3] == 't') {
        if (!checkMatLine(line, lineNumber)) { /* Validate .data line */
            free(lineCopy);
            return FALSE;
        }
    }
    /*Did not recognize any legal operation or command*/
    else {
        printf("ERROR: non existing command in line %d on .am file \n", lineNumber);
        free(lineCopy);
        return FALSE;
    }
    free(lineCopy);
    return TRUE;/*Return true if did not face any error*/
}
