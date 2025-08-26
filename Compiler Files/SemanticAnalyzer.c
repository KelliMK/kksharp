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
#define MATCH_INPUT(str1) (!strcmp(inputString, str1))
#define TEMP_TYPE(str2) (!strcmp(tempSymbol->symbolType, str2))
#define TEMP_NAME(str3) (!strcmp(tempSymbol->symbolName, str3))
#define TEMP_DATA_TYPE(str4) (!strcmp(tempSymbol->symbolDataType, str4))
#define SET_TEMP_DATA_TYPE(str5) (strcpy(tempSymbol->symbolDataType, str5))

/* --- BEGIN GLOBAL VARIABLES --- */

// lists and stack
struct kkSymbolDoubleLinkedList globalSymbolList; // global symbol list. This might get big but I don't care right now, I'll fix it later if need be
struct kkSymbolDoubleLinkedList varSymbolList; // a smaller list for unique vars, params, and functions
struct kkSymbolStack globalStack; // global symbol stack for semantic analysis

// flags
bool panicFlag = 0;	// if this is 1, then an error has happened
bool outputFlag = 0;// if this is 1, then we have put some output on the _PossibleVarsAndFunctions.txt file

// file pointer for error logging
FILE* errorFP;
FILE* tableFilePtr;

/* --- BEGIN FUNCTION PROTOTYPES --- */

struct kkSymbolDoubleLinkedList* addToListSem(struct kkSymbolDoubleLinkedList* addList, struct kkSymbol* addSym);
void analyseLiterals(FILE *varPtr);
void AnalyseSemantics(FILE *inputPtrSem, FILE *tokenPtrSem, FILE *errorPtrSem, FILE *varPtr, FILE *tableFP);
int assignmentCheck();
struct kkSymbolDoubleLinkedList* checkOutTables(struct kkSymbolTable* currTable, struct kkSymbol* currSymbol, bool decl);
struct kkSymbol* cloneSymbol(struct kkSymbol* symbolToAssignTo, struct kkSymbol* symbolToDuplicate);	// does not assign above and below pointers
struct kkSymbolTable* decreaseScope(struct kkSymbolTable* currTable);
void fillSymbolList(FILE *tokenFile);
void fillVarSymbolList(FILE *varPtr);
void freeDLL(struct kkSymbolDoubleLinkedList* deadDLL);
void freeTable(struct kkSymbolTable* deadTable);
void getRidOfIDMe();	// basically this cleans up after getSymbolType
char* getSymbolType(char* inputString);
struct kkSymbolTable* increaseScope(struct kkSymbolTable* currTable);
void negativeSemCheck();
struct kkSymbolDoubleLinkedList* newDLL();
struct kkSymbol* newSymbol();
struct kkSymbolTable* newTable();
void panicModeSem(int errorCode, struct kkSymbol* optionalSym);
int paramCheck();
char* peakSem();
void popStackSem();
void printTableOutput(struct kkSymbol* tempSymbol, int currScope);	// outputting function
void pushStackSem(char* inputName);
int scopeCheck();
void setMathDataTypes(); // for mathematical grammar rules

/* --- BEGIN FUNCTIONS --- */

// main function of this file. Shouldn't output shit besides errors
void AnalyseSemantics(FILE *inputPtrSem, FILE *tokenPtrSem, FILE *errorPtrSem, FILE *varPtr, FILE *tableFP) {

	// rewind the token file list, as that is what we'll be using for our tables
	rewind(tokenPtrSem);

	// set our global file pointers
	errorFP = errorPtrSem;
	tableFilePtr = tableFP;

	// rewind varPtr for proper use in fillVarSymbolList()
	// then call fillVarSymbolList()
	rewind(varPtr);
	fillVarSymbolList(varPtr);

	
	// first pass through the token file
	fillSymbolList(tokenPtrSem);
	getRidOfIDMe();

	// rewind pointer
	rewind(tokenPtrSem);

	// call analyseLiterals to set the values and types of literals
	analyseLiterals(varPtr);

	// adjust for negative values
	negativeSemCheck();

	// set datatypes for literals
	setMathDataTypes();

	// check proper assignments
	assignmentCheck();

	// check parameters
	paramCheck();

	// check scopes
	scopeCheck();

	// debug
	// simple test for PTest1.cp
	/*
	printf("PTest1.cp check:\n");
	printf("This should be -6.540487312e-120: %s\n", globalSymbolList.rear->above->above->symbolName);
	printf("This should be literal: %s\n", globalSymbolList.rear->above->above->symbolType);	
	printf("This should be exp: %s\n", globalSymbolList.rear->above->above->symbolDataType);
	printf("This should be \"ii\": %s\n", varSymbolList.front->paramArray); 
	// */

	// simple test for any generic .cp file varSymbolList
	/*
	struct kkSymbol* debugSym1 = varSymbolList.front;
	printf("varSymbolList start:\n\n");
	for (int i = 0; i < varSymbolList.count; i++) {
		printf("Symbol %d name: \"%s\"\n", i, debugSym1->symbolName);
		printf("type: %s\n", debugSym1->symbolType);
		if (!strcmp(debugSym1->symbolType, "func")) printf("paramArray: %s\n", debugSym1->paramArray);
		printf("dataType: %s\nLine Number: %d\n\n", debugSym1->symbolDataType, debugSym1->lineNum);
		debugSym1 = debugSym1->below;
	} 
	// */
	
	// simple test for any generic .cp file globalSymbolList
	/*
	struct kkSymbol* tempSymbol = globalSymbolList.front;
	printf("globalSymbolList start:\n\n");
	for (int i = 0; i < globalSymbolList.count; i++) {
		printf("Symbol %d name: \"%s\"\n", i, tempSymbol->symbolName);
		printf("Initial Scope: %d\n", tempSymbol->initScope);
		printf("type: %s\n", tempSymbol->symbolType);
		if (TEMP_TYPE("func")) printf("paramArray: %s\n", tempSymbol->paramArray);
		printf("dataType: %s\nLine Number: %d\n\n", tempSymbol->symbolDataType, tempSymbol->lineNum);
		tempSymbol = tempSymbol->below;
	}
	// */
}

