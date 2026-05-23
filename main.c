#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "parsing.h"
#include "str_v.h"

int main(int argc, char **argv) {

	char *file_data;
	uint64_t f_len = 0;

	if (argc == 2) {
		FILE *fp = fopen(argv[1], "r");
		if (!fp) {
			fprintf(stderr, "Failed to open file \"%s\"\n", argv[1]);
			exit(1);
		}

		fseek(fp, 0, SEEK_END);
		f_len = ftell(fp);
		rewind(fp);

		file_data = (char *) malloc(f_len);
		fread(file_data, f_len, 1, fp);
		fclose(fp);
	} else {
		printf("Expression: ");
		file_data = (char *) malloc(1000);
		char c;
		while ((c = getchar()) != EOF && c != '\n') {
			file_data[f_len++] = c;
		};
	}

	TokenDArr token_arr = tokenize_buffer(file_data, f_len);
	free(file_data);

	if (strcmp(argv[0], "./yitcc-tok") == 0) {
		printf("Tokens (%ld):\n", token_arr.size);
		for (int i = 0; i < token_arr.size; i++) {
			stringify_token(token_arr.head[i]);
			if (token_arr.head[i].type == IDENTIFIER) {
				free(token_arr.head[i].data.identifier.start);
			}
			printf("\n");
		}
		printf("\n");

		free(token_arr.head);

		return 0;
	}


	printf("Tokens (%ld):\n", token_arr.size);
	for (int i = 0; i < token_arr.size; i++) {
		stringify_token(token_arr.head[i]);
		printf("\n");
	}
	printf("\n");

	SyntaxNode *root = match_tokens(token_arr);

	if (root != NULL) {
		printf("\n\nfound this match:\n");
		print_syntax_tree(root);
		free_syntax_tree(root);
	} else {
		printf("failed to match\n");
	}

	for (int i = 0; i < token_arr.size; i++) {
		if (token_arr.head[i].type == IDENTIFIER) {
			free(token_arr.head[i].data.identifier.start);
		}
	}

	free(token_arr.head);
}
