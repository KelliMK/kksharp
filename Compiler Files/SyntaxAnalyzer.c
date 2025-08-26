// Author's Note: there is a lot to read here, be my guest but I wouldn't do it

/* --- BEGIN INCLUSIONS --- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <ctype.h>
#include "KKSharpHeader.h"

/* --- BEGIN PREPROCESSOR MACROS --- */

#define BUFFER_SIZE 1024
#define IS_TOKEN(str0) (!strcmp(arrayString, str0))
#define STACK_MATCH(str1) (!strcmp(tokenStackInstance.top->tokenType, str1))

/* --- BEGIN GLOBAL VARIABLES --- */

// file pointers
FILE *inputPtrSyn;	// File pointer to main file for compiling
FILE *tokenPtrSyn;	// File pointer to token file 
FILE *errorPtrSyn;	// File pointer to error file

// Buffer counters (must be global for function use, oh well)
int buff1Count = 0;
int buff2Count = 0;

// generic variables
int currBuff = 1;	// Current Buffer. Values should switch between 1 and 2
int errorFlag = 0;	// Appends header to error file. Values start at zero and switch to 1.

// struct pointers
struct kkToken* currToken;
struct kkSymbol* currSymbol;

// Stacks
struct kkTokenStack tokenStackInstance;
struct kkTokenStack scopeStack;

// flags
bool compilationInterrupt = 0;	// thrown if critical error is encountered

/* --- THE FINAL PROGRAM OUTPUT --- */
struct kkSymbolDoubleLinkedList returnList;	
/* --- THE FINAL PROGRAM OUTPUT --- */

/* --- UNIQUE FUNCTION PROTOTYPES --- */
int syntaxAnalyzer(FILE *inputFP, FILE *tokenFP, FILE *errorFP, FILE *syntaxFP);	// this file's "main" function
struct kkToken* newArrayToken();
struct kkToken* fillTokenArray(FILE * inputFile, struct kkToken* tokenArray);	// Create token array from token stream file
void resetBuffCount(int currBuff);
struct kkToken* negativeCheck(struct kkToken* functionArray, int currBuff);	// Adjusts tokens to properly account for negative numbers
int getSymbols(struct kkToken* functionArray, int currBuff, int hangCode);	// this is what we are using for our 
void pushSymbol(char* inputName, int hangCode, int scopeNum); // called by getSymbols. 
struct kkSymbol* insertSymbol(char* inputName, int hangCode, int scopeNum); // called by pushSymbol. This creates symbols from data given by getSymbols
void pushToken(char * inputString, int termFlag);	// standard stack insert function
struct kkToken* peak();	// standard stack "look at the top of stack" function
struct kkToken* pop();	// standard stack retrieval function
struct kkToken* insertToken(char * inputString, int termFlag);
char* getTokenType(char* inputString);	// gets the token
void changeBuff();	// sets currBuff global
void resetBuffCount(int currBuff);
int isTopNullable();
int parse(struct kkToken* functionArray, int currBuff);
int panicMode(struct kkToken* errorToken, int bufferPosition, int bufferEnd);

/* --- Macro Function Prototypes --- */
// There are 78 Macro Functions. 
// they are the vast majority of this file's code

// Parsing Macro definitions begin on line ____
int programParseMacro(char* arrayString);
int fdeclsParseMacro(char* arrayString);
int fdecls2ParseMacro(char* arrayString);
int fdecParseMacro(char* arrayString);
int paramsParseMacro(char* arrayString);
int params2ParseMacro(char* arrayString);
int fnameParseMacro(char* arrayString);
int declarationsParseMacro(char* arrayString);
int declarations2ParseMacro(char* arrayString);
int declParseMacro(char* arrayString);
int typeParseMacro(char* arrayString);
int varlistParseMacro(char* arrayString);
int varlist2ParseMacro(char* arrayString);
int statementSeqParseMacro(char* arrayString);
int statementSeq2ParseMacro(char* arrayString);
int statementParseMacro(char* arrayString);
int statement2ParseMacro(char* arrayString);
int mexprParseMacro(char* arrayString);
int mexpr2ParseMacro(char* arrayString);
int bexprParseMacro(char* arrayString);
int bexpr2ParseMacro(char* arrayString);
int btermParseMacro(char* arrayString);
int bterm2ParseMacro(char* arrayString);
int bfactorParseMacro(char* arrayString);
int cexprParseMacro(char* arrayString);
int cexpr2ParseMacro(char* arrayString);
int exprParseMacro(char* arrayString);
int expr2ParseMacro(char* arrayString);
int termParseMacro(char* arrayString);
int term2ParseMacro(char* arrayString);
int factorParseMacro(char* arrayString);
int factor2ParseMacro(char* arrayString);
int exprseqParseMacro(char* arrayString);
int exprseq2ParseMacro(char* arrayString);
int compParseMacro(char* arrayString);
int varParseMacro(char* arrayString);
int var2ParseMacro(char* arrayString);
int numberParseMacro(char* arrayString);
int idParseMacro(char* arrayString);

// Error Macro definitions begin on line ____
int programErrorMacro(char* inputString);
int fdeclsErrorMacro(char* inputString);
int fdecls2ErrorMacro(char* inputString);
int fdecErrorMacro(char* inputString);
int paramsErrorMacro(char* inputString);
int params2ErrorMacro(char* inputString);
int fnameErrorMacro(char* inputString);
int declarationsErrorMacro(char* inputString);
int declarations2ErrorMacro(char* inputString);
int declErrorMacro(char* inputString);
int typeErrorMacro(char* inputString);
int varlistErrorMacro(char* inputString);
int varlist2ErrorMacro(char* inputString);
int statementSeqErrorMacro(char* inputString);
int statementSeq2ErrorMacro(char* inputString);
int statementErrorMacro(char* inputString);
int statement2ErrorMacro(char* inputString);
int mexprErrorMacro(char* inputString);
int mexpr2ErrorMacro(char* inputString);
int bexprErrorMacro(char* inputString);
int bexpr2ErrorMacro(char* inputString);
int btermErrorMacro(char* inputString);
int bterm2ErrorMacro(char* inputString);
int bfactorErrorMacro(char* inputString);
int cexprErrorMacro(char* inputString);
int cexpr2ErrorMacro(char* inputString);
int exprErrorMacro(char* inputString);
int expr2ErrorMacro(char* inputString);
int termErrorMacro(char* inputString);
int term2ErrorMacro(char* inputString);
int factorErrorMacro(char* inputString);
int factor2ErrorMacro(char* inputString);
int exprseqErrorMacro(char* inputString);
int exprseq2ErrorMacro(char* inputString);
int compErrorMacro(char* inputString);
int varErrorMacro(char* inputString);
int var2ErrorMacro(char* inputString);
int numberErrorMacro(char* inputString);
int idErrorMacro(char* inputString);