void analyseLiterals(FILE *varPtr) {
	// create a pointer that begins by pointing at the front of our global list
	struct kkSymbol* tempSymbol = globalSymbolList.front;

	// while we haven't hit the end of our list
	while (strcmp(tempSymbol->symbolName, ".") != 0) {

		// if the currently pointed to symbol is of "literal" type
		if (TEMP_TYPE("literal")) {

			// if the first character is a digit
			if (isdigit(tempSymbol->symbolName[0])) {
				// assume at first that it is an integer
				strcpy(tempSymbol->symbolDataType, "int");

				// then scan each character in the literal
				for (int i = 0; i < strlen(tempSymbol->symbolName); i++) {
					// decimals can't come after e declarations, so if we encounter a decimal then declare the symbolDataType to be a double
					if (tempSymbol->symbolName[i] == '.') strcpy(tempSymbol->symbolDataType, "double");

					// if we hit an 'e' or 'E' character, then declare the symbolDataType to be an exp
					if (tempSymbol->symbolName[i] == 'e' || tempSymbol->symbolName[i] == 'E') strcpy(tempSymbol->symbolDataType, "exp");
				}	
			}
		}
		// need to iterate tempSymbol or you'll get caught in an infinite loop!!!
		tempSymbol = tempSymbol->below;
	}
}	// */

// code recycled from SyntaxAnalyzer.c -> fillTokenArray
// Fills up globalSymbolList by reading the lexical token stream
void fillSymbolList(FILE * tokenFile) {
	/* --- Function Variables --- */
	struct kkSymbol* symbolPtr;	// points to the current token
	char currChar = fgetc(tokenFile);	// character pointer to given file
	char tempString[BUFFER_SIZE];	// temporary string for the symbol
	bool exitFlag = false;	// exit boolean for the while loop

	// debug
	//printf("variables declared\n\n");	

	/* --- Function loop --- */
	while (!exitFlag) {
		if (currChar == '"') {

			// get a new symbol from newSymbol();
			symbolPtr = newSymbol();

			// debug
			// printf("\nnew loop\n");
			
			// zero out tempString completely
			size_t stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// this block sets the new kkToken's tokenLexeme value
			currChar = fgetc(tokenFile);	// get the first literal value character
			while (currChar != '"') {
				strcat(tempString, &currChar);	// get the symbolType values
				currChar = fgetc(tokenFile);
			}

			// debug
			// printf("tempString is now %s\n", tempString);

			// put the proper symbol type in
			strcpy(symbolPtr->symbolType, getSymbolType(tempString));
			strcpy(symbolPtr->symbolName, tempString);
			
			// debug statement
			// printf("symbolPtr->symbolType is %s\nsymbolPtr->symbolName is %s\n", symbolPtr->symbolType, symbolPtr->symbolName);	

			// zero out tempString completely
			stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// iterate to the first digit of tableValue
			currChar = fgetc(tokenFile);
			while (currChar != '"') currChar = fgetc(tokenFile);
			currChar = fgetc(tokenFile);

			// zero out tempString completely
			stmtLen = strlen(tempString);
			memset(tempString, 0, stmtLen);

			// this block skips over tableValue
			while (currChar != '"') {
				currChar = fgetc(tokenFile);
			}

			// iterate to the first digit of lineNum
			currChar = fgetc(tokenFile);
			while (currChar != '"') currChar = fgetc(tokenFile);
			currChar = fgetc(tokenFile);

			// this block gets and sets the lineNum
			while (currChar != '"') {
				strcat(tempString, &currChar);
				currChar = fgetc(tokenFile);
			}
			symbolPtr->lineNum = atoi(tempString);

			// debug
			//printf("lineNum is %d\n", symbolPtr->lineNum);	

			// needed for proper looping
			currChar = fgetc(tokenFile); 

			// insert new symbol into global list
			if (globalSymbolList.count == 0) {
				globalSymbolList.front = symbolPtr;
				globalSymbolList.rear = symbolPtr;
				globalSymbolList.count += 1;
			} else {
				globalSymbolList.rear->below = symbolPtr;
				symbolPtr->above = globalSymbolList.rear;
				globalSymbolList.rear = symbolPtr;
				globalSymbolList.count += 1;
			}

			if (strcmp(symbolPtr->symbolName, ".") == 0) exitFlag = true;



			// debug statement
			/*
			// add symbol to varSymbolList
		if (varSymbolList.count == 0) {
			varSymbolList.front = symbolPtr;
			varSymbolList.rear = symbolPtr;
		} else {
			symbolPtr->above = varSymbolList.rear;
			varSymbolList.rear->below = symbolPtr;
			varSymbolList.rear = symbolPtr;
		}

		// iterate count
		varSymbolList.count++;
			printf("Symbol  name: \"%s\"\n", symbolPtr->symbolName);
			printf("Initial Scope: %d\n", symbolPtr->initScope);
			printf("type: %s\n", symbolPtr->symbolType);
			if (TEMP_TYPE("func")) printf("paramArray: %s\n", symbolPtr->paramArray);
			printf("dataType: %s\nLine Number: %d\n\n", symbolPtr->symbolDataType, symbolPtr->lineNum);
			// */
		} else {
			if (currChar == EOF) {
				exitFlag = true;
			} else {
				currChar = fgetc(tokenFile);
			}
		}
	}
}

