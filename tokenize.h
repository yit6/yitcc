#ifndef TOK
#define TOK

#include <stdint.h>

#include "str_v.h"

typedef enum {
	AUTO,
	DOUBLE,
	INT,
	STRUCT,
	BREAK,
	ELSE,
	LONG,
	SWITCH,
	CASE,
	ENUM,
	REGISTER,
	TYPEDEF,
	CHAR,
	EXTERN,
	RETURN,
	UNION,
	CONST,
	FLOAT,
	SHORT,
	UNSIGNED,
	CONTINUE,
	FOR,
	SIGNED,
	VOID,
	DEFAULT,
	GOTO,
	SIZEOF,
	VOLATILE,
	DO,
	IF,
	STATIC,
	WHILE,
} keyword_name;

typedef enum {
	OPEN_PAREN,
	CLOSE_PAREN,
	OPEN_SQUARE,
	CLOSE_SQUARE,
	OPEN_CURLY,
	CLOSE_CURLY,
	SEMI,
	COMA,
	DOT,
	COLON,
	INDIRECT_ACCESS,
	INCREMENT,
	DECREMENT,
	AMPERSAND,
	ASTERISK,
	PLUS,
	MINUS,
	EXCLAM,
	DIVIDE,
	MODULO,
	LEFT_SHIFT,
	RIGHT_SHIFT,
	GREATER_THAN,
	LESS_THAN,
	GREATER_EQUAL,
	LESS_EQUAL,
	EQUAL,
	NOT_EQUAL,
	BITWISE_NOT,
	BITWISE_XOR,
	BITWISE_OR,
	LOGICAL_AND,
	LOGICAL_OR,
	QUESTION,
	ASSIGN,
	MUL_ASSIGN,
	DIV_ASSIGN,
	ADD_ASSIGN,
	SUB_ASSIGN,
	MOD_ASSIGN,
	LEFT_SHIFT_ASSIGN,
	RIGHT_SHIFT_ASSIGN,
	BITWISE_AND_ASSIGN,
	BITWISE_OR_ASSIGN,
	BITWISE_XOR_ASSIGN,
} symbol_type;

typedef enum {
	KEYWORD,
	IDENTIFIER,
	CONST_INT,
	CONST_FLOAT,
	STRING_LIT,
	SYMBOL,
} token_type;

typedef union {
	keyword_name keyword;
	str_v identifier;
	uint64_t const_int;
	double const_float;
	str_v string_lit;
	symbol_type symbol;
} token_data;

typedef struct {
	token_type type;
	token_data data;
} token;

#include "token_d_arr.h"
token_d_arr tokenize_buffer(char *buffer, uint64_t len);
void stringify_token(token t);

#endif
