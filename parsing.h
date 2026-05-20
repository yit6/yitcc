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

typedef struct {
	ParsingRule *head;
	uint64_t capacity;
	uint64_t size;
} RuleDArr;

RuleDArr create_rules_d_arr();
RuleDArr rules_from_file(FILE *fp);

void stringify_rule(ParsingRule r);
void generate_pattern(RuleDArr arr);
void print_syntax_tree(SyntaxNode *root);
void free_syntax_tree(SyntaxNode *root);
void free_rule_d_arr(RuleDArr *arr);
SyntaxNode *match_tokens(TokenDArr tokens, RuleDArr rules);

#endif