// Fills up the varSymbolList by reading the "_PossibleVarsAndFunctions.txt" file
// if you modify this function, be very careful not to fuck it up. Slight adjustments might cause infinite loops
// Big function length
void fillVarSymbolList(FILE *varPtr) {
	char tempChar = fgetc(varPtr);
	struct kkSymbol* tempSymbol;
	struct kkSymbol* funcSymbol;
	struct kkSymbol* auxSymbol;
	char tempString[] = "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
	int counter = 0;	// for setting tempString easily
	int maxArgs = 0;	// flag for if a function was found
	int paramCount = 0;	// int count of parameters, used as an aux value before "// PROPER USE PARAMCOUNT"
	bool paramFlag = 0;

	// go through the title line "Functions and Variables:"
	while (tempChar != '\n') tempChar = fgetc(varPtr);
	
	// get the first character of the first var/func/param
	tempChar = fgetc(varPtr);
	tempChar = fgetc(varPtr);

	// while loop that is used to properly find the max amount of parameters for a function
	// ends when we hit the end of the file
	while (!feof(varPtr)) {
		// now let's go to the second quotation mark
		// and then get to the juicy bit that we actually want
		while (tempChar != '"') {
			tempChar = fgetc(varPtr);
		}
		tempChar = fgetc(varPtr);
		tempChar = fgetc(varPtr);
		tempChar = fgetc(varPtr);

		// this if statement properly sets maxArgs using paramCount as a counter
		if (tempChar == 'V' || tempChar =='F') {
			paramCount = 0;
		} else if (tempChar =='P') {
			paramCount = paramCount + 1;
			if (paramCount > maxArgs) maxArgs = paramCount;
		}

		// debug
		//printf("tempChar is %c, paramCount is %d, and maxArgs is %d\n", tempChar, paramCount, maxArgs);

		// go to the end of the current line
		while (tempChar != '\n') tempChar = fgetc(varPtr);
		
		// get the first character of the var/func/param, or the EOF
		tempChar = fgetc(varPtr);
		tempChar = fgetc(varPtr);
	}

	// debug
	//printf("Max function parameters in this file is %d parameters.\n", maxArgs);

	// housekeeping before going into second prominent while loop 
	rewind(varPtr);
	paramCount = 0;
	tempChar = fgetc(varPtr); // without this the next while loop won't trigger

	// get to the first character for var/param/func symbolName
	while (tempChar != '"') tempChar = fgetc(varPtr);
	tempChar = fgetc(varPtr); 

	// PROPER USE PARAMCOUNT
	// while loop that properly sets our unique variables, parameters, and functions
	while (!feof(varPtr)) {
		// get new symbol for tempSymbol
		tempSymbol = newSymbol();
		
		// insert the quoted string into tempString for symbolName
		while (tempChar != '"') {
			tempString[counter] = tempChar;
			tempChar = fgetc(varPtr);
			counter += 1;	// iterate counter
		}
		strcat(tempSymbol->symbolName, tempString); // inserts tempString into the symbolName
		counter = 0; // reset counter
		
		// debug
		//printf("SymbolName: %s\n", tempSymbol->symbolName);

		// reset temp
		memset(tempString, 0, 32);

		// iterate to first letter of symbolType
		for (int i = 0; i < 3; i++) tempChar = fgetc(varPtr);

		// If the symbolType is var
		if (tempChar == 'V') {
			// set the symbolType to var
			strcat(tempSymbol->symbolType, "var");
			
			// reset paramCount
			paramCount = 0;

		// If the symbolType is param
		} else if (tempChar == 'P') {
			// set the symbolType to param
			strcat(tempSymbol->symbolType, "param");
			paramFlag = 1;

		// If the symbolType is func
		} else if (tempChar == 'F') {
			// set the symbolType to func
			strcat(tempSymbol->symbolType, "func");

			// reset paramCount and set funcSymbol
			paramCount = 0;
			funcSymbol = tempSymbol;
		}
		memset(tempString, 0, 32);

		// iterate to dataType
		while (tempChar != '"') tempChar = fgetc(varPtr);

		// needed so we don't insert a quotation into the symbolDataType
		tempChar = fgetc(varPtr); 
		
		// insert the quoted string into tempString for symbolDataType
		while (tempChar != '"') {
			tempString[counter] = tempChar;
			tempChar = fgetc(varPtr);
			counter += 1;
		}
		counter = 0;
		strcat(tempSymbol->symbolDataType, tempString); // insert tempString into the symbolDataType

		// debug
		//printf("SymbolDataType: %s\n", tempSymbol->symbolDataType);

		// now that we have the symbolDataType, we just gotta set the paramArrays in our functions properly
		if (TEMP_TYPE("param")) {
			// insert the proper character for parameter checks
			if (TEMP_DATA_TYPE("double")) funcSymbol->paramArray[paramCount] = 'd';
			if (TEMP_DATA_TYPE("exp")) funcSymbol->paramArray[paramCount] = 'e';
			if (TEMP_DATA_TYPE("int")) funcSymbol->paramArray[paramCount] = 'i';

			// iterate paramCount
			paramCount += 1;
		}

		// reset tempString
		memset(tempString, 0, 32);

		// needed for proper looping to next symbolName
		for (int i = 0; i < 4; i++) tempChar = fgetc(varPtr); 

		// add symbol to varSymbolList
		if (varSymbolList.count == 0) {
			varSymbolList.front = tempSymbol;
			varSymbolList.rear = tempSymbol;
		} else {
			tempSymbol->above = varSymbolList.rear;
			varSymbolList.rear->below = tempSymbol;
			varSymbolList.rear = tempSymbol;
		}

		// iterate count
		varSymbolList.count++;

	}
}

// code partially recycled from SyntaxAnalyzer.c
// called by fillSymbolList()
// just a big if statement for getting the proper symbolTypes for literals and keywords
char* getSymbolType(char* inputString) {
	// if the lexeme is a keyword
	if (MATCH_INPUT(".") || MATCH_INPUT("def") || MATCH_INPUT("fed") || MATCH_INPUT("int") || MATCH_INPUT("double") || MATCH_INPUT("exp") || MATCH_INPUT("if") || MATCH_INPUT("then") || MATCH_INPUT("else") || MATCH_INPUT("fi") || MATCH_INPUT("while") || MATCH_INPUT("do") || MATCH_INPUT("od") || MATCH_INPUT("print") || MATCH_INPUT("return") || MATCH_INPUT("or") || MATCH_INPUT("and") || MATCH_INPUT("not")) {
		return "keyword";
	} else {
		// if the lexeme is a number value or a punctuation
		if (isdigit(*inputString) || ispunct(*inputString)) {
			return "literal";

		// if the symbol is a variable, parameter, or func 
		// we'll let getRidOfIDMe() clean up the mess
		} else if (isalpha(*inputString)) {
			return "idMe";
		} 
	}
	return "errVal";
}

