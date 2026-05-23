#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "parsing.h"
#include "str_v.h"
#include "symbol_table.h"

void _print_syntax_tree(SyntaxNode *node, int depth) {
	for (int i = 0; i < depth; i++) {
		printf("| ");
	}
	print_str_v(node->type);

	if (node->token != NULL) {
		printf(": ");
		stringify_token(*node->token);
	}

	printf("\n");

	for (int i = 0; i < node->num_children; i++) {
		_print_syntax_tree(node->children[i], depth+1);
	}
}

void print_syntax_tree(SyntaxNode *root) {
	_print_syntax_tree(root, 0);
}

uint64_t place;
TokenDArr tokens;

SyntaxNode *primary_expression   ();
SyntaxNode *postfix_expression   ();
SyntaxNode *postfix_tail         ();
SyntaxNode *argument_list        ();
SyntaxNode *argument_tail        ();
SyntaxNode *unary_expression     ();
SyntaxNode *type_name            ();
SyntaxNode *cast_expression      ();
SyntaxNode *mult_expression      ();
SyntaxNode *mult_tail            ();
SyntaxNode *add_expression       ();
SyntaxNode *add_tail             ();
SyntaxNode *shift_expression     ();
SyntaxNode *shift_tail           ();
SyntaxNode *relational_expression();
SyntaxNode *relational_tail      ();
SyntaxNode *equality_expression  ();
SyntaxNode *equality_tail        ();
SyntaxNode *bw_and_expression    ();
SyntaxNode *bw_and_tail          ();
SyntaxNode *bw_xor_expression    ();
SyntaxNode *bw_xor_tail          ();
SyntaxNode *bw_or_expression     ();
SyntaxNode *bw_or_tail           ();
SyntaxNode *logic_and_expression ();
SyntaxNode *logic_and_tail       ();
SyntaxNode *logic_or_expression  ();
SyntaxNode *logic_or_tail        ();
SyntaxNode *conditional_op       ();
SyntaxNode *assignment_expression();
SyntaxNode *expression           ();
SyntaxNode *expression_tail      ();

uint8_t peek_symbol(SymbolType symbol) {
	return tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == symbol;
}

uint8_t accept_keyword(KeywordName keyword) {
	if (place >= tokens.size) { return 0; }
	if (tokens.head[place].type == KEYWORD && tokens.head[place].data.keyword == keyword) {
		place++;
		return 1;
	}
	return 0;
}

uint8_t accept_symbol(SymbolType symbol) {
	if (place >= tokens.size) { return 0; }
	if (tokens.head[place].type == SYMBOL && tokens.head[place].data.symbol == symbol) {
		place++;
		return 1;
	}
	return 0;
}

SyntaxNode *node_from_token(Token *t, str_v type) {
	SyntaxNode *n = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	n->type = type;
	n->num_children = 0;
	n->children = NULL;
	n->token = t;

	return n;
}

SyntaxNode *new_epsilon() {
	SyntaxNode *n = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	n->type = str_to_str_v("epsilon");
	n->num_children = 0;
	n->children = NULL;
	n->token = NULL;

	return n;
}

SyntaxNode *primary_expression() {
	SyntaxNode *primary_expr;

	if (accept_symbol(OPEN_PAREN)) {
		SyntaxNode *expr;
		if (!(expr = expression())) { return NULL; }
		if (!accept_symbol(CLOSE_PAREN)) { return NULL; }

		primary_expr = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		primary_expr->type = str_to_str_v("paren'd expr");
		primary_expr->token = NULL;
		primary_expr->num_children = 1;
		primary_expr->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));

		primary_expr->children[0] = expr;

		return primary_expr;
	}

	if (tokens.head[place].type == CONST_FLOAT || tokens.head[place].type == CONST_INT) {
		return node_from_token(&tokens.head[place++], str_to_str_v("constant"));
	}

	if (tokens.head[place].type == STRING_LIT) {
		return node_from_token(&tokens.head[place++], str_to_str_v("string_lit"));
	}

	if (tokens.head[place].type == IDENTIFIER) {
		return node_from_token(&tokens.head[place++], str_to_str_v("identifier"));
	}

	return NULL;
}

