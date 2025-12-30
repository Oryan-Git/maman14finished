/*****************************Settings for the instruction table***********************************/

/*A structure that stores the details of each of the 16 operations:
 * her name, opcode,how much operand she has
 * legal_src_methods :What are the source operand addressing methods
 * legal_dst_methods:What are the destination operand addressing methods
 * In the array swe have {Immediate, Direct, Matrix Access, Direct Register} Each cell will have a 0 if the method does not exist and a 1 if it does.
 */
#define ADDRESSING_METHODS 4
typedef struct {
    char *name;
    int opcode;
    int num_operands;
    int legal_src_methods[ADDRESSING_METHODS];
    int legal_dst_methods[ADDRESSING_METHODS];
} Command;

/*An array that will contain the data for each of the 16 commands.*/
static Command commands[] = {
    {"mov",  0, 2, {TRUE,TRUE,TRUE,TRUE}, {FALSE,TRUE,TRUE,TRUE}},
    {"cmp",  1, 2, {TRUE,TRUE,TRUE,TRUE}, {TRUE,TRUE,TRUE,TRUE}},
    {"add",  2, 2, {TRUE,TRUE,TRUE,TRUE}, {FALSE,TRUE,TRUE,TRUE}},
    {"sub",  3, 2, {TRUE,TRUE,TRUE,TRUE}, {FALSE,TRUE,TRUE,TRUE}},
    {"lea",  4, 2, {FALSE,TRUE,TRUE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"clr",  5, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"not",  6, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"inc",  7, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"dec",  8, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"jmp",  9, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"bne", 10, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"jsr", 11, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"red", 12, 1, {FALSE,FALSE,FALSE,FALSE}, {FALSE,TRUE,TRUE,TRUE}},
    {"prn", 13, 1, {FALSE,FALSE,FALSE,FALSE}, {TRUE,TRUE,TRUE,TRUE}},
    {"rts", 14, 0, {FALSE,FALSE,FALSE,FALSE}, {FALSE,FALSE,FALSE,FALSE}},
    {"stop",15, 0, {FALSE,FALSE,FALSE,FALSE}, {FALSE,FALSE,FALSE,FALSE}},
 };