// gets rid of the messes made by getSymbolType()
// this is why the "VariablesAndFunctions.txt" file exists
void getRidOfIDMe() {

	// variables
	// lastFunc and FuncFlag are for setting parameters on a function symbol
	struct kkSymbol* tempSymbol = globalSymbolList.front;
	struct kkSymbol* lastFunc;	// points to the previous symbol with "function" type
	struct kkSymbol* varChecker;	// for checking varSymbolList
	struct kkSymbol* ptrUp;
	struct kkSymbol* ptrDown;
	int currentScope = 1;	// for the current scope?
	bool errorFlag;	// 

	// we're just getting rid of that pesky "idMe" symbolType
	while (!TEMP_NAME(".")) {

		// if tempSymbol's symbolType is idMe
		if (TEMP_TYPE("idMe")) {

			// point varChecker at the front of varSymbolList
			varChecker = varSymbolList.front;

			// set errorFlag appropriately
			errorFlag = 1;

			// for loop to go through varSymbolList
			for (int i = 0; i < varSymbolList.count; i++) {
				if (TEMP_NAME(varChecker->symbolName)) break;
				varChecker = varChecker->below;
			}
			ptrUp = tempSymbol->above;
			ptrDown = tempSymbol->below;
			cloneSymbol(tempSymbol, varChecker);
			if (TEMP_TYPE("func")) strcpy(tempSymbol->paramArray, varChecker->paramArray);
			tempSymbol->above = ptrUp;
			tempSymbol->below = ptrDown;
		}

		// move tempSymbol forward in the list
		tempSymbol = tempSymbol->below;
	}
}

// code partially recycled from SyntaxAnalyzer.c
// adjusts properly for negative Symbols
void negativeSemCheck() {
	// function variables
	struct kkSymbol* tempSymbol = globalSymbolList.front->below;	// pointer to symbol to check
	struct kkSymbol* helper;
	char tempString[32] = "\0";	// tempString for proper setting of new negative values
	int stmtLen = 0;	// integer for adjusting symbolName in next token

	// while we haven't hit the end of the globalSymbolList
	while (strcmp(tempSymbol->symbolName, ".") && tempSymbol != NULL) {

		// if the current element is a minus sign,
		if (!strcmp(tempSymbol->symbolName, "-")) {

			// the element after it is a numerical literal
			if (!strcmp(tempSymbol->below->symbolType, "literal") && isdigit(tempSymbol->below->symbolName[0])) {

				// and the element before it isn't a numerical value, 
				// ()
				// variable, 
				// (!!strcmp(tempSymbol->above->symbolType, "var") && !!strcmp(tempSymbol->above->symbolType, "param"))
				// or closing parenthesis,
				// 
				// (this is a nasty if statement)
				if ((!!strcmp(tempSymbol->above->symbolType, "var") && !!strcmp(tempSymbol->above->symbolType, "param")) && (!!strcmp(tempSymbol->above->symbolDataType, "int") && !!strcmp(tempSymbol->above->symbolDataType, "double") && !!strcmp(tempSymbol->above->symbolDataType, "exp")) && isdigit(tempSymbol->below->symbolName[0]) && (tempSymbol->above->symbolName[0] != ')')) {	 
						
					// set the symbolName in the next "node" to the proper value
					strcat(tempString, "-");
					strcat(tempString, tempSymbol->below->symbolName);
					stmtLen = strlen(tempSymbol->below->symbolName);
					memset(tempSymbol->below->symbolName, 0, stmtLen);
					strcat(tempSymbol->below->symbolName, tempString);

					// reset tempString and stmtLen
					stmtLen = strlen(tempString);
					memset(tempString, 0, stmtLen);
					stmtLen = 0;

					// then decrement the number of elements in globalSymbolList,
					globalSymbolList.count -= 1;

					// tidy things up so our "-" symbol disappears,
					tempSymbol->above->below = tempSymbol->below;
					tempSymbol->below->above = tempSymbol->above;

					// assign helper
					helper = tempSymbol->below;

					// free tempSymbol links
					tempSymbol->below = NULL;
					tempSymbol->above = NULL;

					// reassign tempSymbol
					tempSymbol = helper;
				}
			}
		}

		// iterate tempSymbol "forward"
		tempSymbol = tempSymbol->below;
	}
	return;
}// */

// another big switch statement. This one is for our mathematical grammar
void setMathDataTypes(){
	// variables. const chars are datatypes for non-numerical symbols
	struct kkSymbol* tempSymbol = globalSymbolList.front;
	const char* comp = "comp";
	const char* mathOp = "mathOp";
	const char* delimiter = "bound";
	const char* assignment = "assign";
	const char* lparen = "lparen";
	const char* rparen = "rparen";
	const char* statEnd = "endLine";

	// just kind of a big switch statement. Can't escape them I guess
	while (!TEMP_NAME(".")) {
		if (TEMP_NAME("=")) {
			SET_TEMP_DATA_TYPE(assignment);
		} else if (TEMP_NAME(",")) {
			SET_TEMP_DATA_TYPE(delimiter);
		} else if (TEMP_NAME("(")) {
			SET_TEMP_DATA_TYPE(lparen);
		} else if (TEMP_NAME(")")) {
			SET_TEMP_DATA_TYPE(rparen);
		} else if (TEMP_NAME(";")) {
			SET_TEMP_DATA_TYPE(statEnd);
		} else if (TEMP_NAME("+") || TEMP_NAME("-") || TEMP_NAME("/") || TEMP_NAME("*") || TEMP_NAME("%")) {
			SET_TEMP_DATA_TYPE(mathOp);
		} else if (TEMP_NAME("==") || TEMP_NAME("<>") || TEMP_NAME("<=") || TEMP_NAME(">=") || TEMP_NAME("<") || TEMP_NAME(">")) {
			SET_TEMP_DATA_TYPE(comp);
		}

		// let's move down!
		tempSymbol = tempSymbol->below;
	}
}

