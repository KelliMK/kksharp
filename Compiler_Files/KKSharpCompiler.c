#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <ctype.h>
#include "KKSharpHeader.h"

/* --GLOBAL VARIABLES-- */
// init linked list of used grammar tokens
struct gNodeList tokenNodeList;

// arrays to hold filenames
// given filename cannot be over 100 characters long
char errorFileName[113] = "";
char tokenFileName[115] = "";
char syntaxFileName[128] = "";
char tableFileName[110] = "";
//char TACFileName[108] = "";

// global file pointers
FILE *inputPtr;
FILE *errorPtr;
FILE *tokenPtr;
FILE *syntaxPtr;
FILE *tablePtr;
//FILE *tacPtr;

int main(int argc, char *argv[]) {

	if (argc == 1) {	// Check for no args passed
		printf("Please add a KKSharp (.kks) file for processing\n");
		return -1;
	} else if (argc > 2) {	// Check for too many args passed
		printf("Please do not add multiple files for processing\n");
		return -1;
	} else if (!strstr(argv[1], ".kks")) {	// Check if .cp exists in filename
		printf("Given file not a \".kks\" file\n");
		return -1;
	}

	// Open input file in read mode
	inputPtr = fopen(argv[1], "r");	

	if (!inputPtr) {	// check if file was opened successfully
		printf("File \"%s\" could not be opened\n", argv[1]);
		return -1;
	}

	// information for output files
	char errorLogStr[] = "ErrorLogs.txt";
	char tokenStreamStr[] = "TokenStream.txt";
	char syntaxStr[] = "PossibleVarsAndFunctions.txt";
	char tableLogStr[] = "Tables.txt";
	//char tacStr[] = "3TAC.txt";
	char inputFileName[100];
	int fileTitleLen = strlen(argv[1]) - 3;

	// input token file name
	strncpy(tokenFileName, argv[1], fileTitleLen);
	strcat(tokenFileName, tokenStreamStr);

	// input error file name
	strncpy(errorFileName, argv[1], fileTitleLen);
	strcat(errorFileName, errorLogStr);	

	// input syntax file name
	strncpy(syntaxFileName, argv[1], fileTitleLen);
	strcat(syntaxFileName, syntaxStr);	// */

	// input tables file name
	strncpy(tableFileName, argv[1], fileTitleLen);
	strcat(tableFileName, tableLogStr);	// */

	// input 3TAC file name
	/*strncpy(TACFileName, argv[1], fileTitleLen);
	strcat(TACFileName, tacStr);	// */

	// open files
	tokenPtr = fopen(tokenFileName, "w+");
	errorPtr = fopen(errorFileName, "w+");
	syntaxPtr = fopen(syntaxFileName, "w+");
	tablePtr = fopen(tableFileName, "w+");
	//tacPtr = fopen(tacStr, "w+");

	/* --- BEGIN COMPILATION --- */

	// Step 1: lexical analysis
	tokenNodeList = lexicalAnalysis(inputPtr, tokenPtr, errorPtr, tokenNodeList);

	// Step 2: syntax analysis
	syntaxAnalyzer(inputPtr, tokenPtr, errorPtr, syntaxPtr);

	// Step 3: semantic analysis
	AnalyseSemantics(inputPtr, tokenPtr, errorPtr, syntaxPtr, tablePtr);

	/* -- END COMPILATION -- */

	// close global file pointers
	fclose(errorPtr);
	fclose(inputPtr);
	fclose(tokenPtr);

	return 0;
}