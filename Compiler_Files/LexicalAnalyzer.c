#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <ctype.h>
#include "KKSharpHeader.h"

#define BUFFER_SIZE 1024

/* --GLOBAL VARIABLES-- */
// buffers
char buffer0[BUFFER_SIZE];	// first buffer for input
char buffer1[BUFFER_SIZE];	// second buffer for input
char lexemeBuffer[BUFFER_SIZE];	// lexeme value buffer. No lexeme should exceed the length of a buffer

// buffer management
int buffCounter = 0; // counter for preventing c buffer overflows
int currBuffer = 0;	// switch to decide between first and second buffer

// error statement management
int currLine = 1;	// current line in the input file
int currCol = 1;	// current column in the input file

// buffer character pointers
char currChar;	// global pointer for the current character in file
char lookAhead;	// global pointer for the lookahead character in file

// init linked list of used grammar lexemes
struct gNodeList currLexemes;

// triggers
int panicTrigger = 0;
bool panicHeaderTrigger = 0;
int lexemeTrigger = 0;

// global file pointers
FILE *inputPtrLex;
FILE *lexemePtrLex;
FILE *errorPtrLex;

// transition table state and miscellaneous
int qState = 0;	// state in the transition table

// string of valid characters that aren't alphanumeric
char valid[] = "\n\t;(),=+-*/%<> .";

/* --FUNCTIONS-- */

// puts lexeme into the lexeme stream file
int installID(int ID) {
	// begin function
	int lexemeBufferLen = strlen(lexemeBuffer);
	fprintf(lexemePtrLex, "<\"%s\", lexeme table value: \"%d\", line: \"%d\", column: %ld>\n", lexemeBuffer, ID, currLine, (currCol - strlen(lexemeBuffer)));
	lexemeTrigger++;
	for (int i = 0; i < lexemeBufferLen; i++) lexemeBuffer[i] = '\0';	// zero out lexemeBuffer
	return 0;
}

// adds a gNode to the list
void addGNode() {
	gNode *newNode = (gNode*) malloc(sizeof(gNode));
	currLexemes.rear->next = newNode;	// add gNode to the end of currLexemes
	currLexemes.rear = newNode;
	newNode->lexemeNum = currLexemes.count;
	currLexemes.count++;	// increase currLexemes.count
	strcat(newNode->lexemeVal, lexemeBuffer);	// put passed string into new node
	installID(currLexemes.count);	// call installID() with new lexeme
}

// search through the list of grammar lexemes
// if lexemeBuffer is found (previously entered) call installID, otherwise call addGNode
void searchGNodeList() {
	int output = 0;
	gNode *nodePtr = (gNode*) malloc(sizeof(gNode*));
	nodePtr = currLexemes.front;
	for (int i = 0; i < currLexemes.count; i++) {
		if (strcmp(nodePtr->lexemeVal, lexemeBuffer) == 0) {
			output = nodePtr->lexemeNum;
			i = currLexemes.count;
		}
		nodePtr = nodePtr->next;
	}
	if (output == 0) {
		addGNode();
	} else {
		installID(output);
	}
	return;
}

// prints to errorLog file
void panicModeLex() {
	if (!panicHeaderTrigger) {
		fprintf(errorPtrLex, "Lexical Analysis Errors:\n");
		panicHeaderTrigger = 1;
	}
	// print error message for current lexeme
	if (panicTrigger == 0) {
		fprintf(errorPtrLex, "LexErr: char \" %c \" at line %d column %d\n", lookAhead, currLine, currCol);
		panicTrigger++;
	}
	return;
}

// handles characters not valid in KKSharp
void unknownCharacters() {
	printf("Character \"%c\" not valid in KKSharp. \n\tAborting Compilation.\n", lookAhead);
	fprintf(errorPtrLex, "Critical Error: char \" %c \" at line %d column %d\n is not valid in KKSharp", lookAhead, currLine, currCol);
}

