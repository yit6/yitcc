#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "str_v.h"

struct {
	char *keyword_str;
	keyword_name keyword_name;
} keyword_table[] = {
	{ "auto",     AUTO     },
	{ "double",   DOUBLE   },
	{ "int",      INT      },
	{ "struct",   STRUCT   },
	{ "break",    BREAK    },
	{ "else",     ELSE     },
	{ "long",     LONG     },
	{ "switch",   SWITCH   },
	{ "case",     CASE     },
	{ "enum",     ENUM     },
	{ "register", REGISTER },
	{ "typedef",  TYPEDEF  },
	{ "char",     CHAR     },
	{ "extern",   EXTERN   },
	{ "return",   RETURN   },
	{ "union",    UNION    },
	{ "const",    CONST    },
	{ "float",    FLOAT    },
	{ "short",    SHORT    },
	{ "unsigned", UNSIGNED },
	{ "continue", CONTINUE },
	{ "for",      FOR      },
	{ "signed",   SIGNED   },
	{ "void",     VOID     },
	{ "default",  DEFAULT  },
	{ "goto",     GOTO     },
	{ "sizeof",   SIZEOF   },
	{ "volatile", VOLATILE },
	{ "do",       DO       },
	{ "if",       IF       },
	{ "static",   STATIC   },
	{ "while",    WHILE    },
};

struct {
	char *symbol_str;
	symbol_type symbol_type;
} symbol_table[] = {
	{ "<<=", LEFT_SHIFT_ASSIGN  },
	{ ">>=", RIGHT_SHIFT_ASSIGN },
	{ "->",  INDIRECT_ACCESS    },
	{ "++",  INCREMENT          },
	{ "--",  DECREMENT          },
	{ "<<",  LEFT_SHIFT         },
	{ ">>",  RIGHT_SHIFT        },
	{ ">=",  GREATER_EQUAL      },
	{ "<=",  LESS_EQUAL         },
	{ "==",  EQUAL              },
	{ "!=",  NOT_EQUAL          },
	{ "&&",  LOGICAL_AND        },
	{ "||",  LOGICAL_OR         },
	{ "*=",  MUL_ASSIGN         },
	{ "/=",  DIV_ASSIGN         },
	{ "+=",  ADD_ASSIGN         },
	{ "-=",  SUB_ASSIGN         },
	{ "%=",  MOD_ASSIGN         },
	{ "&=",  BITWISE_AND_ASSIGN },
	{ "|=",  BITWISE_OR_ASSIGN  },
	{ "^=",  BITWISE_XOR_ASSIGN },
	{ "(",   OPEN_PAREN         },
	{ ")",   CLOSE_PAREN        },
	{ "[",   OPEN_SQUARE        },
	{ "]",   CLOSE_SQUARE       },
	{ "{",   OPEN_CURLY         },
	{ "}",   CLOSE_CURLY        },
	{ ";",   SEMI               },
	{ ",",   COMA               },
	{ ".",   DOT                },
	{ ":",   COLON              },
	{ "&",   AMPERSAND          },
	{ "*",   ASTERISK           },
	{ "+",   PLUS               },
	{ "-",   MINUS              },
	{ "!",   EXCLAM             },
	{ "/",   DIVIDE             },
	{ "%",   MODULO             },
	{ ">",   GREATER_THAN       },
	{ "<",   LESS_THAN          },
	{ "~",   BITWISE_NOT        },
	{ "^",   BITWISE_XOR        },
	{ "|",   BITWISE_OR         },
	{ "?",   QUESTION           },
	{ "=",   ASSIGN             },
};

