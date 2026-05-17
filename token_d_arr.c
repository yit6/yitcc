#include <stdlib.h>
#include <stdio.h>

#include "tokenize.h"
#include "token_d_arr.h"

TokenDArr create_token_d_arr() {
	TokenDArr arr;
	arr.head = (Token *) malloc(16*sizeof(Token));
	arr.capacity = 16;
	arr.size = 0;

	return arr;
}

void push_token(TokenDArr *arr, Token t) {
	if (arr->capacity == arr->size) {
		arr->capacity *= 2;
		arr->head = realloc(arr->head, sizeof(Token)*arr->capacity);

		if (!arr->head) {
			fprintf(stderr, "Realloc error\n");
			exit(-1);
		}
	}

	arr->head[arr->size] = t;
	arr->size++;
}