/* --- BEGIN UNIQUE FUNCTIONS --- */

/* --- NOT FINISHED YET --- */
// this file's "main" function
int syntaxAnalyzer(FILE *inputFP, FILE *tokenFP, FILE *errorFP, FILE *syntaxFP) {

	// buffers
	struct kkToken* buffer1 = malloc(sizeof(struct kkToken) * BUFFER_SIZE);	// gonna need a token double buffer
	struct kkToken* buffer2 = malloc(sizeof(struct kkToken) * BUFFER_SIZE);	// double buffer baybee

	// hangCode for proper table parsing
	int hangCode = 0;
	
	// string array for panic mode
	char nullable[19][16] = {"FDECLS", "FDECLS_2", "PARAMS", "PARAMS_2", "DECLARATIONS", "DECLARATIONS_2", "VARLIST_2", "STATEMENT_SEQ", "STATEMENT_SEQ_2", "STATEMENT", "MEXPR_2", "BEXPR_2", "BTERM_2", "CEXPR_2", "EXPR_2", "TERM_2", "FACTOR_2", "EXPRSEQ_2", "VAR_2"};

	inputPtrSyn = inputFP;
	tokenPtrSyn = tokenFP;
	errorPtrSyn = errorFP;

	rewind(tokenPtrSyn); // for reading through the token stream

	// while loop that passes tokenPtrSyn through the initial lexical "header label" of the token file
	char currChar = ' ';	// we'll free this shortly
	while (currChar != '\n') {
		currChar = fgetc(tokenPtrSyn);
	}

	// tokenPtrSyn should now be pointing at the first token line on its next call to fgetc()

	// let's start by filling up our token array
	buffer1 = fillTokenArray(tokenPtrSyn, buffer1);
	if (compilationInterrupt) return 1;

	// adjust for negative number symbols
	buffer1 = negativeCheck(buffer1, currBuff);
	hangCode = getSymbols(buffer1, currBuff, hangCode);

	// before we call to parse, push PROGRAM onto the stack
	pushToken("PROGRAM", 0);

	// first call to parse!
	int exitFlag = parse(buffer1, currBuff);

	// parse loop. Files of any length should be parseable, and this loop assures that
	while (exitFlag) {
		changeBuff();
		if (currBuff == 1) {
			buffer1 = fillTokenArray(tokenPtrSyn, buffer1);
			if (compilationInterrupt) return 1;
			buffer1 = negativeCheck(buffer1, currBuff);
			hangCode = getSymbols(buffer1, currBuff, hangCode);
			exitFlag = parse(buffer1, currBuff);
		} else {
			buffer2 = fillTokenArray(tokenPtrSyn, buffer2);
			if (compilationInterrupt) return 1;
			buffer1 = negativeCheck(buffer2, currBuff);
			hangCode = getSymbols(buffer2, currBuff, hangCode);
			exitFlag = parse(buffer2, currBuff);
		}
	}
	
	// make sure the error file is formatted properly
	if (!!errorFlag) fprintf(errorPtrSyn, "\n");

	// output to the VariablesAndFunctions file
	currSymbol = returnList.front;
	fprintf(syntaxFP, "Functions and Variables:\n");
	while (currSymbol != NULL) {
		if (!strcmp(currSymbol->symbolType, "func")) fprintf(syntaxFP, "\"%s\": Function with return type \"%s\".\n", currSymbol->symbolName, currSymbol->symbolDataType);
		if (!strcmp(currSymbol->symbolType, "param")) fprintf(syntaxFP, "\"%s\": Parameter for above function with data type \"%s\".\n", currSymbol->symbolName, currSymbol->symbolDataType);
		if (!strcmp(currSymbol->symbolType, "var")) fprintf(syntaxFP, "\"%s\": Variable with data type \"%s\".\n", currSymbol->symbolName, currSymbol->symbolDataType);
		currSymbol = currSymbol->below;
	}

	return 0;
}

struct kkToken* newArrayToken() {
	struct kkToken* returnToken = (struct kkToken*) malloc(sizeof(struct kkToken));
	returnToken->termStatus = 1;	// assume new token is a terminal since it's in an array
	returnToken->tokenType[0] = '\0';
	returnToken->tokenLexeme[0] = '\0';
	returnToken->tableValue = 0;
	returnToken->lineNum = 0;
	return returnToken;
}

// Fills up an array of tokens by reading the lexical token stream
struct kkToken* fillTokenArray(FILE * tokenFile, struct kkToken* tokenArray) {
	/* --- Function Variables --- */
	struct kkToken* tokenPtr;	// points to the current token
	char currChar = fgetc(tokenFile);	// character pointer to given file
	char tempString[BUFFER_SIZE];	// temporary string for the 
	bool exitFlag = false;	// exit boolean for the while loop
	int arrIndex = 0;	// stores where we're currently at in memory
	int auxIntVal = 0;	// various loops and other bullshit need this for proper operation, maybe

	// we're refilling a buffer if it's already been used, so set it to zero
	resetBuffCount(currBuff);

	/* --- Function loop --- */
	while (arrIndex < BUFFER_SIZE && !exitFlag) {
		if (feof(tokenFile)) {
				exitFlag = true;

				// if our last token isn't "."
				if (!!strcmp(tokenArray[arrIndex-1].tokenLexeme, ".")) {
					// throw a proper error message in the console
					printf("Critical Error:\nEnd of file reached unexpectantly.\n\".cp\" files must end with a period (\".\")\nCompilation terminated.\n");

					// throw panic mode with the last token
					panicMode(&tokenArray[arrIndex-1], -1, arrIndex-1);
				}
		} else if (currChar == '"') {

			// add a new kkToken and increment appropriate buffer counter
			tokenPtr = newArrayToken();
			if (currBuff == 1) buff1Count += 1;
			if (currBuff == 2) buff2Count += 1;
			
			// zero out tempString completely
			size_t stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// this block sets the new kkToken's tokenType and tokenLexeme values
			currChar = fgetc(tokenFile);	// get the first literal value character
			while (currChar != '"') {
				strcat(tempString, &currChar);	// get the tokenType values
				if (strlen(tempString) < 30) strcat(tokenPtr->tokenLexeme, &currChar); // only 30 characters long since negative signs aren't accounted for until negativeCheck is called
				currChar = fgetc(tokenFile);
			}
			strcpy(tokenPtr->tokenType, getTokenType(tempString));

			// zero out tempString completely
			stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// iterate to the first digit of tableValue
			currChar = fgetc(tokenFile);
			while (currChar != '"') {
				currChar = fgetc(tokenFile);
				if (feof(tokenFile)) break;
			}
			currChar = fgetc(tokenFile);

			// zero out tempString completely
			stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// this block gets and sets the tableValue
			while (currChar != '"') {
				strcat(tempString, &currChar);
				currChar = fgetc(tokenFile);
			}
			tokenPtr->tableValue = atoi(tempString);

			// zero out tempString completely
			stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// iterate to the first digit of lineNum
			currChar = fgetc(tokenFile);
			while (currChar != '"') currChar = fgetc(tokenFile);
			currChar = fgetc(tokenFile);

			// this block gets and sets the lineNum
			while (currChar != '"') {
				strcat(tempString, &currChar);
				currChar = fgetc(tokenFile);
			}
			tokenPtr->lineNum = atoi(tempString);

			currChar = fgetc(tokenFile); // needed for proper looping

			// end of loop bullshit
			tokenArray[arrIndex] = *tokenPtr;	// inserts new token into the array! :)
			arrIndex++;	// iterate index value
			if (strcmp(tokenPtr->tokenType, ".") == 0) exitFlag = true;
		}  else {
			currChar = fgetc(tokenFile);
		}
	}
	return tokenArray;
}

