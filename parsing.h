#ifndef PARSING_H
#define PARSING_H

#include <stdint.h>

#include "tokenize.h"
#include "str_v.h"

typedef struct {
	str_v result;
	uint64_t rule_len;
	str_v *symbols;
} ParsingRule;

typedef struct syntaxNode {
	str_v type;
	struct syntaxNode **children;
	uint64_t num_children;
	Token *token;
} SyntaxNode;

void print_syntax_tree(SyntaxNode *root);
void free_syntax_tree(SyntaxNode *root);
SyntaxNode *match_tokens(TokenDArr tokens);

#endif
