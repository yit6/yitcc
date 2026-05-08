#include <stdlib.h>
#include <stdio.h>

#include "tokenize.h"
#include "token_d_arr.h"

token_d_arr create_token_d_arr() {
	token_d_arr arr;
	arr.head = (token *) malloc(16*sizeof(token));
	arr.capacity = 16;
	arr.size = 0;

	return arr;
}

void push_token(token_d_arr *arr, token t) {
	if (arr->capacity == arr->size) {
		arr->capacity *= 2;
		arr->head = realloc(arr->head, sizeof(token)*arr->capacity);

		if (!arr->head) {
			fprintf(stderr, "Realloc error\n");
		}
	}

	arr->head[arr->size] = t;
	arr->size++;
}
