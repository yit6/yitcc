#ifndef TOK_D_ARR
#define TOK_D_ARR

#include <stdint.h>

#include "tokenize.h"

typedef struct {
	token *head;
	uint64_t capacity;
	uint64_t size;
} token_d_arr;

token_d_arr create_token_d_arr();
void push_token(token_d_arr *arr, token t);

#endif
