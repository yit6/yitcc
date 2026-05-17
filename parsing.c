#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "parsing.h"
#include "str_v.h"

RuleDArr create_rule_d_arr() {
	RuleDArr arr;
	arr.head = (ParsingRule *) malloc(16*sizeof(ParsingRule));
	arr.capacity = 16;
	arr.size = 0;

	return arr;
}

void push_rule(RuleDArr *arr, ParsingRule r) {
	if (arr->capacity == arr->size) {
		arr->capacity *= 2;
		arr->head = realloc(arr->head, sizeof(ParsingRule)*arr->capacity);

		if (!arr->head) {
			fprintf(stderr, "Realloc error\n");
			exit(-1);
		}
	}

	arr->head[arr->size] = r;
	arr->size++;
}

void free_rule_d_arr(RuleDArr *arr) {
	for (int i = 0; i < arr->size; i++) {
		for (int j = 0; j < arr->head[i].rule_len; j++) {
			free(arr->head[i].symbols[j].start);
		}
		free(arr->head[i].symbols);
		free(arr->head[i].result.start);
	}

	free(arr->head);
}

RuleDArr rules_from_file(FILE *fp) {
	RuleDArr arr = create_rule_d_arr();
	ParsingRule r;
	char *buffer = malloc(10);
	uint64_t buff_size = 10;
	uint64_t str_len = 0;
	char c;

reading_result_name:
	c = fgetc(fp);
	if (c == EOF) {
		free(buffer);
		return arr;
	}
	if (isspace(c)) {
		goto reading_result_name;
	}
	if (c == '=') {
		r.rule_len = 0;
		r.result.len = str_len;
		r.result.start = malloc(str_len);
		memcpy(r.result.start, buffer, str_len);
		str_len = 0;

		r.symbols = (str_v *) malloc(sizeof(str_v));
		goto reading_symbol_names;
	}
	if (str_len == buff_size) {
		buff_size *= 2;
		buffer = realloc(buffer, buff_size);
	}
	buffer[str_len++] = c;
	goto reading_result_name;

reading_symbol_names:
	c = fgetc(fp);
	if (c == EOF) {
		free(buffer);
		return arr;
	}
	if (isspace(c)) {
		goto reading_symbol_names;
	}
	if (c == ';') {
		r.rule_len++;
		r.symbols = (str_v *) realloc(r.symbols, sizeof(str_v)*r.rule_len);
		r.symbols[r.rule_len-1].len = str_len;
		r.symbols[r.rule_len-1].start = malloc(str_len);
		memcpy(r.symbols[r.rule_len-1].start, buffer, str_len);
		str_len = 0;
		push_rule(&arr, r);
		goto reading_result_name;
	}
	if (c == ',') {
		r.rule_len++;
		r.symbols = (str_v *) realloc(r.symbols, sizeof(str_v)*r.rule_len);
		r.symbols[r.rule_len-1].len = str_len;
		r.symbols[r.rule_len-1].start = malloc(str_len);
		memcpy(r.symbols[r.rule_len-1].start, buffer, str_len);
		str_len = 0;
		goto reading_symbol_names;
	}
	if (str_len == buff_size) {
		buff_size *= 2;
		buffer = realloc(buffer, buff_size);
	}
	buffer[str_len++] = c;
	goto reading_symbol_names;
}

void stringify_rule(ParsingRule r) {
	print_str_v(r.result);
	printf(" = ");
	for (int i = 0; i < r.rule_len; i++) {
		print_str_v(r.symbols[i]);
		if (i != r.rule_len-1) { printf(", "); }
	}
	printf(";");
}

void _print_syntax_tree(SyntaxNode *node, int depth) {
	for (int i = 0; i < depth; i++) {
		printf("| ");
	}
	print_str_v(node->type);
	printf("\n");

	for (int i = 0; i < node->num_children; i++) {
		_print_syntax_tree(node->children[i], depth+1);
	}
}

void print_syntax_tree(SyntaxNode *root) {
	_print_syntax_tree(root, 0);
}

uint64_t place;

