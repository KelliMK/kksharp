#include <stdio.h>
#ifndef KKSHARPHEADER_H
#define KKSHARPHEADER_H

/* --- TYPE DEFINITIONS --- */
typedef struct gNode gNode; // typedef of gNode

// gNode proper definition
// primarily used in Lexical Analysis
typedef struct gNode{
  char lexemeVal[1024];
  int lexemeNum;
  char lexemeType[1024];
  gNode *next;
} gNode;

// gNodeList is an unindexed linked list of gNodes
// primarily used in Lexical Analysis
struct gNodeList{
  gNode *front;
  gNode *rear;
  int count;
};

// kkToken is THE structure for properly processing syntax recursively
// Primarily used in Syntax Analysis
struct kkToken{
	int termStatus;	// if the symbol is a terminal, set this to 1
	int tableValue;		// value of the symbol in the symbol "table"
	int lineNum;	// the line symbol appeared on, for panicModeSyn()
	char tokenType[16];	// pointer to the charstring that is the symbol type
	char tokenLexeme[32];	// pointer to the charstring that is the symbol lexeme literal
	struct kkToken* below;	// for use in the stack
};

// FIFO stack of kkTokens
// Primarily used in Syntax Analysis 
struct kkTokenStack{
	int count;	// how many "cards" are in the stack
	struct kkToken* top;	// top of the stack. If this is Null, the stack is empty
};

// Symbol Table entries
struct kkSymbol{
	char symbolName[32];	// the identifier, you know, the name of the variable/function/parameter
	char symbolType[8];	// there are 5 possible types: var, func, param, keyword, and literal
	char symbolDataType[8];	// data/return type.
	// For Above) Possible types: int, double, exp, comp, lparen, rparen, mathOp, assign, and bound
	int lineNum;	// line this symbol appears on
	int initScope;	// bottom-most initialized scope
	int refScope;	// separate from bottom initScope, for increasing scope reference if redeclared
	int symbolScope;	// scope this symbol is located in
	struct kkSymbol* below;	// for use in stack and linked list
	struct kkSymbol* above;	// we're just gonna pretend the list goes vertically. Top to bottom
	// below is a charArray of params. Each character in this equals a single parameter type
	char paramArray[32];	 // "i" for int, "d" for double, "e" for exp. Maximum function parameters is 31 now. 
};
/* notes on kkSymbol.initScope and kkSymbol.refScope:
		- -1 in initScope means that a var/func/param is uninitialized, or that this symbol is a literal/keyword
		- 0 is a global variable because 0 is our base scope
		- refScope >= initScope **ALWAYS**
		- refScope is used in case a variable has been re-initialized in a higher scope, 
		-- symbolizing that it is a temporary variable for that scope and scopes above it
*/

struct kkSymbolStack{
	long int count;	// how many "cards" are in the stack
	struct kkSymbol* top;	// top of the stack. If this is Null, the program is finished
};

struct kkSymbolDoubleLinkedList{
	long int count;
	struct kkSymbol* front;
	struct kkSymbol* rear;
};

// "table" structure
struct kkSymbolTable{
	int tableScope;	// the scope of the current symbol table
	struct kkSymbolDoubleLinkedList* dataList;	// everything in a big stack
	struct kkSymbolTable* tableBelow;	// if the scope of this table isn't 0, then there is a table below it
};

/* --- HEADER FUNCTIONS --- */

// primary function in Lexical Analysis
struct gNodeList lexicalAnalysis(FILE *inputFP, FILE *tokenFP, FILE *errorFP, struct gNodeList gNodes);

// primary function in Syntax Analysis
int syntaxAnalyzer(FILE *inputFP, FILE *tokenFP, FILE *errorFP, FILE *syntaxFP);

// primary function in Semantic Analysis
void AnalyseSemantics(FILE *inputPtrSem, FILE *tokenPtrSem, FILE *errorPtrSem, FILE *varPtr, FILE *tableFP);

#endif