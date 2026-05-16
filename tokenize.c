#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "str_v.h"

void print_remaining_line(char *s) {
	do {
		putchar(*s++);
	} while (*s != '\n');
}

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

int64_t parse_int_const(char *buffer, int64_t *place, uint8_t base) {
	int64_t num = 0;

	while (1) {
		char digit = buffer[(*place)++];
		if (isalpha(digit)) { digit |= 0x20; }
		if (digit == 'x') { continue; }

		if (digit >= 'a' && digit <= 'f') {
			if (base != 16) {
				fprintf(stderr, "Invalid digit '%c'\n", digit);
				exit(1);
			}
			digit -= 'a' - 10;
		} else if (digit >= '8' && digit <= '9') {
			if (base == 8) {
				fprintf(stderr, "Invalid digit '%c'\n", digit);
				exit(1);
			}
			digit -= '0';
		} else if (digit >= '0' && digit <= '7') {
			digit -= '0';
		} else if (digit == 'l') {
			// TODO?
		} else if (digit == 'u') {
			// TODO?
		} else if (isalpha(digit)) {
			fprintf(stderr, "Invalid digit '%c'\n", digit);
			exit(1);
		} else {
			break;
		}

		num = num*base + digit;
	}

	return num;
}

double parse_float_const(char *buffer, int64_t *place) {
	double num = 0;

	while (1) {
		char digit = buffer[(*place)++];
		if (digit == '.') { break; }

		if (digit < '0' || digit > '9') {
			fprintf(stderr, "invalid digit '%c'\n", digit);
			exit(1);
		}

		num = num*10 + digit-'0';
	}

	double place_val = 0.1;

	while (1) {
		char digit = buffer[(*place)++];
		if (digit == '.') { 
			fprintf(stderr, "invalid floating point constant\n");
			exit(1);
		}

		if (digit < '0' || digit > '9') {
			break;
		}

		num = num+place_val*(digit-'0');
		place_val /= 10.0;
	}

	return num;
}

void tokenize_buffer(char *buffer, uint64_t len) {
	int64_t place = 0;

	token_d_arr arr = create_token_d_arr();

	token t;

	while (place != len) {
process_next_token:

		if (isspace(buffer[place])) {
			place++;
			continue;
		}

		// Keywords
		for (int i = 0; i < 32; i++) {
			char *keyword_str = keyword_table[i].keyword_str;
			int keyword_len = strlen(keyword_str);
			if (strncmp(buffer+place, keyword_str, keyword_len) == 0) {
				if (isalnum(buffer[place+keyword_len]) || buffer[place+keyword_len] == '_') { continue; }
				t.type = KEYWORD;
				t.data.symbol = keyword_table[i].keyword_name;
				push_token(&arr, t);
				place += keyword_len;
				goto process_next_token;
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
				place += symbol_len;
				goto process_next_token;
			}
		}

		// Strings
		if (buffer[place] == '"') {
			place++;
			int64_t str_idx = 0;
			uint64_t len = 0;

			do {
				if (buffer[place+str_idx] == '\\') {
					if      (buffer[place+str_idx+1] == '\'') { str_idx++; }
					else if (buffer[place+str_idx+1] == '\"') { str_idx++; }
					else if (buffer[place+str_idx+1] == '\?') { str_idx++; }
					else if (buffer[place+str_idx+1] == '\\') { str_idx++; }

					else if (buffer[place+str_idx+1] == 'a') { str_idx++; }
					else if (buffer[place+str_idx+1] == 'b') { str_idx++; }
					else if (buffer[place+str_idx+1] == 'f') { str_idx++; }
					else if (buffer[place+str_idx+1] == 'n') { str_idx++; }
					else if (buffer[place+str_idx+1] == 'r') { str_idx++; }
					else if (buffer[place+str_idx+1] == 't') { str_idx++; }
					else if (buffer[place+str_idx+1] == 'v') { str_idx++; }

					else if (buffer[place+str_idx+1] == 'x') {
						fprintf(stderr, "hex characters not implemented yet\n");
						exit(2);
					}

					else if (buffer[place+str_idx+1] >= '0' && buffer[place+1] <= '8') {
						fprintf(stderr, "octal characters not implemented yet\n");
						exit(2);
					}
				}

				str_idx++;
				len++;
			} while (buffer[place+str_idx] != '"');
			str_idx = 0;

			t.type = STRING_LIT;
			t.data.string_lit.start = (char *) malloc(len);
			t.data.string_lit.len = len;

			while (len--) {
				if (buffer[place] == '\\') {
					if (buffer[place+1] == '\'') {
						t.data.string_lit.start[str_idx++] = '\'';
						place++;
					} else if (buffer[place+1] == '\"') {
						t.data.string_lit.start[str_idx++] = '\"';
						place++;
					} else if (buffer[place+1] == '\?') {
						t.data.string_lit.start[str_idx++] = '\?';
						place++;
					} else if (buffer[place+1] == '\\') {
						t.data.string_lit.start[str_idx++] = '\\';
						place++;
					} else if (buffer[place+1] == 'a') {
						t.data.string_lit.start[str_idx++] = '\a';
						place++;
					} else if (buffer[place+1] == 'b') {
						t.data.string_lit.start[str_idx++] = '\b';
						place++;
					} else if (buffer[place+1] == 'f') {
						t.data.string_lit.start[str_idx++] = '\f';
						place++;
					} else if (buffer[place+1] == 'n') {
						t.data.string_lit.start[str_idx++] = '\n';
						place++;
					} else if (buffer[place+1] == 'r') {
						t.data.string_lit.start[str_idx++] = '\r';
						place++;
					} else if (buffer[place+1] == 't') {
						t.data.string_lit.start[str_idx++] = '\t';
						place++;
					} else if (buffer[place+1] == 'v') {
						t.data.string_lit.start[str_idx++] = '\v';
						place++;
					}
				} else {
					t.data.string_lit.start[str_idx++] = buffer[place];
				}
				place++;
			}

			place++;

			push_token(&arr, t);

			continue;
		}

		// Numbers
		if (isdigit(buffer[place])) {
			int64_t num_start = place;
			uint8_t floating_point = 0;
			uint8_t base = buffer[place] == '0' ? 8 : 10;

			while (isdigit(buffer[place])) { place++; }

			if (buffer[place] == '.') {
				floating_point = 1;
				base = 10;
			}

			if ((buffer[place] | 0x20) == 'x') {
				base = 16;
			}

			if ((buffer[place] | 0x20) == 'e') {
				fprintf(stderr,
				"Exponential floating point constants are not implemented yet\n");
				exit(2);
			}

			place = num_start;

			if (floating_point) {
				t.type = CONST_FLOAT;
				t.data.const_float = parse_float_const(buffer, &place);

				push_token(&arr, t);
				continue;
			} else {
				t.type = CONST_INT;
				t.data.const_int = parse_int_const(buffer, &place, base);

				push_token(&arr, t);
				continue;
			}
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

			place += id_len;
			continue;
		}

		fprintf(stderr, "unknown token at:\n%s", buffer+place);
		printf("Tokens (%ld):\n", arr.size);
		for (int i = 0; i < arr.size; i++) {
			stringify_token(arr.head[i]);
			printf("\n");
		}
		printf("\n");

		exit(1);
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
		case CONST_INT:
			printf("Constant: %ld", t.data.const_int);
			break;
		case CONST_FLOAT:
			printf("Constant: %lf", t.data.const_float);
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
