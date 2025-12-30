#include <stdio.h>

FILE* preProcessor(char* sourceName);
void first_pass(FILE* preProcessedFile, char* sourceName);

/*This function runs the assembler on all assembly files without the ending .as main gets*/
int main(int argc ,char *argv[] ) {
    int i = 1;
    FILE* preProcessedFile;
    /*A while loop to start the assembler on all files*/
    while(i<argc) {
	printf("\nAssembler working on %s\n\n", argv[i]);
        preProcessedFile = preProcessor(argv[i]);
        /*If preprocessor failed continue to next file*/
        if(preProcessedFile == NULL) {
            i++;
            continue;
        }
        first_pass(preProcessedFile, argv[i]); /*Call the first pass function*/
        i++;
	fclose(preProcessedFile); /*Close the preprocessed file*/

    }
    /*Print that the assembler is done working*/
    printf("\n\nAssembler done working on all files\n\n");
    return 0;
}