// needs reworking
// this is the main output function, and damn it's been a long time coming
void printTableOutput(struct kkSymbol* tempSymbol, int currScope) {
	int newScope = 0;

	if (TEMP_NAME("def") || TEMP_NAME("while") || TEMP_NAME("if") || TEMP_NAME("else")) newScope = 1;
	if (TEMP_NAME("fed") || TEMP_NAME("od") || TEMP_NAME("fi")) newScope = -1;

	// header for output file
	if (outputFlag == 0) {
		fprintf(tableFilePtr, "Table Output File:\n\n");
		outputFlag = 1;
	}

	// tabs for readability by scope
	for (int i = 0; i < currScope; i++) fprintf(tableFilePtr, "\t");

	// debug
	//printf("tempSymbol->symbolType is %s\ntempSymbol->symbolName is %s\n\n", tempSymbol->symbolType, tempSymbol->symbolName);

	// if symbol is a literal
	if (TEMP_TYPE("literal")){
		// print that shit
		fprintf(tableFilePtr, "<Line: %d. Lexeme: \"%s\". Type: %s. Data Type: %s.>\n", tempSymbol->lineNum, tempSymbol->symbolName, tempSymbol->symbolType, tempSymbol->symbolDataType);

	// if symbol is a keyword
	} else if (TEMP_TYPE("keyword")) {
		// print that shit
		fprintf(tableFilePtr, "<Line: %d. Lexeme: \"%s\". Type: %s. New Scope: %d.>\n", tempSymbol->lineNum, tempSymbol->symbolName, tempSymbol->symbolType, currScope + newScope);	

	// if symbol is a variable
	} else if (TEMP_TYPE("var")) {
		// print that shit
		fprintf(tableFilePtr, "<Line: %d. Lexeme: \"%s\". Type: variable. Data Type: %s.>\n", tempSymbol->lineNum, tempSymbol->symbolName, tempSymbol->symbolDataType);

	} else if (TEMP_TYPE("param")) {
		// print that shit
		fprintf(tableFilePtr, "<Line: %d. Lexeme: \"%s\". Type: parameter. Data Type: %s.>\n", tempSymbol->lineNum, tempSymbol->symbolName, tempSymbol->symbolDataType);

	// if the 
	} else if (TEMP_TYPE("func")) {
		fprintf(tableFilePtr, "<Line: %d. Lexeme: \"%s\". Type: function. Number of Parameters: %lu. Return Type: %s. Param Types: ", tempSymbol->lineNum, tempSymbol->symbolName, strlen(tempSymbol->paramArray), tempSymbol->symbolDataType);
		if (strlen(tempSymbol->paramArray) == 0) {
			fprintf(tableFilePtr, "None");
		} else {
			if (tempSymbol->paramArray[0] == 'd') fprintf(tableFilePtr, "double");
			if (tempSymbol->paramArray[0] == 'e') fprintf(tableFilePtr, "exp");
			if (tempSymbol->paramArray[0] == 'i') fprintf(tableFilePtr, "int");
			for (int i = 1; i < strlen(tempSymbol->paramArray); i++) {
				if (tempSymbol->paramArray[i] == 'd') fprintf(tableFilePtr, ", double");
				if (tempSymbol->paramArray[i] == 'e') fprintf(tableFilePtr, ", exp");
				if (tempSymbol->paramArray[i] == 'i') fprintf(tableFilePtr, ", int");
			}
		}
		fprintf(tableFilePtr, ".>\n");
	}

	// iterate tempSymbol "forward"
	tempSymbol = tempSymbol->below;
}

