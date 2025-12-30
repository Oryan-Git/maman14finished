#ifndef ERRORSFIRSTPASS_H
#define ERRORSFIRSTPASS_H

int areOperandsSplitWithCommas(char* line, int lineNumber);
int checkLineCommas(char* line, int lineNumber);
int countOperands(char* lineOperandPart);
int checkMatrixOperand(char* operand, int lineNumber);
int checkImmediateOperand(char* operand, int lineNumber);
int checkDirectOperand(char* operand, int lineNumber);
int findSrcOperandKind(char* lineOperandPart, int lineNumber);
int findDstOperandKind(char* lineOperandPart, int lineNumber);
int checkdataLine(char* operandPart, char* line, int lineNumber);
int checkStringLine(char* operandPart, int lineNumber);
int checkMatLine(char* line, int lineNumber);
int checkEntryAndExternLine(char* parameterPart, int lineNumber);
int isCommandLineValid(char* line, int lineNumber);

#endif /*ERRORSFIRSTPASS_H*/