// resets the buffer count. Called by fillTokenArray
void resetBuffCount(int currBuff) {
	if (currBuff == 1) buff1Count = 0;
	if (currBuff == 2) buff2Count = 0;
}

// adjusts properly for negative tokens
struct kkToken* negativeCheck(struct kkToken* functionArray, int currBuff) {
	// function variables
	struct kkToken* checker;	// pointer to token to check
	char tempString[32] = "\0";	// tempString for proper setting of new negative values
	int *buffCount = malloc(sizeof(int));	// integer pointer for appropriate buffer integer
	int stmtLen = 0;	// integer for adjusting tokenLexeme in next token

	// assign buffCount appropriately
	if (currBuff == 1) *buffCount = buff1Count;
	if (currBuff == 2) *buffCount = buff2Count;

	for (int i = 1; i < *buffCount; i++) {
		checker = (functionArray + i);

		// if the current element is a minus sign,
		if (strcmp(checker->tokenType, "-") == 0) {

			// the element after it is a numerical value
			if (strcmp((checker + 1)->tokenType, "numValue") == 0) {

				// and the element before it isn't a numerical value, varString, or closing parenthesis,
				if (strcmp((checker - 1)->tokenType, "numValue") != 0 && strcmp((checker - 1)->tokenType, "string") != 0 && strcmp((checker - 1)->tokenType, ")") != 0) {	 

					// set the tokenLexeme value in the next "node" to the proper value
					strcat(tempString, "-");
					strcat(tempString, (checker + 1)->tokenLexeme);
					stmtLen = strlen((checker + 1)->tokenLexeme);
					memset((checker + 1)->tokenLexeme, 0, stmtLen);
					strcat((checker + 1)->tokenLexeme, tempString);

					// reset tempString and stmtLen
					stmtLen = strlen(tempString);
					memset(tempString, 0, stmtLen);
					stmtLen = 0;

					// then decrement the number of elements in appropriate counter,
					if (currBuff == 1) buff1Count -= 1;
					if (currBuff == 2) buff2Count -= 1;

					// assign buffCount appropriately, again,
					if (currBuff == 1) *buffCount = buff1Count;
					if (currBuff == 2) *buffCount = buff2Count;

					// and shift all elements one index forward.
					for (int j = i; j < *buffCount; j++) *(functionArray + j) = *(functionArray + j + 1);
				}
			}
		}
	}
	free(buffCount);
	return functionArray;
}


// fills up the symbol stack
// hangCode parameter is return value of last function call. Should be given 0 on first call
// return values:
//  0 - no special setting needed
//  1 - hanging int identifier at the end of the last call
//  2 - hanging double identifier at the end of the last call
//  3 - hanging exp identifier at the end of the last call
//  4 - hanging paramFlag with no identifier at the end of last call
//  5 - hanging paramFlag with int identifier at the end of last call
//  6 - hanging paramFlag with double identifier at the end of last call
//  7 - hanging paramFlag with exp identifier at the end of last call
// 12 - hanging functionFlag (and param flag) with no identifier at the end of last call
// 13 - hanging functionFlag (and param flag) with int identifier at the end of last call
// 14 - hanging functionFlag (and param flag) with double identifier at the end of last call
// 15 - hanging functionFlag (and param flag) with exp identifier at the end of last call
// add 16 for every local scope number
int getSymbols(struct kkToken* functionArray, int currBuff, int hangCode) {
	
	// function variables
	struct kkToken* currToken;	// pointer to token for checking
	int *buffCount = malloc(sizeof(int));	// integer pointer for appropriate buffer integer
	int currentCode = (hangCode % 16);	// for calling pushSymbol
	int currentScope = (hangCode / 16);	// fuck this scope needs more accurate bullshit
	bool pushFlag = 0;	// flag for whether or not the current token should be made into a new Symbol
	int tempVal = 0;

	// assign buffCount appropriately
	if (currBuff == 1) *buffCount = buff1Count;
	if (currBuff == 2) *buffCount = buff2Count;

	for (int i = 0; i < *buffCount; i++) {
		currToken = (functionArray + i);

		// this block is for scope adjustment
		// if, while, and def add to scope counter
		// od, fed, and fi subtract from scope counter
		if (!strcmp(currToken->tokenType, "while")) currentScope += 1;
		if (!strcmp(currToken->tokenType, "if")) currentScope += 1;
		if (!strcmp(currToken->tokenType, "od")) currentScope -= 1;
		if (!strcmp(currToken->tokenType, "fed")) currentScope -= 1;
		if (!strcmp(currToken->tokenType, "fi")) currentScope -= 1;

		// if you hit "def" then the next string will be a function declaration
		// not sure if I should bother with the scope flag here as I don't think our language allows local functions
		if (!strcmp(currToken->tokenType, "def")) {
			if (currentCode < 8) currentCode += 12;	// add the paramFlag and functionFlag
			currentCode += 1;	// scope increase, see above block for clarification
		}

		// subtract functionCode if you hit a left parenthesis
		if (!strcmp(currToken->tokenType, "(") && currentCode % 16 >= 8) currentCode = currentCode - 8;

		// subtract paramCode if you hit a right parenthesis
		if (!strcmp(currToken->tokenType, ")") && currentCode % 8 >= 4) {
			currentCode = currentCode - 4;
			// if (currentCode % 16 >= 8) printf("you forgot a left parenthesis"); // debug statement lol
			if (currentCode % 16 >= 8) currentCode = currentCode - 8;
		}

		// subtract type code if we hit a ";" as that's our end statement lexeme/token/thing
		if (!strcmp(currToken->tokenType, ";") && (currentCode % 4) != 0) currentCode -= (currentCode % 4);

		// add the proper type amount to currentCode 
		if (!strcmp(currToken->tokenType, "int")) {
			
			// check to make sure currently no type is given. 
			// If one is given, then remove it. 
			// Don't throw an error flag as this will occur for functions with multiple parameters
			if (currentCode % 4 != 0) {
				tempVal = currentCode % 4;
				currentCode = currentCode - tempVal;
				tempVal = 0;
			}
			currentCode = currentCode + 1;

		// repeat of above without comments
		} else if (!strcmp(currToken->tokenType, "double")) {
			if (currentCode % 4 != 0) {
				tempVal = currentCode % 4;
				currentCode = currentCode - tempVal;
				tempVal = 0;
			}
			currentCode = currentCode + 2;

		// repeat of above without comments
		} else if (!strcmp(currToken->tokenType, "exp")) {
			if (currentCode % 4 != 0) {
				tempVal = currentCode % 4;
				currentCode = currentCode - tempVal;
				tempVal = 0;
			}
			currentCode = currentCode + 3;
		}

		// if you hit a string then congrats, you have a symbol candidate
		if (!strcmp(currToken->tokenType, "string")) {
			pushFlag = 1;	// set pushFlag to true
			struct kkSymbol* tempSymbol = returnList.front;	// get a pointer to the top of our return stack
			
			// check for the new string in returnList
			while (tempSymbol != NULL && pushFlag) {

				// if currToken's lexeme is in the list, set pushFlag to 0 so it isn't added to returnList
				if (!strcmp(tempSymbol->symbolName, currToken->tokenLexeme)) pushFlag = 0;

				// go down the list
				tempSymbol = tempSymbol->below;
			}

			// if the pushFlag is still true, we have a new symbol for our table
			if (pushFlag) pushSymbol(currToken->tokenLexeme, currentCode, currentScope);
		}
	}
	free(buffCount);

	// remember to add the current scope number to the return code
	return (currentCode + (currentScope * 16));
}

