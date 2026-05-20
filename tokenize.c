#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "str_v.h"

#include "symbol_table.h"

void print_remaining_line(char *s) {
	do {
		putchar(*s++);
	} while (*s != '\n');
}
void print_c_file(TokenDArr arr);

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
			(*place)--;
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
			(*place)--;
			break;
		}

		num = num+place_val*(digit-'0');
		place_val /= 10.0;
	}

	return num;
}

TokenDArr tokenize_buffer(char *buffer, uint64_t len) {
	int64_t place = 0;

	TokenDArr arr = create_token_d_arr();

	Token t;

	while (1) {
process_next_token:

		if (place >= len || buffer[place] == 0) {
			break;
		}

		if (isspace(buffer[place])) {
			place++;
			goto process_next_token;
		}

		// Keywords
		for (int i = 0; i < NUM_KEYWORDS; i++) {
			char *keyword_str = keyword_table[i].keyword_str;
			int keyword_len = strlen(keyword_str);
			if (strncmp(buffer+place, keyword_str, keyword_len) == 0) {
				if (isalnum(buffer[place+keyword_len]) || buffer[place+keyword_len] == '_') { continue; }
				t.type = KEYWORD;
				t.data.keyword = keyword_table[i].keyword_name;
				push_token(&arr, t);
				place += keyword_len;
				goto process_next_token;
			}
		}

		// Symbols
		for (int i = 0; i < NUM_SYMBOLS; i++) {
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

		// Characters
		if (buffer[place] == '\'') {
			t.type = CONST_INT;
			place++;
			if (buffer[place] == '\\') {
				switch (buffer[place+1]) {
					case '\'':
					case '\"':
					case '\?':
					case '\\':
						t.data.const_int = buffer[place+1];
						break;
					case 'a':
						t.data.const_int = '\a';
						break;
					case 'b':
						t.data.const_int = '\b';
						break;
					case 'f':
						t.data.const_int = '\f';
						break;
					case 'n':
						t.data.const_int = '\n';
						break;
					case 'r':
						t.data.const_int = '\r';
						break;
					case 't':
						t.data.const_int = '\t';
						break;
					case 'v':
						t.data.const_int = '\v';
						break;
					case '0':
					case '1':
					case '2':
					case '3':
					case '4':
					case '5':
					case '6':
					case '7':
					case 'x':
						fprintf(stderr, "escape sequence not implemented\n");
						exit(2);
					default:
						fprintf(stderr, "invalid escape sequence '%c'\n", buffer[place+1]);
						exit(1);
				}
				place += 3;
			} else {
				t.data.const_int = buffer[place];
				place += 2;
			}

			push_token(&arr, t);
			goto process_next_token;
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

		fprintf(stderr, "Error, no tokens known starting with %d\n", buffer[place]);
		exit(1);
	}

	return arr;
}

void print_keyword_token(Token t) {
	printf("Keyword: ");
	for (int i = 0; i <  NUM_KEYWORDS; i++) {
		if (t.data.keyword == keyword_table[i].keyword_name) {
			char *s = keyword_table[i].keyword_str;

			while (*s) {
				putchar(*s++ & ~0x20);
			}
		}
	}
}

void print_symbol_token(Token t) {
	printf("Symbol: ");
	for (int i = 0; i < NUM_SYMBOLS; i++) {
		if (t.data.symbol == symbol_table[i].symbol_type) {
			char *s = symbol_table[i].symbol_name;

			while (*s) {
				putchar(*s++ & ~0x20);
			}
		}
	}
}

void stringify_token(Token t) {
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

void print_c_file(TokenDArr arr) {
	for (int i = 0; i < arr.size; i++) {
		Token t = arr.head[i];
		switch (t.type) {
			case CONST_INT:
				printf("%ld ", t.data.const_int);
				break;
			case CONST_FLOAT:
				printf("%lf ", t.data.const_float);
				break;
			case IDENTIFIER:
				print_str_v(t.data.identifier);
				putchar(' ');
				break;
			case SYMBOL:
				for (int i = 0; i < NUM_SYMBOLS; i++) {
					if (t.data.symbol == symbol_table[i].symbol_type) {
						printf("%s ", symbol_table[i].symbol_str);
					}
				}
				if (t.data.symbol == SEMI) {
					putchar('\n');
				}
				break;
			case KEYWORD:
				for (int i = 0; i < NUM_KEYWORDS; i++) {
					if (t.data.keyword == keyword_table[i].keyword_name) {
						printf("%s ", keyword_table[i].keyword_str);
					}
				}
				break;
			case STRING_LIT:
				putchar('"');
				for (int i = 0; i < t.data.string_lit.len; i++) {
					char c = t.data.string_lit.start[i];
					if (c == '\\' || c == '"' || c == '\'') {
						putchar('\\');
						putchar(c);
					} else if (c == '\t') {
						putchar('\\');
						putchar('t');
					} else if (c == '\n') {
						putchar('\\');
						putchar('n');
					} else if (isprint(c)) {
						putchar(c);
					} else {
						fprintf(stderr, "Escape code for %d not implemented\n", c);
						exit(2);
					}
				}
				putchar('"');
		}
	}
	putchar('\n');
}
