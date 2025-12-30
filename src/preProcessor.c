#include "preProcessor.h"

FILE* preProcessor(char* sourceName){
	/* Function declarations for source and preprocessed file */
	FILE* source;
	FILE* preprocessed;
	/*File pointer to scan and handle the source file*/
	char* fixedLine;
	int didError = FALSE;
	int line = 0;/*Line counter*/
	char buffer[MAX_LINE_SIZE];/*Buffer for fgets*/
	macro_node* head = NULL;/*Head of macro list*/
	macro_node* usedMacro;/*Used macro found*/

	if(sourceName == NULL){
		printf("ERROR: no source file given \n");
		return NULL;
	}

	source = createSourceFile(sourceName);
	if(source == NULL){
		return NULL;
	}
	preprocessed = createPreProcessedFile(sourceName);
	if(preprocessed == NULL){
		fclose(source);
		return NULL;
	}



	while(fgets(buffer, MAX_LINE_SIZE, source)!=NULL){/*Get line until reaching EOF*/
		line++;/*Advance line counter*/
		/*Check for empty line*/
		if(isEmptyLine(buffer)){
			fputs("\n", preprocessed);
		}
		else if(!checkLineLength(buffer, line, source)){
			didError = TRUE;
			continue;
		}
		/*for situations where isMacroNameValid return false, there will still be mcroend that might cause problems*/
		else if(didmcroEndError(buffer, &didError, line)){
			continue;
		}
		/*Check for macro defining line*/
		else if(isMacroLine(buffer, &didError, line)){/*If mcro found*/
			if(isMacroNameValid(buffer, head, line, &didError)){/*Check if the nameo of the macro is valid*/
				head = addMacroToList(buffer, head, &line, source, &didError);/*Update the macro list with the new macro*/
			}

		}
		/*Check for macro using line*/
		else if((usedMacro = isExistingMacro(buffer, head)) != NULL){/*If the first word is using a macro*/
			fixedLine = handleTabsAndSpaces(usedMacro->content);
			fputs(fixedLine, preprocessed);/*Replace it with the macro's content by putting the macro's content in the preprocessed file*/
			free(fixedLine);
		}
		/*Put text to processed file*/
		else{
			fixedLine = handleTabsAndSpaces(buffer);
			fputs(fixedLine, preprocessed);/*If not a macro related line put it int the preprocessed file*/
			free(fixedLine);
		}
	}
	freeMacroList(head);/*Free the macro list memory*/

	fclose(source);/*Close source file*/
	/*If there was an error somewhere return null as a signal, to stop operating after preprocessor*/
	if(didError){
		printf("\npreprocessor failed for %s\n", sourceName);
		fclose(preprocessed);
		deletePreprocessed(sourceName);
		return NULL;
	}
	fseek(preprocessed, 0, SEEK_SET);
	return preprocessed;/*Return a pointer to the preprocessed file*/



}
int didmcroEndError(char* line, int* didError, int lineNumber){
	char* extraWord;
	char* lineCopy = duplicateString(line);/*Copy of the line*/
	char* firstWord = strtok(lineCopy, " \t\n");/*Get the first word of the line*/
	if(firstWord != NULL && strcmp(firstWord, "mcroend") == 0){/*if the first word is mcroend free the memory break from the while*/
			/*Check for extra words*/
			extraWord = strtok(NULL, " \t\n");
			if(extraWord!=NULL){
				(*didError) = TRUE;
				printf("ERROR: in line %d there are extra charachters after mcroend\n", lineNumber);
			}
			free(lineCopy);
			return TRUE;

		}
	free(lineCopy);
	return FALSE;
}
/*Check if line length is valid*/
int checkLineLength(char* line, int lineNumber, FILE* source){
	int c;/*A new char variable*/
	if(line[strlen(line)-1]!='\n'){/*Check if line is too long*/
		printf("ERROR: in line %d line length is too long, longer than 80 characters\n", lineNumber);/*Print the error*/
		while((c = fgetc(source)) != EOF && c !='\n');/*Advance the file pointer to next line*/
		return FALSE;/*Return false*/
	}
	return TRUE;/*Return true*/
}

