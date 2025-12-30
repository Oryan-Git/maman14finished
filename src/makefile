assembler: assembler.o preProcessor.o first_pass.o second_pass.o errorFunctionsForFirstPass.o functionsForStructures.o
	gcc -g -Wall -ansi -pedantic assembler.o preProcessor.o first_pass.o second_pass.o functionsForStructures.o errorFunctionsForFirstPass.o -o assembler

assembler.o: assembler.c assembler.h
	gcc -c -Wall -ansi -pedantic assembler.c -o assembler.o

preProcessor.o: preProcessor.c preProcessor.h
	gcc -c -Wall -ansi -pedantic preProcessor.c -o preProcessor.o

first_pass.o: first_pass.c first_pass.h
	gcc -c -Wall -ansi -pedantic first_pass.c -o first_pass.o

second_pass.o: second_pass.c second_pass.h
	gcc -c -Wall -ansi -pedantic second_pass.c -o second_pass.o

functionsForStructures.o: functionsForStructures.c functionsForStructures.h
	gcc -c -Wall -ansi -pedantic functionsForStructures.c -o functionsForStructures.o

errorFunctionsForFirstPass.o: errorFunctionsForFirstPass.c errorsFirstPass.h
	gcc -c -Wall -ansi -pedantic errorFunctionsForFirstPass.c -o errorFunctionsForFirstPass.o