// puts new symbol in returnList
void pushSymbol(char* inputName, int hangCode, int scopeNum) {
	struct kkSymbol* inputSymbol = insertSymbol(inputName, hangCode, scopeNum);
	if (returnList.count == 0) {
		returnList.front = inputSymbol;
		returnList.rear = inputSymbol;
	} else {
		inputSymbol->above = returnList.rear;
		returnList.rear->below = inputSymbol;
		returnList.rear = inputSymbol;
	}
	returnList.count += 1;
}

// creates symbol based on hangCode
struct kkSymbol* insertSymbol(char* inputName, int hangCode, int scopeNum) {
	struct kkSymbol* returnSymbol = (struct kkSymbol*) malloc(sizeof(struct kkSymbol));

	// insert the proper symbolName
	strcpy(returnSymbol->symbolName, inputName);

	// insert the proper scope
	returnSymbol->initScope = scopeNum;

	// insert proper data/return type
	if (hangCode % 4 == 0) printf("Syntax error: no type identifier for Symbol insertion into initial Symbol table\n");
	if (hangCode % 4 == 1) strcat(returnSymbol->symbolDataType, "int");
	if (hangCode % 4 == 2) strcat(returnSymbol->symbolDataType, "double");
	if (hangCode % 4 == 3) strcat(returnSymbol->symbolDataType, "exp");

	// this block determines if this is a function, parameter, or string
	// hang code will be greater than 7 if this is a function
	if (hangCode > 7) {
		strcpy(returnSymbol->symbolType, "func");

	// hang code will be less 8, but greater than 3, if this is a parameter
	} else if (hangCode > 3) {
		strcpy(returnSymbol->symbolType, "param");

	// hang code will be less than 4 if this is just a regular variable
	} else {
		strcpy(returnSymbol->symbolType, "var");
	}

	return returnSymbol;
}

void pushToken(char * inputString, int termFlag) {
	struct kkToken* inputToken = insertToken(inputString, termFlag);
	inputToken->below = tokenStackInstance.top;
	tokenStackInstance.top = inputToken;
	tokenStackInstance.count += 1;
}

struct kkToken* peak() {
	return tokenStackInstance.top;
}

struct kkToken* pop(){
	struct kkToken* returnToken = tokenStackInstance.top;
	tokenStackInstance.top = tokenStackInstance.top->below;
	tokenStackInstance.count--;
	return returnToken;
}

// creates tree token based on the two inputs
struct kkToken* insertToken(char * inputString, int termFlag) {
	struct kkToken* returnToken = (struct kkToken*) malloc(sizeof(struct kkToken));
	returnToken->termStatus = termFlag;
	strcat(returnToken->tokenType, inputString);
	returnToken->tableValue = 0;
	returnToken->lineNum = 0;
	return returnToken;
}

// this function is just a big fucking if statement for getting the proper parse type
char* getTokenType(char* inputString) {
	if (strcmp(inputString, ".") == 0) {
		return inputString;
	} else if (strcmp(inputString, "def") == 0) {
		return inputString;
	} else if (strcmp(inputString, "fed") == 0) {
		return inputString;
	} else if (strcmp(inputString, "int") == 0) {
		return inputString;
	} else if (strcmp(inputString, "double") == 0) {
		return inputString;
	} else if (strcmp(inputString, "exp") == 0) {
		return inputString;
	} else if (strcmp(inputString, "if") == 0) {
		return inputString;
	} else if (strcmp(inputString, "then") == 0) {
		return inputString;
	} else if (strcmp(inputString, "else") == 0) {
		return inputString;
	} else if (strcmp(inputString, "fi") == 0) {
		return inputString;
	} else if (strcmp(inputString, "while") == 0) {
		return inputString;
	} else if (strcmp(inputString, "do") == 0) {
		return inputString;
	} else if (strcmp(inputString, "od") == 0) {
		return inputString;
	} else if (strcmp(inputString, "print") == 0) {
		return inputString;
	} else if (strcmp(inputString, "return") == 0) {
		return inputString;
	} else if (strcmp(inputString, "or") == 0) {
		return inputString;
	} else if (strcmp(inputString, "and") == 0) {
		return inputString;
	} else if (strcmp(inputString, "not") == 0) {
		return inputString;
	} else {
		int inputLen = strlen(inputString);
		if (inputLen == 1) {
			if (isdigit(*inputString) != 0) {
				return "numValue";
			} else if (isalpha(*inputString) != 0) {
				return "string";
			} else {
				return inputString;
			}
		} else if (inputLen == 2) {
			if (isdigit(*inputString) != 0 || (*inputString == '.' && isdigit(*(inputString + 1)) != 0)) {
				return "numValue";
			} else if (isalpha(*inputString) != 0) {
				return "string";
			} else {
				return inputString;
			}
		} else {
			if (isdigit(*inputString) != 0) {
				return "numValue";
			} else {
				return "string";
			}
		}
	}
	return inputString;
}

// macro for changing buffer lol
void changeBuff() {
	//printf("change buff\n");
	if (currBuff == 1) {
		currBuff = 2;
	} else {
		currBuff = 1;
	}
}

