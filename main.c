#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenize.h"
#include "token_d_arr.h"
#include "str_v.h"

int main(int argc, char **argv) {

	if (argc < 2) {
		fprintf(stderr, "No file provided");
		exit(1);
	}

	FILE *fp = fopen(argv[1], "r");
	if (!fp) {
		fprintf(stderr, "Failed to open file \"%s\"", argv[1]);
		exit(1);
	}

	fseek(fp, 0, SEEK_END);
	uint64_t f_len = ftell(fp);
	rewind(fp);

	char *file_data = (char *) malloc(f_len);
	fread(file_data, f_len, 1, fp);
	fclose(fp);

	token_d_arr arr = tokenize_buffer(file_data, f_len);
	free(file_data);

	if (strcmp(argv[0], "./yitcc-tok") == 0) {
		printf("Tokens (%ld):\n", arr.size);
		for (int i = 0; i < arr.size; i++) {
			stringify_token(arr.head[i]);
			if (arr.head[i].type == IDENTIFIER) {
				free(arr.head[i].data.identifier.start);
			}
			printf("\n");
		}
		printf("\n");

		free(arr.head);

		return 0;
	}
}
