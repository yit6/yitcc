#include <stdio.h>
#include <stdlib.h>

#include "tokenize.h"
#include "str_v.h"

int main(int argc, char **argv) {
	str_v sv = str_to_str_v("[");

	dbg_str_v(sv);
	printf("\n");

	struct token t = parse_str_v(sv);
	free(sv.start);

	sv = stringify_token(t);
	print_str_v(sv);
	printf("\n");

	free(sv.start);
}
