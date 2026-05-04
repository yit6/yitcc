#include <stdint.h>

#include "str_v.h"

enum token_type {
	NUMBER,
	KEYWORD,
	NAME,

	CURLY_CLOSE,
	CURLY_OPEN,
	PAREN_CLOSE,
	PAREN_OPEN,
	SQUARE_CLOSE,
	SQUARE_OPEN,
	SEMI,
};

enum keyword {
	ELSE,
	FOR,
	IF,
	WHILE,
};

union token_data {
	uint64_t number;
	enum keyword keyword;
	str_v name;
};

struct token {
	enum token_type type;
	union token_data data;
};

struct token parse_str_v(str_v);
str_v stringify_token(struct token t);