// is the top of the stack a nullable token? 1 for yes, 0 for no
int isTopNullable() {
	if (STACK_MATCH("FDECLS") || STACK_MATCH("FDECLS_2") || STACK_MATCH("PARAMS") || STACK_MATCH("PARAMS_2") || STACK_MATCH("DECLARATIONS") || STACK_MATCH("DECLARATIONS_2") || STACK_MATCH("VARLIST_2") || STACK_MATCH("STATEMENT_SEQ_2") || STACK_MATCH("STATEMENT") || STACK_MATCH("MEXPR_2") || STACK_MATCH("BEXPR_2") || STACK_MATCH("BTERM_2") || STACK_MATCH("CEXPR_2") || STACK_MATCH("EXPR_2") || STACK_MATCH("TERM_2") || STACK_MATCH("FACTOR_2") || STACK_MATCH("EXPRSEQ_2") || STACK_MATCH("VAR_2")) return 1;
	return 0;
}

// the actual thing we be doing this assignment for
// see note at bottom of header as to why this function is so long and spaghetti-like
int parse(struct kkToken* functionArray, int currBuff) {
	// function variables
	int bufferPosition = 0;	// integer for current buffer position
	int bufferEnd;	// integer for the final position in the array
	char* arrayString;	// pointer to string of characters for macro functions
	int macroVal;
	struct kkToken* tempToken = peak();

	// assign bufferEnd to the proper array value
	if (currBuff == 1) bufferEnd = buff1Count;
	if (currBuff == 2) bufferEnd = buff2Count;

	// while we haven't hit the end of the array keep going
	while (bufferPosition < bufferEnd && tokenStackInstance.top != NULL) {
		tempToken = peak();

		/* // Debug statements
		printf("Current Stack: ");
		while (tempToken != NULL) {
			printf("\"%s\"", tempToken->tokenType);
			tempToken = tempToken->below;
		}
		printf("\nCurrent Array token: \"%s\", which ", (functionArray + bufferPosition)->tokenType);
		if ((functionArray + bufferPosition)->termStatus) printf("is a terminal.\n");
		if (!(functionArray + bufferPosition)->termStatus) printf("isn't a terminal.\n"); // */

		// if the top of our stack is a non-terminal
		if (tokenStackInstance.top->termStatus == 0) {
			arrayString = (functionArray + bufferPosition)->tokenType;
			macroVal = 0;

			// following comments repeat throughout if-else statement chain
			// check which macro to use
			if (STACK_MATCH("PROGRAM")) {

				// set macroVal to 1 if matching the token fails
				macroVal = programParseMacro(arrayString);
			} else if (STACK_MATCH("FDECLS")) {
				macroVal = fdeclsParseMacro(arrayString);
			} else if (STACK_MATCH("FDECLS_2")) {
				macroVal = fdecls2ParseMacro(arrayString);
			} else if (STACK_MATCH("FDEC")) {
				macroVal = fdecParseMacro(arrayString);
			} else if (STACK_MATCH("PARAMS")) {
				macroVal = paramsParseMacro(arrayString);
			} else if (STACK_MATCH("PARAMS_2")) {
				macroVal = params2ParseMacro(arrayString);
			} else if (STACK_MATCH("FNAME")) {
				macroVal = fnameParseMacro(arrayString);
			} else if (STACK_MATCH("DECLARATIONS")) {
				macroVal = declarationsParseMacro(arrayString);
			} else if (STACK_MATCH("DECLARATIONS_2")) {
				macroVal = declarations2ParseMacro(arrayString);
			} else if (STACK_MATCH("DECL")) {
				macroVal = declParseMacro(arrayString);
			} else if (STACK_MATCH("TYPE")) {
				macroVal = typeParseMacro(arrayString);
			} else if (STACK_MATCH("VARLIST")) {
				macroVal = varlistParseMacro(arrayString);
			} else if (STACK_MATCH("VARLIST_2")) {
				macroVal = varlist2ParseMacro(arrayString);
			} else if (STACK_MATCH("STATEMENT_SEQ")) {
				macroVal = statementSeqParseMacro(arrayString);
			} else if (STACK_MATCH("STATEMENT_SEQ_2")) {
				macroVal = statementSeq2ParseMacro(arrayString);
			} else if (STACK_MATCH("STATEMENT")) {
				macroVal = statementParseMacro(arrayString);
			} else if (STACK_MATCH("STATEMENT_2")) {
				macroVal = statement2ParseMacro(arrayString);
			} else if (STACK_MATCH("MEXPR")) {
				macroVal = mexprParseMacro(arrayString);
			} else if (STACK_MATCH("MEXPR_2")) {
				macroVal = mexpr2ParseMacro(arrayString);
			} else if (STACK_MATCH("BEXPR")) {
				macroVal = bexprParseMacro(arrayString);
			} else if (STACK_MATCH("BEXPR_2")) {
				macroVal = bexpr2ParseMacro(arrayString);
			} else if (STACK_MATCH("BTERM")) {
				macroVal = btermParseMacro(arrayString);
			} else if (STACK_MATCH("BTERM_2")) {
				macroVal = bterm2ParseMacro(arrayString);
			} else if (STACK_MATCH("BFACTOR")) {
				macroVal = bfactorParseMacro(arrayString);
			} else if (STACK_MATCH("CEXPR")) {
				macroVal = cexprParseMacro(arrayString);
			} else if (STACK_MATCH("CEXPR_2")) {
				macroVal = cexpr2ParseMacro(arrayString);
			} else if (STACK_MATCH("EXPR")) {
				macroVal = exprParseMacro(arrayString);
			} else if (STACK_MATCH("EXPR_2")) {
				macroVal = expr2ParseMacro(arrayString);
			} else if (STACK_MATCH("TERM")) {
				macroVal = termParseMacro(arrayString);
			} else if (STACK_MATCH("TERM_2")) {
				macroVal = term2ParseMacro(arrayString);
			} else if (STACK_MATCH("FACTOR")) {
				macroVal = factorParseMacro(arrayString);
			} else if (STACK_MATCH("FACTOR_2")) {
				macroVal = factor2ParseMacro(arrayString);
			} else if (STACK_MATCH("EXPRSEQ")) {
				macroVal = exprseqParseMacro(arrayString);
			} else if (STACK_MATCH("EXPRSEQ_2")) {
				macroVal = exprseq2ParseMacro(arrayString);
			} else if (STACK_MATCH("COMP")) {
				macroVal = compParseMacro(arrayString);
			} else if (STACK_MATCH("VAR")) {
				macroVal = varParseMacro(arrayString);
			} else if (STACK_MATCH("VAR_2")) {
				macroVal = var2ParseMacro(arrayString);
			} else if (STACK_MATCH("NUMBER")) {
				macroVal = numberParseMacro(arrayString);
			} else if (STACK_MATCH("ID")) {
				macroVal = idParseMacro(arrayString);
			}

			// if macroVal != 0, throw panicMode to set new bufferPosition
			if (macroVal) bufferPosition = panicMode((functionArray + bufferPosition), bufferPosition, bufferEnd);
		
		} else if (tokenStackInstance.top->termStatus == 1) {
			if (!STACK_MATCH((functionArray + bufferPosition)->tokenType)) {
				bufferPosition = panicMode((functionArray + bufferPosition), bufferPosition, bufferEnd);
			} else {
				bufferPosition += 1;
				pop();
			}
		}
	}

	// return 0 if we've reached the end of the file
	// otherwise return 1
	if (peak() != NULL) return 1;
	return 0;
}