/*Replace repetition of tabs and spaces to one space*/
char* handleTabsAndSpaces(char* line){
	int isLastBlank = FALSE;/*Flag for is the last character was a blank*/
	char c;/*Current char of the line before changes*/
	int beforeIndex = 0;/*Index of the line before changes to travel with*/
	int newIndex = 0;/*Index of the after before changes to travel with*/
	char* updated = malloc(strlen(line)+1);/*Malloc the maximum size needed*/
	if(updated == NULL){
		printf("ERROR: memory allocation failed");
		exit(1);
	}
	while ((c = line[beforeIndex]) != '\0'){
		if(c == ' ' || c == '\t'){
			if(!isLastBlank){/*If the last character was not a blank replace the current blank with one and update the flag*/
				updated[newIndex] = ' ';
				newIndex++;
				isLastBlank = TRUE;
			}
			beforeIndex++;
		}
		else{
			/*Insert the non blank charcter to the updated line and change flag to last character was not a blank*/
			isLastBlank = FALSE;
			updated[newIndex] = c;
			newIndex++;
			beforeIndex++;
		}
	}
	updated[newIndex] = '\0';/*Add null terminator*/
	updated = realloc(updated, newIndex+1);/*Realloc the actual needed size*/
	return updated;/*Return the updated line*/
}
/*Free the memory of the macro list*/
void freeMacroList(macro_node* head){
	macro_node* temp = head;/*A pointer to travel the macro list with*/
	macro_node* toFree = temp;/*The node of the macro list to free*/
	while(temp!=NULL){
		toFree = temp;/*Set the nide to free to the next node*/
		temp = temp->next;/*Keep the pointer of the next node*/
		free(toFree->content);/*Free the macro's content*/
		free(toFree->name);/*Free the macro's name*/
		free(toFree);/*Free the macro's node*/

	}
}
/* Duplicate a string by allocating memory and copying the contents */
char* duplicateString(char* line){
    char* newLine;
    if (line == NULL) {
        printf("ERROR: trying to duplicate a NULL string\n");
        return NULL;
    }
    newLine = malloc(strlen(line) + 1);/*Allocate memory*/
    /*Check memory allocation*/
    if (newLine == NULL){
        printf("ERROR: memory allocation failed");
        return NULL;
    }
    strcpy(newLine, line);/*Copy the string*/
    return newLine;/*Return the new string*/
}

/*Add the new macro to the macro list*/
macro_node* addMacroToList(char*line, macro_node* head, int* lineNumber, FILE* source, int* didError){
	macro_node* newMacro = malloc(sizeof(macro_node));/*New macro to add to the list*/
	macro_node* current = head;/*A pointer to travel the macro list with*/
	char* extraWord;/*Check for extra words*/
	char* tempContent;
	char* firstWord;/*First word of the line(to check for mcroend)*/
	char* content = malloc(1);/*The macro's content*/
	char lineBuffer[MAX_LINE_SIZE];/*Buffer for fgets*/
	/*Make a duplicate of the line to not change it*/
	char* lineCopy = duplicateString(line);
	/*Get the macro name with doing strtok twice*/
	char* name = strtok(lineCopy, " \t\n");
	name = strtok(NULL, " \t\n");/*We already checked that it is okay in isMacroNameValid()*/

	content[0] = '\0';/*Prepare for strcat, must have null terminator*/

	newMacro->name = duplicateString(name);/*Set the macro's name*/
	free(lineCopy);/*Free the memory*/
	newMacro->next = NULL;/*Set next of the node to NULL*/

	/*Add content between mcro definition to mcroend*/

	while (fgets(lineBuffer, MAX_LINE_SIZE, source) != NULL){/*Get line to buffer*/
		(*lineNumber)++;/*Advanve the line number counter*/
		lineCopy = duplicateString(lineBuffer);/*Copy of the line*/
		firstWord = strtok(lineCopy, " \t\n");/*Get the first word of the line*/

		if(firstWord==NULL || strcmp(firstWord, "mcroend") == 0){/*if the first word is mcroend free the memory break from the while*/
			/*Check for extra words*/
			extraWord = strtok(NULL, " \t\n");
			if(extraWord!=NULL){
				(*didError) = TRUE;
				printf("ERROR: in line %d there are extra charachters after mcroend\n", *lineNumber);
			}
			free(lineCopy);
			break;

		}
		else{
			/*If the content is between mcro to mcroend add it to content*/
			tempContent = realloc(content, strlen(content) + strlen(lineBuffer) + 1);
			if (tempContent == NULL) {
    				printf("ERROR: memory allocation failed\n");
    				exit(1);
			}
			content = tempContent;
			content = strcat(content, lineBuffer);

		}

	}

	newMacro->content = content;/*Set the macro's content*/


	/*Add the new macro to the end of the list*/
	if(head == NULL){
			return newMacro;/*Return the new list head*/
	}
	while(current->next!=NULL){
		current = current->next;/*Advance the macro node pointer*/
	}
	current->next = newMacro;
	return head;/*Return the head of the list*/
}