void panicModeSem(int errorCode, struct kkSymbol* optionalSym) {
	if (panicFlag == 0) {
		panicFlag = 1;
		fprintf(errorFP, "Semantic Analysis Errors:\n");
	}

	switch (errorCode) {
	case 1:
		// error on stack pop
		fprintf(errorFP, "Critical Semantic Error: Error encountered when trying to match symbol %s within its proper scope upon encountering %s on line %d\n", globalStack.top->symbolName, optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 2:
		// undeclared function or variable
		fprintf(errorFP, "Critical Semantic Error: Undeclared %s \"%s\" encountered on line %d\n", optionalSym->symbolType, optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 3:
		// declaration in wrong scope
		fprintf(errorFP, "Semantic Error: Function \"%s\" declared inside another function on line %d. Not legal in KKSharp.\n", optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 4:
		// improper left operator
		fprintf(errorFP, "Semantic Error: Assignment via \"%s\" on line %d must be on a single term. Your left hand operator is too verbose.\n", optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 5:
		// upcasting on assignment
		fprintf(errorFP, "Semantic Error: Operator %s on line %d would require upcasting of left hand operator.\n", optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 6:
		// improper math term
		fprintf(errorFP, "Semantic Error: Symbol %s on line %d is not a valid right hand operator.\n", optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 7:
		// improper parameters
		fprintf(errorFP, "Semantic Error: Function %s on line %d has a parameter with improper type.\n", optionalSym->symbolName, optionalSym->lineNum);
		break;
	case 8:
		// number of parameters doesn't match
		
		break;
	case 9:
		// improper return type

	}

	return;
}

// checks if assignment is valid
// returns 1 on success, and 0 on failure
// Failure throws panicMode()
int assignmentCheck() {
	struct kkSymbol* tempSymbol = globalSymbolList.front;
	char ceilingType[] = "\0\0\0\0\0\0\0\0";
	struct kkSymbolStack* opStack;
	int funcFlag = 0;

	while (!TEMP_NAME(".")) {

		// if we've hit an assignment statement
		if (TEMP_NAME("=")) {
			// check that our left side is a single variable term
			// also jesus christ this statement
			if ((!strcmp(tempSymbol->above->symbolType, "param") || !strcmp(tempSymbol->above->symbolType, "var")) && (!strcmp(tempSymbol->above->above->symbolName, "then") || !strcmp(tempSymbol->above->above->symbolName, "else") || !strcmp(tempSymbol->above->above->symbolName, ";"))) {
				// assign ceilingType for use in error checking
				strcpy(ceilingType, tempSymbol->above->symbolDataType);

				// this function is just filled with monsterous shit
				while (!TEMP_NAME(";") && !TEMP_NAME("else") && !TEMP_NAME("fi")) {

					// look upon this and despair, for it works
					if (funcFlag == 0) {
						if (!strcmp(ceilingType, "int") && (TEMP_DATA_TYPE("exp") || TEMP_DATA_TYPE("double"))) {
							panicModeSem(5, tempSymbol); 
						} else if (!strcmp(ceilingType, "double") && TEMP_DATA_TYPE("double")) {
							panicModeSem(5, tempSymbol); 
						} else if (!TEMP_TYPE("var") && !TEMP_TYPE("param") && !TEMP_TYPE("func") && !TEMP_DATA_TYPE("lparen") && !TEMP_DATA_TYPE("rparen") && !TEMP_DATA_TYPE("mathOp") && !TEMP_NAME("=")) {
							panicModeSem(6, tempSymbol);
						} 
					} else {
						if (TEMP_DATA_TYPE("lparen")) funcFlag += 1;
						if (TEMP_DATA_TYPE("rparen")) funcFlag -= 1;
					}
					if (TEMP_TYPE("func") && !funcFlag) funcFlag = 1;
					// move forward or be infinite
					tempSymbol = tempSymbol->below;
				}
			} else {
				panicModeSem(4, tempSymbol);
			}
		}

		// move forward or be infinite
		tempSymbol = tempSymbol->below;
	}
}

// variable scope check, if a variable is not declared then that is a critical failure and function returns without anything else done
int scopeCheck() {
	// function variables
	struct kkSymbol* tempSymbol = globalSymbolList.front;	// we'll be going through our file via symbols
	struct kkSymbolTable* currTable = newTable();	// Get a new table going
	int currScope = 0;
	bool defFlag = 0;
	bool declareFlag = 0;

	// function code

	// set currTable's scope to 0
	currTable->tableScope = 0;

	while (!!strcmp(tempSymbol->symbolName, ".")) {

		// set tempSymbol->symbolScope to the current scope regardless of what tempSymbol is
		tempSymbol->symbolScope = currScope;

		// if tempSymbol is "def" 
		if (TEMP_NAME("def")) {

			// and scope isn't global
			if (currScope != 0) {
				panicModeSem(3, tempSymbol);
				return 1;
			}
			// otherwise push it onto the stack 
			pushStackSem("def");
			// and throw defFlag for function declaration
			defFlag = 1;

		// if tempSymbol is "while", 
		} else if (TEMP_NAME("while")) {
			// push it onto the stack, 
			pushStackSem("while");
			// increase scope, 
			currScope += 1;
			// and create a new table for currTable
			currTable = increaseScope(currTable);
		} else if (TEMP_NAME(";")) {
			declareFlag = 0;

		// if tempSymbol is "if", 
		} else if (TEMP_NAME("if")) {
			// push it onto the stack, 
			pushStackSem("if");

			// increase scope, 
			currScope += 1;
			
			// and create a new table for currTable
			currTable = increaseScope(currTable);

		// if tempSymbol is "else"
		} else if (TEMP_NAME("else")) {
			currScope -= 1;
			currTable = decreaseScope(currTable);
			printTableOutput(tempSymbol, currScope);
			currScope += 1;
			currTable = increaseScope(currTable);

		// if tempSymbol is "("
		} else if (TEMP_NAME("(")) {
			// and defFlag == 1
			if (defFlag) {
				// set defFlag to zero
				defFlag = 0;

				// create a new table and set it properly.
				currTable = increaseScope(currTable);

				// increase currScope
				currScope += 1;
			}
			// Finally push "(" onto the stack, regardless of defFlag
			pushStackSem("(");

		// if tempSymbol is ")", 
		} else if (TEMP_NAME(")")) {
			// and "(" isn't on the top of the stack
			if (!!strcmp(peakSem(), "(")) {
				// throw panicMode for critical error
				panicModeSem(1, tempSymbol);
				// and return 1.
				return 1;
			} 
			// Otherwise, pop from the top of the stack.
			popStackSem();


		// if tempSymbol is "fed", 
		} else if (TEMP_NAME("fed")) {
			// check the top of the stack for "def"
			if (!!strcmp(peakSem(), "def")) {
				// if "def" isn't there throw panicMode and return critical error.
				panicModeSem(1, tempSymbol);
				return 1;
			} 
			// Otherwise if "def" is there 
			// decrease scope,
			currScope -= 1;
			// set currTable properly
			currTable = decreaseScope(currTable);
			// pop from top of stack
			popStackSem();

		// if tempSymbol is "od", 
		} else if (TEMP_NAME("od")) {
			// check the top of the stack for "while"
			if (!!strcmp(peakSem(), "while")) {
				// if "while" isn't there throw panicMode and return critical error.
				panicModeSem(1, tempSymbol);
				return 1;
			} 
			// Otherwise if "while" is there 
			// decrease scope,
			currScope -= 1;
			// set currTable properly
			currTable = decreaseScope(currTable);
			// pop from top of stack
			popStackSem();

		// if tempSymbol is "fi", 
		} else if (TEMP_NAME("fi")) {
			// check the top of the stack for "if"
			if (!!strcmp(peakSem(), "if")) {
				// if "if" isn't there throw panicMode and return critical error.
				panicModeSem(1, tempSymbol);
				return 1;
			} 
			// Otherwise if "if" is there 
			// decrease scope,
			currScope -= 1;
			// set currTable properly
			currTable = decreaseScope(currTable);
			// pop from top of stack
			popStackSem();

		// if tempSymbol is a var, param, or func:
		} else if (TEMP_TYPE("var") || TEMP_TYPE("param") || TEMP_TYPE("func")) {

			// if declareFlag xor defFlag
			if ((declareFlag && !defFlag) || (!declareFlag && defFlag)) {
				// use checkOutTables with decl 1 to check and set tempSymbol properly
				currTable->dataList = checkOutTables(currTable, tempSymbol, 1);
				tempSymbol->initScope = currTable->dataList->rear->initScope;
				tempSymbol->refScope = currTable->dataList->rear->refScope;

			// else if declareFlag AND defFlag
			} else if (declareFlag && defFlag) {
				// you should never get this output
				printf("Don't know how you got here, friend\nYou shouldn't be able to have a function declaration and a variable declaration at the same time\n");
				return 1;
			// else 
			} else {
				// use checkOutTables with decl 0 to check and set tempSymbol properly
				currTable->dataList = checkOutTables(currTable, tempSymbol, 0);
				tempSymbol->initScope = currTable->dataList->rear->initScope;
				tempSymbol->refScope = currTable->dataList->rear->refScope;

				// if tempSymbol->initScope == -2, then throw panicMode in mode 2
				//if (tempSymbol->initScope == -2) return 1;
			}
		} else if (TEMP_NAME("int") || TEMP_NAME("double") || TEMP_NAME("exp")) {
			if (!defFlag) declareFlag = 1;
		}

		// make new symbol
		/*struct kkSymbol* pushSymbol = newSymbol();
		pushSymbol = cloneSymbol(pushSymbol, tempSymbol);
		addToListSem(currTable->dataList, pushSymbol);*/

		if (!TEMP_NAME("else")) printTableOutput(tempSymbol, currScope);
		
		// debug
		// printf("Current Symbol: %s\n", tempSymbol->symbolName);

		// end loop by pointing at the next global symbol
		tempSymbol = tempSymbol->below;
	}
}

int paramCheck(){
	struct kkSymbol* tempSymbol = globalSymbolList.front;	// we'll be going through our file via symbols
	struct kkSymbol* auxSymbol;
	char tempType = '\0';

	while (tempSymbol != NULL) {
		if (TEMP_TYPE("func")) {
			// if this isn't a function declaration
			if (!!strcmp(tempSymbol->above->symbolName, "int") && !!strcmp(tempSymbol->above->symbolName, "double") && !!strcmp(tempSymbol->above->symbolName, "exp")) {
				// point auxSymbol at the start of our first parameter
				auxSymbol = tempSymbol->below->below;
				// a "stack" for parentheses, with a left parenthesis added already
				unsigned int i = 1;
				// count through parameter types via iteration
				unsigned int j = 1;
				while (i > 0 && auxSymbol != NULL) {
					if (j > strlen(tempSymbol->paramArray)) {
						panicModeSem(8, tempSymbol); 
						break;
					}
					// hit left parenthesis
					if (auxSymbol->symbolDataType[0] == 'l') {
						i += 1;
					
					// hit right parenthesis
					} else if (auxSymbol->symbolDataType[0] == 'r') {
						i -= 1;

					// next parameter
					} else if (auxSymbol->symbolDataType[0] == 'b') {
						// check that you don't have mismatching parenthesis
						if (i != 1) panicModeSem(7, tempSymbol);
						j += 1;

					// check mathop
					} else if (!strcmp(auxSymbol->symbolDataType, "mathOp")) {
						// do nothing
					} else {
						if (!!strcmp(auxSymbol->symbolType, "var") && !!strcmp(auxSymbol->symbolType, "literal") && !!strcmp(auxSymbol->symbolType, "param")) panicModeSem(7, tempSymbol);
						if (tempSymbol->paramArray[j-1] != auxSymbol->symbolDataType[0]) panicModeSem(7, tempSymbol);
					}

					// move forward or be infinite
					auxSymbol = auxSymbol->below;
					if (auxSymbol == NULL && j < strlen(tempSymbol->paramArray)) panicModeSem(8, tempSymbol);
				}
			}
		}
		// move forward or be infinite
		tempSymbol = tempSymbol->below;
	}
	// augh
}

struct kkSymbolTable* increaseScope(struct kkSymbolTable* currTable) {
	struct kkSymbolTable* returnTable = newTable();
	returnTable->tableBelow = currTable;
	returnTable->tableScope = (currTable->tableScope + 1);
	return returnTable;
}

struct kkSymbolTable* decreaseScope(struct kkSymbolTable* currTable) {
	struct kkSymbolTable* returnTable = currTable->tableBelow;
	//freeTable(currTable);
	return returnTable;
}

// TODO TO DO FUCKING DO IT
// Auxilliary function for scopeCheck().
// checks out current table and all tables below it
// param "decl": 1 means that the symbol has a type identifier/was declared, 0 means that it is a reference to a declaration somewhere else
struct kkSymbolDoubleLinkedList* checkOutTables(struct kkSymbolTable* currTable, struct kkSymbol* currSymbol, bool decl) {
	struct kkSymbolTable* tempTable = currTable;
	struct kkSymbol* tempSymbol = currTable->dataList->front;
	struct kkSymbol* putter = newSymbol();
	bool foundFlag = 0;

	if (tempSymbol == NULL) {
		tempTable = tempTable->tableBelow;
		if (tempTable != NULL) {
			tempSymbol = tempTable->dataList->front;
		}
	}

	while (tempSymbol != NULL && !foundFlag) {
		if (TEMP_NAME(currSymbol->symbolName)) {
			foundFlag = 1;
		} else if (tempSymbol->below == NULL) {
			tempTable = tempTable->tableBelow;
			if (tempTable != NULL) {
				tempSymbol = tempTable->dataList->front;
			} else {
				tempSymbol = NULL;
			}
		} else {
			tempSymbol = tempSymbol->below;
		}
	}

	// if this is a redeclaration
	if (foundFlag && decl) {
		currSymbol->refScope = currTable->tableScope;
		currSymbol->initScope = tempSymbol->initScope;
		
		// debug
		//printf("Match found in scope %d, this is a redeclaration\n", tempTable->tableScope);

	// if this is the first declaration to be found 
	} else if (!foundFlag && decl) {
		currSymbol->refScope = currTable->tableScope;
		currSymbol->initScope = currTable->tableScope;
		// debug
		//printf("Match not found for %s, this is the first declaration\n", currSymbol->symbolName);
		
	// if this is not a declaration and variable was found
	} else if (foundFlag && !decl) {
		currSymbol->refScope = tempSymbol->refScope;
		currSymbol->initScope = tempSymbol->initScope;
		
		// debug
		//printf("Match found in scope %d, this is a reference\n", tempTable->tableScope);

	// else, if this isn't a declaration and it wasn't found
	} else {
		currSymbol->symbolScope = -2;
		currSymbol->refScope = -2;
		currSymbol->initScope = -2;
		panicModeSem(2, currSymbol);
		
		// debug
		//printf("Match not found for %s, hopefully we properly throw an error\n", currSymbol->symbolName);
	}

	putter = cloneSymbol(putter, currSymbol);

	currTable->dataList = addToListSem(currTable->dataList, putter);

	return currTable->dataList;
}

/* --- BEGIN MACRO FUNCTIONS --- */

// does not assign *above, *below, or refScope 
// used to easily clone an kkSymbol
struct kkSymbol* cloneSymbol(struct kkSymbol* symbolToAssignTo, struct kkSymbol* symbolToDuplicate) {
	// assign those variables to the symbol for cloning
	strcpy(symbolToAssignTo->symbolName, symbolToDuplicate->symbolName);	// symbolName
	strcpy(symbolToAssignTo->symbolType, symbolToDuplicate->symbolType);	// symbolType
	strcpy(symbolToAssignTo->symbolDataType, symbolToDuplicate->symbolDataType);	// symbolDataType
	if (strcmp(symbolToDuplicate->symbolType, "func")) strcpy(symbolToAssignTo->paramArray, symbolToDuplicate->paramArray);	// paramArray
	symbolToAssignTo->initScope = symbolToDuplicate->initScope;	// initScope
	symbolToAssignTo->refScope = symbolToDuplicate->refScope;	// refScope
	symbolToAssignTo->symbolScope = symbolToDuplicate->symbolScope;	// symbolScope

	// and finished
	return symbolToAssignTo;
}

// simple call for blank new symbols allocated in memory
struct kkSymbol* newSymbol() {
	// malloc a new symbol
	struct kkSymbol* returnSymbol = (struct kkSymbol*) malloc(sizeof(struct kkSymbol));

	// set charstrings null  
	returnSymbol->symbolType[0] = '\0';
	returnSymbol->symbolDataType[0] = '\0';
	returnSymbol->symbolName[0] = '\0';
	returnSymbol->paramArray[0] = '\0';
	strcat(returnSymbol->symbolType, "\0\0\0\0\0\0\0");
	strcat(returnSymbol->symbolDataType, "\0\0\0\0\0\0\0");
	strcat(returnSymbol->symbolName, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0");
	strcat(returnSymbol->paramArray, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0");

	// set values to defaults
	// like a Java constructor I guess
	returnSymbol->initScope = -1;
	returnSymbol->refScope = -1;
	returnSymbol->lineNum = 0;

	return returnSymbol;
}

// simple call for blank new lists allocated in memory
// sets pointers to null
// sets count to 0
struct kkSymbolDoubleLinkedList* newDLL() {
	// malloc new list
	struct kkSymbolDoubleLinkedList* returnList = (struct kkSymbolDoubleLinkedList*) malloc(sizeof(struct kkSymbolDoubleLinkedList));

	// set members
	returnList->count = 0;
	returnList->front = NULL;
	returnList->rear = NULL;

	// done
	return returnList;
}

// simply adds to a list properly. No fuss
// made this a little late, oops
struct kkSymbolDoubleLinkedList* addToListSem(struct kkSymbolDoubleLinkedList* addList, struct kkSymbol* addSym){
	if (addList->count == 0) {
		addList->front = addSym;
		addList->rear = addSym;
	} else {
		addSym->above = addList->rear;
		addList->rear->below = addSym;
		addList->rear = addSym;
	}
	addList->count += 1;
	return addList;
}

// simple call for blank new table (with new lists) allocated in memory
// sets pointers to null
// sets scope to -1
struct kkSymbolTable* newTable() {
	// malloc a new table
	struct kkSymbolTable* returnTable = (struct kkSymbolTable*) malloc(sizeof(struct kkSymbolTable));

	// set members
	returnTable->tableScope = -1;
	returnTable->dataList = newDLL();
	returnTable->tableBelow = NULL;

	// done
	return returnTable;
}

// calls free() on the DLL and all members inside the DLL.
// if an kkSymbol inside this function is somehow inside a different list,  
// this will break that different list
void freeDLL(struct kkSymbolDoubleLinkedList* deadDLL) {
	// pointers for freeing all members of the list
	struct kkSymbol* currSymbol = deadDLL->front;
	struct kkSymbol* nextSymbol = deadDLL->front->below;

	// loop that does the freeing
	while (nextSymbol != NULL) {
		free(currSymbol);
		currSymbol = nextSymbol;
		nextSymbol = currSymbol->below;
	}
	free(currSymbol);
}

void freeTable(struct kkSymbolTable* deadTable) {
	freeDLL(deadTable->dataList);
	free(deadTable);
}

char* peakSem() {
	return globalStack.top->symbolName;
}

// puts new symbol in returnList
void pushStackSem(char* inputName) {
	struct kkSymbol* inputSymbol = newSymbol();
	strcpy(inputSymbol->symbolName, inputName);
	inputSymbol->below = globalStack.top;
	globalStack.top = inputSymbol;
	globalStack.count += 1;
}

void popStackSem() {
	struct kkSymbol* tempSymbol = globalStack.top->below;
	free(globalStack.top);
	globalStack.top = tempSymbol;
}



/* --- BEGIN DEPRECATED CODE --- */
/*

*/