void tokenize_buffer(char *buffer, uint64_t len) {
	int64_t place = 0;

	token_d_arr arr = create_token_d_arr();

	token t;

	while (place != len) {

		if (isspace(buffer[place])) {
			goto tokenize_next;
		}

		// Keywords
		for (int i = 0; i < 45; i++) {
			char *keyword_str = keyword_table[i].keyword_str;
			int keyword_len = strlen(keyword_str);
			if (strncmp(buffer+place, keyword_str, keyword_len) == 0) {
				if (isalnum(buffer[place+keyword_len]) || buffer[place+keyword_len] == '_') { continue; }
				t.type = KEYWORD;
				t.data.symbol = keyword_table[i].keyword_name;
				push_token(&arr, t);
				place += keyword_len-1;
				goto tokenize_next;
			}
		}

		// Symbols
		for (int i = 0; i < 45; i++) {
			char *symbol_str = symbol_table[i].symbol_str;
			int symbol_len = strlen(symbol_str);
			if (strncmp(buffer+place, symbol_str, symbol_len) == 0) {
				t.type = SYMBOL;
				t.data.symbol = symbol_table[i].symbol_type;
				push_token(&arr, t);
				place += symbol_len-1;
				goto tokenize_next;
			}
		}

		// Integer constants
		if (isdigit(buffer[place])) {
			t.type = CONSTANT;
			uint64_t val = 0;

			if (buffer[place] == '0') {
				if (buffer[place+1] == 'x') {
					// hex
					val = 12345;
				} else {
					// octal
					val = 54321;
				}
			} else {
				// decimal
				while (1) {
					val = 10*val+buffer[place]-'0';
					place++;

					if (isdigit(buffer[place])) { continue; }
					if ((buffer[place] | 0x20) == 'u') { continue; }// TODO: Something?
					if ((buffer[place] | 0x20) == 'l') { continue; }// TODO: Something?

					place--;
					break;
				}
			}

			push_token(&arr, t);
			goto tokenize_next;
		}

		// Identifiers
		if (isalnum(buffer[place]) || buffer[place] == '_') {
			t.type = IDENTIFIER;
			int id_len = 1;
			while (isalnum(buffer[place+id_len]) || buffer[place+id_len] == '_') {
				id_len++;
			}

			t.data.identifier.len = id_len;
			t.data.identifier.start = (char *) malloc(id_len);
			memcpy(t.data.identifier.start, buffer+place, id_len);

			push_token(&arr, t);

			place += id_len-1;
		}

tokenize_next:
		place++;
	}

	printf("Tokens (%ld):\n", arr.size);
	for (int i = 0; i < arr.size; i++) {
		stringify_token(arr.head[i]);
		printf("\n");
	}
	printf("\n");

	free(arr.head);
}

void print_keyword_token(token t) {
	printf("Keyword: ");
	switch (t.data.keyword) {
		case AUTO:
			printf("AUTO");
			break;
		case DOUBLE:
			printf("DOUBLE");
			break;
		case INT:
			printf("INT");
			break;
		case STRUCT:
			printf("STRUCT");
			break;
		case BREAK:
			printf("BREAK");
			break;
		case ELSE:
			printf("ELSE");
			break;
		case LONG:
			printf("LONG");
			break;
		case SWITCH:
			printf("SWITCH");
			break;
		case CASE:
			printf("CASE");
			break;
		case ENUM:
			printf("ENUM");
			break;
		case REGISTER:
			printf("REGISTER");
			break;
		case TYPEDEF:
			printf("TYPEDEF");
			break;
		case CHAR:
			printf("CHAR");
			break;
		case EXTERN:
			printf("EXTERN");
			break;
		case RETURN:
			printf("RETURN");
			break;
		case UNION:
			printf("UNION");
			break;
		case CONST:
			printf("CONST");
			break;
		case FLOAT:
			printf("FLOAT");
			break;
		case SHORT:
			printf("SHORT");
			break;
		case UNSIGNED:
			printf("UNSIGNED");
			break;
		case CONTINUE:
			printf("CONTINUE");
			break;
		case FOR:
			printf("FOR");
			break;
		case SIGNED:
			printf("SIGNED");
			break;
		case VOID:
			printf("VOID");
			break;
		case DEFAULT:
			printf("DEFAULT");
			break;
		case GOTO:
			printf("GOTO");
			break;
		case SIZEOF:
			printf("SIZEOF");
			break;
		case VOLATILE:
			printf("VOLATILE");
			break;
		case DO:
			printf("DO");
			break;
		case IF:
			printf("IF");
			break;
		case STATIC:
			printf("STATIC");
			break;
		case WHILE:
			printf("WHILE");
			break;
	}
}