SyntaxNode *postfix_expression() {
	printf("postfix_expression\n");
	SyntaxNode *primary_expr, *tail;
	if (!(primary_expr = primary_expression())) { return NULL; }
	if (!(tail = postfix_tail())) { return NULL; }

	SyntaxNode *postfix_expr = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	postfix_expr->type = str_to_str_v("postfix_expression");
	postfix_expr->token = NULL;
	postfix_expr->num_children = 2;
	postfix_expr->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode **));

	postfix_expr->children[0] = primary_expr;
	postfix_expr->children[1] = tail;

	return postfix_expr;
}

SyntaxNode *postfix_tail() {
	printf("postfix_tail\n");
	// Array Access
	if (accept_symbol(OPEN_SQUARE)) {
		printf("\tarr acc\n");
		SyntaxNode *idx, *tail, *result;
		if (!(idx = expression())) { return NULL; }
		if (!accept_symbol(CLOSE_SQUARE)) { return NULL; }
		if (!(tail = postfix_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("array_access");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(3*sizeof(SyntaxNode **));
		result->children[0] = idx;
		result->children[1] = tail;

		return result;
	}

	if (accept_symbol(OPEN_PAREN)) {
		printf("fun call\n");
		SyntaxNode *result, *args, *tail;

		if (!(args = argument_list())) { return NULL; }
		if (!accept_symbol(CLOSE_PAREN)) { return NULL; }
		if (!(tail = postfix_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("function_call");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode **));
		result->children[0] = args;
		result->children[1] = tail;

		return result;
	}

	if (accept_symbol(DOT)) {
		SyntaxNode *result, *tail;
		if (tokens.head[place].type != IDENTIFIER) { return NULL; }
		if (!(tail = postfix_tail())) { return NULL; }

		result = node_from_token(&tokens.head[place], str_to_str_v("direct_access"));
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode **));
		result->children[0] = tail;

		return result;
	}

	if (accept_symbol(INDIRECT_ACCESS)) {
		SyntaxNode *result, *tail;
		if (tokens.head[place].type != IDENTIFIER) { return NULL; }
		if (!(tail = postfix_tail())) { return NULL; }

		result = node_from_token(&tokens.head[place], str_to_str_v("indirect_access"));
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode **));
		result->children[0] = tail;

		return result;
	}

	if (accept_symbol(INCREMENT)) {
		SyntaxNode *result, *tail;
		if (!(tail = postfix_tail())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("post_increment");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode **));
		result->children[0] = tail;

		return result;
	}

	if (accept_symbol(DECREMENT)) {
		SyntaxNode *result, *tail;
		if (!(tail = postfix_tail())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("post_decrement");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode **));
		result->children[0] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *unary_expression() {
	SyntaxNode *result, *expr;
	if (accept_symbol(INCREMENT)) {
		if (!(expr = unary_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("pre_increment");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(DECREMENT)) {
		if (!(expr = unary_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("pre_decrement");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(AMPERSAND)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("reference");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(ASTERISK)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("dereference");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(PLUS)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("unary_plus");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(MINUS)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("negate");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(BITWISE_NOT)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_not");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_symbol(EXCLAM)) {
		if (!(expr = cast_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("logical_not");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	if (accept_keyword(SIZEOF)) {
		if (accept_symbol(OPEN_PAREN)) {
			SyntaxNode *type;

			if (!(type = type_name())) { return NULL; }
			if (!accept_symbol(CLOSE_PAREN));

			result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
			result->type = str_to_str_v("sizeof_type");
			result->token = NULL;
			result->num_children = 1;
			result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
			result->children[0] = type;

			return result;
		}

		if (!(expr = unary_expression())) { return NULL; }
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("sizeof_expr");
		result->token = NULL;
		result->num_children = 1;
		result->children = (SyntaxNode **) malloc(sizeof(SyntaxNode *));
		result->children[0] = expr;

		return result;
	}
	return postfix_expression();
}

SyntaxNode *argument_list() {
	SyntaxNode *result, *arg, *tail;

	if (!(arg = assignment_expression())) { return new_epsilon(); }
	if (!(tail = argument_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("argument_list");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode **));

	result->children[0] = arg;
	result->children[1] = tail;

	return result;
}

SyntaxNode *argument_tail() {
	SyntaxNode *result, *arg, *tail;

	if (accept_symbol(COMMA)) {
		if (!(arg = assignment_expression())) { return NULL; }
		if (!(tail = argument_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("argument_tail");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode **));

		result->children[0] = arg;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *type_name() {
	printf("type_name\n");
	if (accept_keyword(FLOAT)) {
		return node_from_token(&tokens.head[place-1], str_to_str_v("type"));
	}

	return NULL;
}

SyntaxNode *cast_expression() {
	printf("cast_expression\n");
	uint64_t starting_place = place;
	if (accept_symbol(OPEN_PAREN)) {
		SyntaxNode *result, *type, *expr;
		if (!(type = type_name())) {
			place = starting_place;
			return primary_expression();
		}
		if (!accept_symbol(CLOSE_PAREN)) { return NULL; }
		if (!(expr = cast_expression())) {
			place = starting_place;
			return primary_expression();
		}
		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("type_cast");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = type;
		result->children[1] = expr;

		return result;
	}

	return unary_expression();
}

SyntaxNode *mult_expression() {
	printf("mult_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = cast_expression())) { return NULL; }
	if (!(tail = mult_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("mult_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *mult_tail() {
	printf("mult_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(ASTERISK)) {
		if (!(expr = cast_expression())) { return NULL; }
		if (!(tail = mult_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("multiply");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(DIVIDE)) {
		if (!(expr = cast_expression())) { return NULL; }
		if (!(tail = mult_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("divide");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(MODULO)) {
		if (!(expr = cast_expression())) { return NULL; }
		if (!(tail = mult_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("modulo");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *add_expression() {
	printf("add_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = mult_expression())) { return NULL; }
	if (!(tail = add_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("add_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *add_tail() {
	printf("add_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(PLUS)) {
		if (!(expr = mult_expression())) { return NULL; }
		if (!(tail = add_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("add");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(MINUS)) {
		if (!(expr = mult_expression())) { return NULL; }
		if (!(tail = add_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("subtract");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *shift_expression() {
	printf("shift_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = add_expression())) { return NULL; }
	if (!(tail = shift_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("shift_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *shift_tail() {
	printf("shift_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(LEFT_SHIFT)) {
		if (!(expr = add_expression())) { return NULL; }
		if (!(tail = shift_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("left_shift");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(RIGHT_SHIFT)) {
		if (!(expr = add_expression())) { return NULL; }
		if (!(tail = shift_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("right_shift");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *relational_expression() {
	printf("relational_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = shift_expression())) { return NULL; }
	if (!(tail = relational_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("relational_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *relational_tail() {
	printf("relational_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(GREATER_THAN)) {
		if (!(expr = shift_expression())) { return NULL; }
		if (!(tail = relational_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("greater_than");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(LESS_THAN)) {
		if (!(expr = shift_expression())) { return NULL; }
		if (!(tail = relational_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("less_than");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(GREATER_EQUAL)) {
		if (!(expr = shift_expression())) { return NULL; }
		if (!(tail = relational_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("greater_than_or_equal");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(LESS_EQUAL)) {
		if (!(expr = shift_expression())) { return NULL; }
		if (!(tail = relational_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("less_than_or_equal");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *equality_expression() {
	printf("equality_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = relational_expression())) { return NULL; }
	if (!(tail = equality_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("equality_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *equality_tail() {
	printf("equality_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(EQUAL)) {
		if (!(expr = relational_expression())) { return NULL; }
		if (!(tail = equality_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("equal");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}
	if (accept_symbol(NOT_EQUAL)) {
		if (!(expr = relational_expression())) { return NULL; }
		if (!(tail = equality_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("not_equal");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *bw_and_expression() {
	printf("bw_and_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = equality_expression())) { return NULL; }
	if (!(tail = bw_and_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("bw_and_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *bw_and_tail() {
	printf("bw_and_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(AMPERSAND)) {
		if (!(expr = equality_expression())) { return NULL; }
		if (!(tail = bw_and_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_and");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *bw_xor_expression() {
	printf("bw_xor_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = bw_and_expression())) { return NULL; }
	if (!(tail = bw_xor_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("bw_xor_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *bw_xor_tail() {
	printf("bw_xor_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(BITWISE_XOR)) {
		if (!(expr = bw_and_expression())) { return NULL; }
		if (!(tail = bw_xor_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_xor");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *bw_or_expression() {
	printf("bw_or_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = bw_xor_expression())) { return NULL; }
	if (!(tail = bw_or_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("bw_or_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *bw_or_tail() {
	printf("bw_or_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(BITWISE_OR)) {
		if (!(expr = bw_xor_expression())) { return NULL; }
		if (!(tail = bw_or_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_or");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *logic_and_expression() {
	printf("logic_and_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = bw_or_expression())) { return NULL; }
	if (!(tail = logic_and_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("logical_and_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *logic_and_tail() {
	printf("logic_and_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(LOGICAL_AND)) {
		if (!(expr = bw_or_expression())) { return NULL; }
		if (!(tail = logic_and_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("logical_and");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *logic_or_expression() {
	printf("logic_or_expression\n");
	SyntaxNode *result, *expr, *tail;
	if (!(expr = logic_and_expression())) { return NULL; }
	if (!(tail = logic_or_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("logical_or_expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *logic_or_tail() {
	printf("logic_or_tail\n");
	SyntaxNode *result, *expr, *tail;
	if (accept_symbol(LOGICAL_OR)) {
		if (!(expr = logic_and_expression())) { return NULL; }
		if (!(tail = logic_or_tail())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("logical_or");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = tail;

		return result;
	}

	return new_epsilon();
}

SyntaxNode *conditional_op() {
	printf("conditional\n");
	SyntaxNode *result, *condition, *a, *b;

	if (!(condition = logic_or_expression())) { return NULL; }
	if (!accept_symbol(QUESTION)) { return condition; }
	if (!(a = expression())) { return NULL; }
	if (!accept_symbol(COLON)) { return NULL; }
	if (!(b = conditional_op())) { return NULL; }


	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("conditional");
	result->token = NULL;
	result->num_children = 3;
	result->children = (SyntaxNode **) malloc(3*sizeof(SyntaxNode *));
	result->children[0] = condition;
	result->children[1] = a;
	result->children[2] = b;

	return result;
}

SyntaxNode *assignment_expression() {
	printf("assignment_expression\n");
	uint64_t starting_place = place;
	SyntaxNode *result, *expr, *val;
	if (!(expr = unary_expression())) { goto not_assignment; }
	if (accept_symbol(ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(MUL_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("multiply_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(DIV_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("divide_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(ADD_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("add_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(SUB_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("subtract_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(BITWISE_AND_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_and_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(BITWISE_OR_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_or_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(BITWISE_XOR_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("bitwise_xor_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(LEFT_SHIFT_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("left_shift_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}
	if (accept_symbol(RIGHT_SHIFT_ASSIGN)) {
		if (!(val = assignment_expression())) { return NULL; }

		result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
		result->type = str_to_str_v("right_shift_assign");
		result->token = NULL;
		result->num_children = 2;
		result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
		result->children[0] = expr;
		result->children[1] = val;

		return result;
	}

not_assignment:
	place = starting_place;
	return conditional_op();
}

SyntaxNode *expression() {
	printf("expression\n");
	SyntaxNode *result, *expr, *tail;

	if (!(expr = assignment_expression())) { return NULL; }
	if (!(tail = expression_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *expression_tail() {
	SyntaxNode *result, *expr, *tail;
	if (!accept_symbol(COMMA)) { return new_epsilon(); }

	if (!(expr = expression())) { return NULL; }
	if (!(tail = expression_tail())) { return NULL; }

	result = (SyntaxNode *) malloc(sizeof(SyntaxNode));
	result->type = str_to_str_v("expression");
	result->token = NULL;
	result->num_children = 2;
	result->children = (SyntaxNode **) malloc(2*sizeof(SyntaxNode *));
	result->children[0] = expr;
	result->children[1] = tail;

	return result;
}

SyntaxNode *match_tokens(TokenDArr ts) {
	place = 0;
	tokens = ts;

	SyntaxNode *result = expression();

	return result;
}

void free_syntax_tree(SyntaxNode *node) {

	if (node->num_children != 0) {
		for (int i = 0; i < node->num_children; i++) {
			free_syntax_tree(node->children[i]);
		}

		free(node->children);
	}

	free(node);
}