// error function, should output errors to (argv[1], "ErrorLogs.txt")
// see note at bottom of header as to why this function is so long and spaghetti-like
int panicMode(struct kkToken* errorToken, int bufferPosition, int bufferEnd) {
	struct kkToken* topSym = peak(); // get a pointer to the top token
	int tokensSkipped;	// counter to how many tokens have been skipped
	int returnFlag;	// this should either be 0 or 1

	// if this is the first error call then add the header to the error file
	if (errorFlag == 0) {
		fprintf(errorPtrSyn, "Syntax Analysis Errors:\n");
		errorFlag = 1;
	}

	// exit compilation due to unexpected end of file
	if (bufferPosition == -1) {
		printf("hi");
		fprintf(errorPtrSyn, "Critical Syntax Error: End of file reached without \".\" token.\n\tCompilation terminated\n\tLast token is \"%s\" of type \"%s\" on line %d\n", errorToken->tokenLexeme, errorToken->tokenType, errorToken->lineNum);
		compilationInterrupt = 1;	// compilation interrupt flag
	// if the top of the stack instance isn't a terminal
	} else if (!tokenStackInstance.top->termStatus) {
		// look through buffer until you find a proper token.
		for (tokensSkipped = 1; (tokensSkipped + bufferPosition) < bufferEnd; tokensSkipped++) {
			
			// If the top of the stack matches this string
			if (STACK_MATCH("PROGRAM")) {
				returnFlag = programErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FDECLS")) {
				returnFlag = fdeclsErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FDECLS_2")) {
				returnFlag = fdecls2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FDEC")) {
				returnFlag = fdecErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("PARAMS")) {
				returnFlag = paramsErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("PARAMS_2")) {
				returnFlag = params2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FNAME")) {
				returnFlag = fnameErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("DECLARATIONS")) {
				returnFlag = declarationsErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("DECLARATIONS_2")) {
				returnFlag = declarations2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("DECL")) {
				returnFlag = declErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("TYPE")) {
				returnFlag = typeErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("VARLIST")) {
				returnFlag = varlistErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("VARLIST_2")) {
				returnFlag = varlist2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("STATEMENT_SEQ")) {
				returnFlag = statementSeqErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("STATEMENT_SEQ_2")) {
				returnFlag = statementSeq2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("STATEMENT")) {
				returnFlag = statementErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("STATEMENT_2")) {
				returnFlag = statement2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("MEXPR")) {
				returnFlag = mexprErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("MEXPR_2")) {
				returnFlag = mexpr2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("BEXPR")) {
				returnFlag = bexprErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("BEXPR_2")) {
				returnFlag = bexpr2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("BTERM")) {
				returnFlag = btermErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("BTERM_2")) {
				returnFlag = bterm2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("BFACTOR")) {
				returnFlag = bfactorErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("CEXPR")) {
				returnFlag = cexprErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("CEXPR_2")) {
				returnFlag = cexpr2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("EXPR")) {
				returnFlag = exprErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("EXPR_2")) {
				returnFlag = expr2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("TERM")) {
				returnFlag = termErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("TERM_2")) {
				returnFlag = term2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FACTOR")) {
				returnFlag = factorErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("FACTOR_2")) {
				returnFlag = factor2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("EXPRSEQ")) {
				returnFlag = exprseqErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("EXPRSEQ_2")) {
				returnFlag = exprseq2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("COMP")) {
				returnFlag = compErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("VAR")) {
				returnFlag = varErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("VAR_2")) {
				returnFlag = var2ErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("NUMBER")) {
				returnFlag = numberErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			} else if (STACK_MATCH("ID")) {
				returnFlag = idErrorMacro((errorToken + tokensSkipped)->tokenType);
				if (returnFlag) {
					fprintf(errorPtrSyn, "Syntax error: %d token(s) skipped when encountering \"%s\" on line %d\n", tokensSkipped, errorToken->tokenLexeme, errorToken->lineNum);
					if (isTopNullable()) pop();
					return (tokensSkipped + bufferPosition);
				}
			}
		}

	// else if the token at the top of the stack is a terminal
	} else if (tokenStackInstance.top->termStatus == 1) {
		fprintf(errorPtrSyn, "Syntax Error: terminal \"%s\" at the top of the stack inserted when encountering \"%s\" on line %d\n", topSym->tokenType, errorToken->tokenType, errorToken->lineNum);
		pop();
		return bufferPosition + 1;	// */
		/*pop();
		fprintf(errorPtrSyn, "Syntax error: token \"%s\" skipped when encountering \"%s\" on line %d. Default panicMode Handling.\n", topSym->tokenType, errorToken->tokenType, errorToken->lineNum);
		return bufferPosition + 1;	// */
	}
}

/* --- BEGIN PARSING MACRO FUNCTIONS --- */