void print_symbol_token(token t) {
	printf("Symbol: ");
	switch(t.data.symbol) {
		case OPEN_PAREN:
			printf("OPEN_PAREN");
			break;
		case CLOSE_PAREN:
			printf("CLOSE_PAREN");
			break;
		case OPEN_SQUARE:
			printf("OPEN_SQUARE");
			break;
		case CLOSE_SQUARE:
			printf("CLOSE_SQUARE");
			break;
		case OPEN_CURLY:
			printf("OPEN_CURLY");
			break;
		case CLOSE_CURLY:
			printf("CLOSE_CURLY");
			break;
		case SEMI:
			printf("SEMI");
			break;
		case COMA:
			printf("COMA");
			break;
		case DOT:
			printf("DOT");
			break;
		case COLON:
			printf("COLON");
			break;
		case INDIRECT_ACCESS:
			printf("INDIRECT_ACCESS");
			break;
		case INCREMENT:
			printf("INCREMENT");
			break;
		case DECREMENT:
			printf("DECREMENT");
			break;
		case AMPERSAND:
			printf("AMPERSAND");
			break;
		case ASTERISK:
			printf("ASTERISK");
			break;
		case PLUS:
			printf("PLUS");
			break;
		case MINUS:
			printf("MINUS");
			break;
		case EXCLAM:
			printf("EXCLAM");
			break;
		case DIVIDE:
			printf("DIVIDE");
			break;
		case MODULO:
			printf("MODULO");
			break;
		case LEFT_SHIFT:
			printf("LEFT_SHIFT");
			break;
		case RIGHT_SHIFT:
			printf("RIGHT_SHIFT");
			break;
		case GREATER_THAN:
			printf("GREATER_THAN");
			break;
		case LESS_THAN:
			printf("LESS_THAN");
			break;
		case GREATER_EQUAL:
			printf("GREATER_EQUAL");
			break;
		case LESS_EQUAL:
			printf("LESS_EQUAL");
			break;
		case EQUAL:
			printf("EQUAL");
			break;
		case NOT_EQUAL:
			printf("NOT_EQUAL");
			break;
		case BITWISE_NOT:
			printf("BITWISE_NOT");
			break;
		case BITWISE_XOR:
			printf("BITWISE_XOR");
			break;
		case BITWISE_OR:
			printf("BITWISE_OR");
			break;
		case LOGICAL_AND:
			printf("LOGICAL_AND");
			break;
		case LOGICAL_OR:
			printf("LOGICAL_OR");
			break;
		case QUESTION:
			printf("QUESTION");
			break;
		case ASSIGN:
			printf("ASSIGN");
			break;
		case MUL_ASSIGN:
			printf("MUL_ASSIGN");
			break;
		case DIV_ASSIGN:
			printf("DIV_ASSIGN");
			break;
		case ADD_ASSIGN:
			printf("ADD_ASSIGN");
			break;
		case SUB_ASSIGN:
			printf("SUB_ASSIGN");
			break;
		case MOD_ASSIGN:
			printf("MOD_ASSIGN");
			break;
		case LEFT_SHIFT_ASSIGN:
			printf("LEFT_SHIFT_ASSIGN");
			break;
		case RIGHT_SHIFT_ASSIGN:
			printf("RIGHT_SHIFT_ASSIGN");
			break;
		case BITWISE_AND_ASSIGN:
			printf("BITWISE_AND_ASSIGN");
			break;
		case BITWISE_OR_ASSIGN:
			printf("BITWISE_OR_ASSIGN");
			break;
		case BITWISE_XOR_ASSIGN:
			printf("BITWISE_XOR_ASSIGN");
			break;
	}
}

void stringify_token(token t) {
	switch (t.type) {
		case KEYWORD:
			print_keyword_token(t);
			break;
		case IDENTIFIER:
			printf("Identifier: ");
			print_str_v(t.data.identifier);
			break;
		case CONSTANT:
			printf("Constant: %ld", t.data.constant);
			break;
		case STRING_LIT:
			printf("String Literal: \"");
			print_str_v(t.data.identifier);
			printf("\"");
			break;
		case SYMBOL:
			print_symbol_token(t);
			break;
	}
}
