#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define NUM_KEYWORDS 32
#define NUM_SYMBOLS 45

extern struct {
	char *keyword_str;
	keyword_name keyword_name;
} keyword_table[NUM_KEYWORDS];

extern struct {
	char *symbol_str;
	char *symbol_name;
	symbol_type symbol_type;
} symbol_table[NUM_SYMBOLS];

#endif
