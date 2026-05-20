#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "parsing.h"
#include "str_v.h"

int main(int argc, char **argv) {

	if (argc < 2) {
		fprintf(stderr, "No file provided");
		exit(1);
	}

	FILE *fp = fopen(argv[1], "r");
	if (!fp) {
		fprintf(stderr, "Failed to open file \"%s\"\n", argv[1]);
		exit(1);
	}

	fseek(fp, 0, SEEK_END);
	uint64_t f_len = ftell(fp);
	rewind(fp);

	char *file_data = (char *) malloc(f_len);
	fread(file_data, f_len, 1, fp);
	fclose(fp);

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

	fp = fopen("parse_rules.txt", "r");
	if (!fp) {
		fprintf(stderr, "Failed to open rules file\n");
		exit(1);
	}

	RuleDArr rule_arr = rules_from_file(fp);
	fclose(fp);

	printf("Tokens (%ld):\n", token_arr.size);
	for (int i = 0; i < token_arr.size; i++) {
		stringify_token(token_arr.head[i]);
		printf("\n");
	}
	printf("\n");

	SyntaxNode *root = match_tokens(token_arr, rule_arr);

	if (root != NULL) {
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
	free_rule_d_arr(&rule_arr);
}
