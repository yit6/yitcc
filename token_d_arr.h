#ifndef TOK_D_ARR
#define TOK_D_ARR

#include <stdint.h>

#include "tokenize.h"

typedef struct {
	Token *head;
	uint64_t capacity;
	uint64_t size;
} TokenDArr;

TokenDArr create_token_d_arr();
void push_token(TokenDArr *arr, Token t);

#endif