uint8_t match_terminal(TokenDArr tokens, SyntaxNode *node) {
	if (str_v_eq(node->type, str_to_str_v("constant"))) {
		if (tokens.head[place].type == CONST_INT || tokens.head[place].type == CONST_FLOAT) {
			place++;
			return 1;
		}
	} else if (str_v_eq(node->type, str_to_str_v("open_paren"))) {
		if (tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == OPEN_PAREN) {
			place++;
			return 1;
		}
	} else if (str_v_eq(node->type, str_to_str_v("close_paren"))) {
		if (tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == CLOSE_PAREN) {
			place++;
			return 1;
		}
	} else if (str_v_eq(node->type, str_to_str_v("plus"))) {
		if (tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == PLUS) {
			place++;
			return 1;
		}
	} else if (str_v_eq(node->type, str_to_str_v("asterisk"))) {
		if (tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == ASTERISK) {
			place++;
			return 1;
		}
	}

	return 0;
}

uint8_t match_token(TokenDArr tokens, RuleDArr rules, SyntaxNode *node, int depth) {
	if (place >= tokens.size) { return 0; }

	RuleDArr matches = create_rule_d_arr();
	uint64_t starting_place = place;

	for (int i = 0; i < rules.size; i++) {
		if (str_v_eq(rules.head[i].result, node->type)) {
			push_rule(&matches, rules.head[i]);
		}
	}

	// check if terminal node
	if (matches.size == 0) {

		uint8_t res = match_terminal(tokens, node);
		node->num_children = 0;

		free(matches.head);
		return res;
	}

	for (int i = 0; i < matches.size; i++) {
		place = starting_place;
		ParsingRule match = matches.head[i];

		node->num_children = 0;
		node->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *)*match.rule_len);

		for (int j = 0; j < match.rule_len; j++) {
			SyntaxNode *child = (SyntaxNode *) malloc(sizeof(SyntaxNode));
			node->num_children++;
			node->children[j] = child;
			child->type = match.symbols[j];
			child->num_children = 0;

			if (!match_token(tokens, rules, child, depth+1)) {
				goto rule_not_match;
			}
		}
		free(matches.head);
		return 1;

rule_not_match:
		for (int i = 0; i < node->num_children; i++) {
			free_syntax_tree(node->children[i]);
		}
		free(node->children);
	}

	free(matches.head);
	return 0;
}

SyntaxNode *match_tokens(TokenDArr tokens, RuleDArr rules) {
	place = 0;
	SyntaxNode *root = (SyntaxNode*) malloc(sizeof(SyntaxNode));

	root->type = str_to_str_v("add_expression");
	uint8_t res = match_token(tokens, rules, root, 0);

	if (res) {
		printf("matched it!\n");
		return root;
	} else {
		printf("failed to match\n");
		return NULL;
	}
}

void free_syntax_tree(SyntaxNode *node) {

	for (int i = 0; i < node->num_children; i++) {
		free_syntax_tree(node->children[i]);
	}
	
	if (node->num_children != 0) {
		free(node->children);
	}

	free(node);
}

void expand_node(SyntaxNode *n, RuleDArr arr, int depth) {
	if (depth == 0) {
		return;
	}

	RuleDArr matches = create_rule_d_arr();

	for (int i = 0; i < arr.size; i++) {
		if (str_v_eq(arr.head[i].result, n->type)) {
			push_rule(&matches, arr.head[i]);
		}
	}

	printf("Found %ld matches\n", matches.size);

	for (int i = 0; i < matches.size; i++) {
		stringify_rule(arr.head[i]);
		printf("\n");
	}

	if (matches.size == 0) {
		printf("terminal rule: ");
		print_str_v(n->type);
		printf("\n");
		return;
	}

	ParsingRule rule_to_use = matches.head[rand() % matches.size];
	printf("going with\n");
	stringify_rule(rule_to_use);
	printf("\n");

	n->num_children = rule_to_use.rule_len;
	n->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *)*rule_to_use.rule_len);

	for (int i = 0; i < rule_to_use.rule_len; i++) {
		n->children[i] = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		n->children[i]->type = rule_to_use.symbols[i];
		expand_node(n->children[i], arr, depth-1);
	}
}

void generate_pattern(RuleDArr arr) {
	SyntaxNode root;
	root.type = str_to_str_v("add_expression");

	expand_node(&root, arr, 18);
	print_syntax_tree(&root);
}