// returns 0 upon success, 1 on unsuccessful match
int programParseMacro(char* arrayString) {

	// start by looking for follow tokens (11 of them)
	if (IS_TOKEN(".")) {
		pop();
		pushToken(".", 1);
	} else if (IS_TOKEN("def") || IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN(";") || IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp") || IS_TOKEN("string")) {
		pop();
		pushToken(".", 1);
		pushToken("STATEMENT_SEQ", 0);
		pushToken("DECLARATIONS", 0);
		pushToken("FDECLS", 0);
	} else {
		// printf("Error when trying to match the %s token with PROGRAM\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int fdeclsParseMacro(char* arrayString) {

	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN(";") || IS_TOKEN("string") || IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp")) {
		pop();

	// first tokens
	} else if (IS_TOKEN("def")) { 
		pop();
		pushToken("FDECLS_2", 0);
		pushToken(";", 1);
		pushToken("FDEC", 0);
	} else {
		// printf("Error when trying to match the %s token with FDECLS\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int fdecls2ParseMacro(char* arrayString) {

	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN(";") || IS_TOKEN("string") || IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp")) {
		pop();

	// first tokens
	} else if (IS_TOKEN("def")) { 
		pop();
		pushToken("FDECLS_2", 0);
		pushToken(";", 1);
		pushToken("FDEC", 0);
	} else {
		// printf("Error when trying to match the %s token with FDECLS_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int fdecParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(";")) { 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("def")) { 
		pop();
		pushToken("fed", 1);
		pushToken("STATEMENT_SEQ", 0);
		pushToken("DECLARATIONS", 0);
		pushToken(")", 1);
		pushToken("PARAMS", 0);
		pushToken("(", 1);
		pushToken("FNAME", 0);
		pushToken("TYPE", 0);
		pushToken("def", 1);
	} else {
		// printf("Error when trying to match the %s token with FDEC\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int paramsParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp")) { 
		pop();
		pushToken("PARAMS_2", 0);
		pushToken("VAR", 0);
		pushToken("TYPE", 0);
	} else {
		// printf("Error when trying to match the %s token with PARAMS\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int params2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN(",")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("PARAMS", 0);
		pushToken(",", 1);
	} else {
		// printf("Error when trying to match the %s token with PARAMS_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int fnameParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("(")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("ID", 0);
	} else {
		// printf("Error when trying to match the %s token with FNAME\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int declarationsParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN(";") || IS_TOKEN("string") || IS_TOKEN("fed")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp")) { 
		pop();
		pushToken("DECLARATIONS_2", 0);
		pushToken(";", 1);
		pushToken("DECL", 0);
	} else {
		// printf("Error when trying to match the %s token with DECLARATIONS\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int declarations2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN(";") || IS_TOKEN("string") || IS_TOKEN("fed")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("int") || IS_TOKEN("double") || IS_TOKEN("exp")) { 
		pop();
		pushToken("DECLARATIONS_2", 0);
		pushToken(";", 1);
		pushToken("DECL", 0);
	} else {
		// printf("Error when trying to match the %s token with DECLARATIONS_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int declParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(";")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("exp") || IS_TOKEN("double") || IS_TOKEN("int")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("VARLIST", 0);
		pushToken("TYPE", 0);
	} else {
		// printf("Error when trying to match the %s token with DECL\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int typeParseMacro(char* arrayString) {
	
	
	// start by looking for follow tokens
	if (IS_TOKEN("string")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("int")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("int", 1);
	} else if (IS_TOKEN("double")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("double", 1);
	} else if (IS_TOKEN("exp")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("exp", 1);
	} else {
		// printf("Error when trying to match the %s token with TYPE\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int varlistParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(";")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("VARLIST_2", 0);
		pushToken("VAR", 0);
	} else {
		// printf("Error when trying to match the %s token with VARLIST\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int varlist2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(";")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN(",")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("VARLIST", 0);
		pushToken(",", 1);
	} else {
		// printf("Error when trying to match the %s token with VARLIST_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int statementSeqParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("if") || IS_TOKEN("while") || IS_TOKEN("print") || IS_TOKEN("return") || IS_TOKEN("string") || IS_TOKEN(";")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("STATEMENT_SEQ_2", 0);
		pushToken("STATEMENT", 0);
	} else {
		// printf("Error when trying to match the %s token with STATEMENT_SEQ\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int statementSeq2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN(";")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("STATEMENT_SEQ", 0);
		pushToken(";", 1);
	} else {
		// printf("Error when trying to match the %s token with STATEMENT_SEQ_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int statementParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("od") || IS_TOKEN("fi") || IS_TOKEN("else")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("EXPR", 0);
		pushToken("=", 1);
		pushToken("VAR", 0);
	} else if (IS_TOKEN("if")) {
		pop();
		pushToken("STATEMENT_2", 0);
		pushToken("STATEMENT_SEQ", 0);
		pushToken("then", 1);
		pushToken("MEXPR", 0);
		pushToken("if", 1);
	} else if (IS_TOKEN("while")) {
		pop();
		pushToken("od", 1);
		pushToken("STATEMENT_SEQ", 0);
		pushToken("do", 1);
		pushToken("MEXPR", 0);
		pushToken("while", 1);
	} else if (IS_TOKEN("print")) {
		pop();
		pushToken("MEXPR", 0);
		pushToken("print", 1);
	} else if (IS_TOKEN("return")) {
		pop();
		pushToken("MEXPR", 0);
		pushToken("return", 1);
	} else {
		// printf("Error when trying to match the %s token with STATEMENT\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int statement2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("od")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("fi")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("fi", 1);
	} else if (IS_TOKEN("else")) {
		pop();
		pushToken("fi", 1);
		pushToken("STATEMENT_SEQ", 0);
		pushToken("else", 1);
	} else {
		// printf("Error when trying to match the %s token with STATEMENT_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int mexprParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("not") || IS_TOKEN("(") || IS_TOKEN("string") || IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("MEXPR_2", 0);
		pushToken("BEXPR", 0);
	} else {
		// printf("Error when trying to match the %s token with MEXPR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int mexpr2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN(",")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("MEXPR_2", 0);
		pushToken("BEXPR", 0);
		pushToken(",", 1);
	} else {
		// printf("Error when trying to match the %s token with MEXPR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int bexprParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("not") || IS_TOKEN("(") || IS_TOKEN("string") || IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("BEXPR_2", 0);
		pushToken("BTERM", 0);
	} else {
		// printf("Error when trying to match the %s token with BEXPR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int bexpr2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("or")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("BEXPR_2", 0);
		pushToken("BTERM", 0);
		pushToken("or", 1);
	} else {
		// printf("Error when trying to match the %s token with BEXPR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int btermParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",") || IS_TOKEN("or")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("not") || IS_TOKEN("string") || IS_TOKEN("(") || IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("BTERM_2", 0);
		pushToken("BFACTOR", 0);
	} else {
		// printf("Error when trying to match the %s token with BTERM\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int bterm2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",") || IS_TOKEN("or")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("and")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("BTERM_2", 0);
		pushToken("BFACTOR", 0);
		pushToken("and", 1);
	} else {
		// printf("Error when trying to match the %s token with BTERM_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int bfactorParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("not")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("BFACTOR", 0);
		pushToken("not", 1);
	} else if (IS_TOKEN("string") || IS_TOKEN("(") || IS_TOKEN("numValue")) {
		pop();
		pushToken("CEXPR", 0);
	} else {
		// printf("Error when trying to match the %s token with BFACTOR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int cexprParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("(") || IS_TOKEN("string") || IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("CEXPR_2", 0);
		pushToken("EXPR", 0);
	} else {
		// printf("Error when trying to match the %s token with CEXPR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int cexpr2ParseMacro(char* arrayString) {

	// start by looking for follow tokens
	if (IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN(")") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("CEXPR_2", 0);
		pushToken("EXPR", 0);
		pushToken("COMP", 0);
	} else {
		// printf("Error when trying to match the %s token with CEXPR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int exprParseMacro(char* arrayString) {

	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("(") || IS_TOKEN("numValue") || IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("EXPR_2", 0);
		pushToken("TERM", 0);
	} else {
		// printf("Error when trying to match the %s token with EXPR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int expr2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("+")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("EXPR_2", 0);
		pushToken("TERM", 0);
		pushToken("+", 1);
	} else if (IS_TOKEN("-")) {
		pop();
		pushToken("EXPR_2", 0);
		pushToken("TERM", 0);
		pushToken("-", 1);
	} else {
		// printf("Error when trying to match the %s token with EXPR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int termParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("(") || IS_TOKEN("numValue") || IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("TERM_2", 0);
		pushToken("FACTOR", 0);
	} else {
		// printf("Error when trying to match the %s token with TERM\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int term2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("*")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("TERM_2", 0);
		pushToken("FACTOR", 0);
		pushToken("*", 1);
	} else if (IS_TOKEN("/")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("TERM_2", 0);
		pushToken("FACTOR", 0);
		pushToken("/", 1);
	} else if (IS_TOKEN("%")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("TERM_2", 0);
		pushToken("FACTOR", 0);
		pushToken("%", 1);
	} else {
		// printf("Error when trying to match the %s token with TERM_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int factorParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-") || IS_TOKEN("*") || IS_TOKEN("/") || IS_TOKEN("%")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("FACTOR_2", 0);
		pushToken("ID", 0);
	} else if (IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("FACTOR_2", 0);
		pushToken("NUMBER", 0);
	} else if (IS_TOKEN("(")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("FACTOR_2", 0);
		pushToken(")", 1);
		pushToken("MEXPR", 0);
		pushToken("(", 1);
	} else {
		// printf("Error when trying to match the %s token with FACTOR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int factor2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-") || IS_TOKEN("*") || IS_TOKEN("/") || IS_TOKEN("%")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("(")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("FACTOR_2", 0);
		pushToken(")", 1);
		pushToken("EXPRSEQ", 0);
		pushToken("(", 1);
	} else {
		// printf("Error when trying to match the %s token with FACTOR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int exprseqParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("not") || IS_TOKEN("(") || IS_TOKEN("string") || IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("EXPRSEQ_2", 0);
		pushToken("BEXPR", 0);
	} else {
		// printf("Error when trying to match the %s token with EXPRSEQ\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int exprseq2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN(",")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("EXPRSEQ_2", 0);
		pushToken("BEXPR", 0);
		pushToken(",", 1);
	} else {
		// printf("Error when trying to match the %s token with EXPRSEQ_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int compParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN("(") || IS_TOKEN("string") || IS_TOKEN("numValue")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken(arrayString, 1);
	} else {
		// printf("Error when trying to match the %s token with COMP\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int varParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")") || IS_TOKEN(",") || IS_TOKEN(";") || IS_TOKEN("=")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("VAR_2", 0);
		pushToken("ID", 0);
	} else {
		// printf("Error when trying to match the %s token with VAR\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int var2ParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(")") || IS_TOKEN(",") || IS_TOKEN(";") || IS_TOKEN("=")) { // use strcmp on inputString and follow tokens 
		pop();
	} else if (IS_TOKEN("[")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken(")", 1);
		pushToken("EXPR", 0);
		pushToken("(", 1);
	} else {
		// printf("Error when trying to match the %s token with VAR_2\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int numberParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-") || IS_TOKEN("*") || IS_TOKEN("/") || IS_TOKEN("%") || IS_TOKEN("(")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("numValue")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("numValue", 1);
	} else {
		// printf("Error when trying to match the %s token with NUMBER\n", arrayString);
		return 1;
	}
	return 0;
} // */

// returns 0 upon success, 1 on unsuccessful match
int idParseMacro(char* arrayString) {
	
	// start by looking for follow tokens
	if (IS_TOKEN(".") || IS_TOKEN("fed") || IS_TOKEN(";") || IS_TOKEN("then") || IS_TOKEN("do") || IS_TOKEN(",") || IS_TOKEN("or") || IS_TOKEN("and") || IS_TOKEN("<") || IS_TOKEN(">") || IS_TOKEN("<=") || IS_TOKEN(">=") || IS_TOKEN("==") || IS_TOKEN("<>") || IS_TOKEN("]") || IS_TOKEN("fi") || IS_TOKEN("else") || IS_TOKEN("od") || IS_TOKEN(")") || IS_TOKEN("+") || IS_TOKEN("-") || IS_TOKEN("*") || IS_TOKEN("/") || IS_TOKEN("%") || IS_TOKEN("(") || IS_TOKEN("[") || IS_TOKEN("=")) { // use strcmp on inputString and follow tokens 
		pop();
		// not nullable
		return 1;
	} else if (IS_TOKEN("string")) { // the actual cases for stack pushes and such go here 
		pop();
		pushToken("string", 1);
	} else {
		// printf("Error when trying to match the %s token with NUMBER\n", arrayString);
		return 1;
	}
	return 0;
} // */


/* --- BEGIN ERROR MACRO FUNCTIONS --- */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int programErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"."};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int fdeclsErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "int", "double", "exp"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int fdecls2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "int", "double", "exp"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int fdecErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "int", "double", "exp"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int paramsErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {")", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int params2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {")", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int fnameErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"(", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int declarationsErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "fed"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int declarations2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "fed"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int declErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "if", "while", "print", "return", ";", "string", "fed"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int typeErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"string", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int varlistErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}// */

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int varlist2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int statementSeqErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", "fi", "else", "od", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int statementSeq2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", "fi", "else", "od", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int statementErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", "fi", "else", "od", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int statement2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", "fi", "else", "od", ";"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int mexprErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int mexpr2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int bexprErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int bexpr2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int btermErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int bterm2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int bfactorErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", "and", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int cexprErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", "and", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int cexpr2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", "and", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int exprErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int expr2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int termErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int term2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int factorErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int factor2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int exprseqErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int exprseq2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int compErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"then", "do", ".", "fed", ";", ",", "or", "and", ")", "fi", "else", "od", "(", "string", "numValue"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int varErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {")", ",", ";", "=", ".", "fed", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int var2ErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {")", ",", ";", "=", ".", "fed", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int numberErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", "(", ")", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}

// error check that matches a given string to whether or not error check succeeds
// returns 1 if the input string is in the synch set, otherwise returns 0
int idErrorMacro(char* inputString) {
	// synchronizing set
	char* synchSet[] = {"(", ".", "fed", ";", "then", "do", ",", "or", "and", "<", ">", "<=", ">=", "==", "<>", "+", "-", "*", "/", "%", ")", "=", "fi", "else", "od"};

	// check the set and return 1 if match is found
	for (int i = 0; i < (sizeof(synchSet)/sizeof(char*)); i++){
		if (!strcmp(inputString, synchSet[i])) return 1;
	}

	// if you've gotten here, then the token wasn't in the synch set
	return 0;
}