// output == 0 for no lexeme completion, otherwise output == 1 for complete lexeme
// huge state machine function
int getNextLexeme() {
	int output = 0;	// 0 if state does not change, 1 if state changes
	
	// *************** currently here ********************
	// pointers for use in checking valid characters
	char* lookAheadPtr = &lookAhead; 
	char* currCharPtr = &currChar;

	// checks whether currChar is legal in KKSharp
	// use strchr() with line 46, and isalnum() 
	if ((currCharPtr = strchr(valid, )))

	// special character exceptions
	if (qState == 0) {
		if (currChar != '\n' && currChar != ' ' && currChar != '\t') {
			if (currChar == ';' || currChar == '(' || currChar == ')' || currChar == ',' || (int) lookAhead == 0) {
				output = 1;
			} else if (isalpha(currChar) != 0) {
				qState = 23;
			} else if (isdigit(currChar) != 0) {
				qState = 1;
			} else if (currChar == '=') {
				qState = 6;
			} else if (currChar == '+') {
				qState = 8;
			} else if (currChar == '-') {
				qState = 10;
			} else if (currChar == '*') {
				qState = 12;
			} else if (currChar == '/') {
				qState = 14;
			} else if (currChar == '%') {
				qState = 16;
			} else if (currChar == '>') {
				qState = 18;
			} else if (currChar == '<') {
				qState = 20;
			}
		}
	}

	// beginning of massive state machine
	switch (qState) {
	case 0:	
		// handled above 
		// this is here for readability
		break;

	case 1:	// integer state
		if (isdigit(lookAhead) != 0) {
			output = 0;	// do nothing
		} else if (lookAhead == '.') {
			qState = 2;
		} else if (lookAhead == 'e' || lookAhead == 'E') {
			qState = 4;
		} else if (isalpha(lookAhead) != 0) {
			panicModeLex();
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 2:	// begin double state
		if (isdigit(lookAhead) != 0) {
			qState = 3;
		} else if (lookAhead == ' ' || lookAhead == '\n' || lookAhead == '\t') {
			panicModeLex();
			qState = 0;
			output = 1;
		} else if ('e' == lookAhead || lookAhead == 'E') {
			panicModeLex();
			qState = 4;
		} else if (isalpha(lookAhead) != 0) {
			panicModeLex();
		} else {
			panicModeLex();
			qState = 0;
			output = 1;
		}
		break;

	case 3:	// complete double state
		if (isdigit(lookAhead) != 0) {
			output = 0; // do nothing
		} else if ('e' == lookAhead || lookAhead == 'E') {
			currChar = lookAhead;
			qState = 4;
		} else if (isalpha(lookAhead) != 0) {
			panicModeLex();
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 4:	// begin scientific notation state
		if (isdigit(lookAhead) != 0) {
			qState = 5;
		} else if (' ' == lookAhead || lookAhead == '\n' || lookAhead == '\t') {
			panicModeLex();
			qState = 0;
			output = 1;
		} else if (('+' == lookAhead || lookAhead == '-') && ('e' == currChar || currChar == 'E')) {
			output = 0;	// do nothing
		} else if (isalpha(lookAhead) != 0) {
			panicModeLex();
		} else {
			panicModeLex();
			qState = 0;
			output = 1;
		}
		break;

	case 5:	// complete scientific notation state
		if (isdigit(lookAhead) != 0) {
			// do nothing
		} else if (isalpha(lookAhead) != 0) {
			panicModeLex();
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 6:	// assignment state: =
		if (lookAhead == '=') {
			qState = 7;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 7:	// equals state: ==
		qState = 0;
		output = 1;
		break;

	case 8:	// plus/positive state: +
		if (lookAhead == '=') {
			qState = 9;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 9:	// addition assignment state: +=
		qState = 0;
		output = 1;
		break;

	case 10:	// minus/negative state: -
		if (lookAhead == '=') {
			qState = 11;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 11:	// subtraction assignment state: -=
		qState = 0;
		output = 1;
		break;

	case 12:	// multiplication state: *
		if (lookAhead == '=') {
			qState = 13;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 13:	// multiplication assignment state: *=
		qState = 0;
		output = 1;
		break;

	case 14:	// division state: /
		if (lookAhead == '=') {
			qState = 15;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 15:	// division assignment state: /=
		qState = 0;
		output = 1;
		break;

	case 16:	// modulo state: %
		if (lookAhead == '=') {
			qState = 17;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 17:	// modulo assignment state: %=
		qState = 0;
		output = 1;
		break;

	case 18:	// greater than state: >
		if (lookAhead == '=') {
			qState = 19;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 19:	// greater than or equal to state: >=
		qState = 0;
		output = 1;
		break;

	case 20:	// less than state: <
		if (lookAhead == '=') {
			qState = 21;
		} else if (lookAhead == '>') {
			qState = 22;
		} else {
			qState = 0;
			output = 1;
		}
		break;

	case 21:	// less than or equal to state: <=
		qState = 0;
		output = 1;
		break;

	case 22:	// unequals state: <>
		qState = 0;
		output = 1;
		break;
	
	case 23:	// string state
		if (isalnum(lookAhead) != 0) {
			output = 0;
		} else {
			// return lexeme
			output = 1;
			qState = 0;
		}
		break;

	case 24:	// . handler
		if (isdigit(lookAhead) != 0) {
			qState = 3;
		} else if (lookAhead == ' ') {
			qState = 0;
			output = 1;
		} else {
			qState = 0;
			output = 1;
			panicModeLex();
		}

	// end of massive state machine

	}
	return output;
}

//	input keywords into lexeme File
void initLexemeList() {

	// for ease of use in var naming I just repeated the last character of each keyword
	char endd[] = ".";	// a period by itself should be the last thing in the program, always.
	char deff[] = "def";
	char fedd[] = "fed";
	char intt[] = "int";
	char doublee[] = "double";
	char expp[] = "exp";
	char iff[] = "if";
	char thenn[] = "then";
	char elsee[] = "else";
	char fii[] = "fi";
	char whilee[] = "while";
	char doo[] = "do";	// scooby-doobie doo, I see you...
	char oddd[] = "od";	// odd is an actual word, so this is oddd
	char printt[] = "print";
	char returnn[] = "return";
	char orr[] = "or";
	char andd[] = "and";
	char nott[] = "not";

	// big array of keywords
	char *keywords[] = {endd,deff,fedd,intt,doublee,expp,iff,thenn,elsee,fii,whilee,doo,oddd,printt,returnn,orr,andd,nott};

	// the for loop of keyword putting
	for (int i = 0; i < (sizeof(keywords) / sizeof(keywords[0])); i++) {
		gNode* newNode = (gNode*) malloc(sizeof(gNode));
		strcat(newNode->lexemeVal, keywords[i]);
		if (!currLexemes.front) {
			currLexemes.front = newNode;
		} else {
			currLexemes.rear->next = newNode;
		}
		currLexemes.count++;
		newNode->lexemeNum = currLexemes.count;
		currLexemes.rear = newNode;
	}

	return;
}

// main function in this file
struct gNodeList lexicalAnalysis(FILE *inputFP, FILE *lexemeFP, FILE *errorFP, struct gNodeList gNodes) {

	// this is where this file (LexicalAnalyzer.c) should enter
	currLexemes = gNodes;
	inputPtrLex = inputFP;
	lexemePtrLex = lexemeFP;
	errorPtrLex = errorFP;

	// put lexical header into lexeme stream file
	fprintf(lexemePtrLex, "Lexical Analysis Lexeme Stream:\n");
	
	// put keywords into lexeme list
	initLexemeList();

	// fread inputs the file to buffer0 in start
	fread(buffer0, sizeof(buffer0[0]), BUFFER_SIZE, inputPtrLex);
	currChar = buffer0[0];
	int loopExit = 0;	// switch for exiting the input reading loop
	int status = 0;	// int for output given by getNextLexeme

	while (loopExit == 0) {

		// progress through file using double buffer
		if (buffCounter == BUFFER_SIZE) {	// switch buffer
			buffCounter = 0;	// reset buffCounter
			if (currBuffer == 0) {	// switch to buffer1, point lookAhead at buffer1
				currBuffer++;
				fread(buffer1, sizeof(buffer1[0]), BUFFER_SIZE, inputPtrLex);
				lookAhead = buffer1[0];
			} else if (currBuffer == 1) {	// switch to buffer0, point lookAhead at buffer0
				currBuffer--;
				fread(buffer0, sizeof(buffer0[0]), BUFFER_SIZE, inputPtrLex);
				lookAhead = buffer0[0];
			}

		} else if (currBuffer == 0) {	// buffer0
			lookAhead = buffer0[buffCounter];	// point lookAhead at new char
		} else if (currBuffer == 1) {	// buffer1
			lookAhead = buffer1[buffCounter];	// point lookAhead at new char
		}

		// Place in loop where getNextLexeme is called
		status = getNextLexeme();


		// Add the proper Lexeme to the lexemeBuffer
		if ((strlen(lexemeBuffer) == 0) && lexemeTrigger > 0 && currChar != '\n' && currChar != ' ' && currChar != '\t') strncat(lexemeBuffer, &currChar, 1); // for single char lexemes

		// add new characters to the lexemeBuffer
		if (status == 1) {	// return lexeme
			searchGNodeList();
			currChar = lookAhead;
			panicTrigger = 0;	// reset panicTrigger
		} else if (qState == 0)  {	// multiple whitespaces reached
			currChar = lookAhead;
			if (lookAhead != ' ' && lookAhead != '\n' && lookAhead != '\t') strncat(lexemeBuffer, &lookAhead, 1);
		} else {	// add the lookAhead character to the lexemeBuffer
			strncat(lexemeBuffer, &lookAhead, 1);
		}

		// if-else for errorLog statement tracking
		if (lookAhead == '\n') {
			currCol = 1;
			currLine++;
		} else {
			currCol++;
		}


		if ((int)lookAhead == 0) {	// if lookahead is End Of File
				if (currChar != '\n' && currChar != ' ' && currChar != '\t')
				loopExit++;
			} 
		buffCounter++;
	}

	if (panicHeaderTrigger) fprintf(errorPtrLex, "\n");

	return currLexemes;
}