/*Check if the macro name is not used yet or an operation name*/
int isMacroNameValid(char* line, macro_node* head, int lineNumber, int* didError){
	int i;
	char *ops[] = {"mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};/*Every operation names*/
	char* registers[8] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"};/*Registers*/

	/*Make a duplicate of the line to not change it*/
	char* lineCopy = duplicateString(line);
	/*Get the macro name*/
	char* name = strtok(lineCopy, " \t\n");
	macro_node* current;
	name = strtok(NULL, " \t\n");
	/*Check for a case where no macro name was given*/
	if(name == NULL){
		printf("ERROR: in line %d, no macro name given\n", lineNumber);/*Print the error*/
		*didError = TRUE;
		free(lineCopy);/*Free the memory*/
		return FALSE;/*Return false*/
	}
	if(strcmp(name, "mcro") == 0 || strcmp(name, "mcroend") == 0 ){
			printf("ERROR: in line %d, %s cannot be a macro name\n", lineNumber, name);/*Print the error*/
			free(lineCopy);/*Free the memory*/
			return FALSE;/*Return false*/
	}
	/*Check if the macro name is an operation name*/
	for(i = 0; i<16; i++){
		if(strcmp(name, ops[i]) == 0){
			printf("ERROR: in line %d, %s cannot be a macro name since it is an operation\n", lineNumber, name);/*Print the error*/
			free(lineCopy);/*Free the memory*/
			return FALSE;/*Return false*/
		}
	}
	/*Check if the macro name is a register name*/
	for(i = 0; i<8; i++){
		if(strcmp(name, registers[i]) == 0){
			printf("ERROR: in line %d, %s cannot be a macro name since it is a register\n", lineNumber, name);/*Print the error*/
			free(lineCopy);/*Free the memory*/
			return FALSE;/*Return false*/
		}
	}
	current = head;
	/*Check in the macro list if there is already a macro with the same name*/
	while(current != NULL){
		if(strcmp(name, current->name)==0){
			printf("ERROR: in line %d, %s cannot be a macro name since it is already defined as a macro\n", lineNumber, name);/*Print the error*/
			free(lineCopy);/*Free the memory*/
			return FALSE;/*Return false*/
		}
		current = current->next;
	}
	free(lineCopy);/*Free the memory*/
	return TRUE;/*Return true if macro name is valid*/
}

/*Returns whether the line is a macro start or not*/
int isMacroLine(char* line, int* didError, int lineNumber) {
	char* lineCopy = duplicateString(line); /*Make a duplicate of the line to not change it*/
	char* word = strtok(lineCopy, " \t\n");/*Get the first word from the line*/

	/*For error checks*/
	char* name;
	char* extraWord;
	/*Return wether the line is a macro start or not*/
	if (word != NULL && strcmp(word, "mcro") == 0) {

		name = strtok(NULL, " \t\n");/*Name of the macro*/
        	extraWord = strtok(NULL, " \t\n");/*Extra word if there is one*/
		/*If the macro has no name print an error*/
        	if (name == NULL) {
           		 printf("ERROR: in line %d no macro name was given\n", lineNumber);
            		*didError = TRUE;
        	}
		/*If there are extra words in the macro defenition print an error*/
		else if (extraWord!= NULL) {
            		printf("ERROR: in line %d macro definition line is not valid, there are extra words\n", lineNumber);
            		*didError = TRUE;
        	}

        	free(lineCopy);
        	return TRUE;/*Return true*/
    	}

    free(lineCopy);
    return FALSE;/*Return false*/
}
/*Return if the line is empty*/
int isEmptyLine(char* line){
	/*Make a duplicate of the line to not change it*/
	char* lineCopy = duplicateString(line);
	/*Get the first word from the line*/
	char* firstWord = strtok(lineCopy, " \t\n");
	/*Return if the line is empty*/
	if(firstWord==NULL){
		free(lineCopy);
		return TRUE;
	}
	else{
		free(lineCopy);
		return FALSE;
	}
}
/*Check if the first word of the line is an existing macro*/
macro_node* isExistingMacro(char* line, macro_node* head){
	/*Make a duplicate of the line to not change it*/
	char* lineCopy = duplicateString(line);
	/*Get the first word from the line*/
	char* firstWord = strtok(lineCopy, " \t\n");
	/*Create a pointer to the macro list */
	macro_node* current = head;
	/*Check the macro list for a macro with the first word of the line as the name*/
	while(current != NULL){
		/*If found, free lineCopy memory and return true*/
		if(firstWord!=NULL && strcmp(firstWord, current->name)==0){
			free(lineCopy);
			return current;
		}
		current = current->next;
	}
	/*If was not found, free lineCopy memory and return false*/
	free(lineCopy);
	return NULL;
}

void deletePreprocessed(char* sourceName){
	char* preprocessedName = malloc(strlen(sourceName)+4); /* Allocate space for the file name + .am (with null terminator)*/;


	/*Check memory allocation*/
	if(preprocessedName==NULL){
		printf("ERROR: memory allocation failed in preprocess\n");
		exit(1);
	}
	/*copy the file name and add .am*/
	strcpy(preprocessedName, sourceName);
    	strcat(preprocessedName, ".am");
	if(remove(preprocessedName)!=0){
		printf("Error deleting preprocessed file\n");
	}
	free(preprocessedName);
}

/* This function creates the source file pointer and returns it*/
FILE* createSourceFile(char* sourceName){
	FILE* source;
	char* fullSourceName = malloc(strlen(sourceName)+4);  /* Allocate space for the file name + .as (with null terminator)*/
	/*Check memory allocation*/
	if(fullSourceName==NULL){
		printf("ERROR: memory allocation failed in preprocess\n");
		return NULL;
	}
	/*copy the file name and add .as*/
	strcpy(fullSourceName, sourceName);
    	strcat(fullSourceName, ".as");
	/*Open the file*/
	source = fopen(fullSourceName, "r");
	/*Free the string memory allocation*/
	free(fullSourceName);
	/*Check file opening*/
	if(source==NULL){
		printf("ERROR: couldn't open source code for %s\n", sourceName);
		return NULL;
	}
	else{
		return source;	/*Return the file pointer*/
	}
}
/* This function creates the preprocessed file pointerand returns it*/
FILE* createPreProcessedFile(char* sourceName){
	FILE* preprocessed;
	char* preprocessedName = malloc(strlen(sourceName)+4); /* Allocate space for the file name + .am (with null terminator)*/;


	/*Check memory allocation*/
	if(preprocessedName==NULL){
		printf("ERROR: memory allocation failed in preprocess\n");
		return NULL;
	}
	/*copy the file name and add .am*/
	strcpy(preprocessedName, sourceName);
    	strcat(preprocessedName, ".am");
	/*Open the file*/
	preprocessed = fopen(preprocessedName, "w+");
	/*Free the string memory allocation*/
	free(preprocessedName);
	/*Check file opening*/
	if(preprocessed==NULL){
		printf("ERROR: couldn't open preprocessed file for %s\n", sourceName);
		return NULL;
	}
	else{
		fflush(preprocessed);         
		fseek(preprocessed, 0, SEEK_SET);
		return preprocessed;/*Return the file pointer*/
	}
}

