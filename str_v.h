#ifndef STRV

#include <stdint.h>

typedef struct string_view {
	char *start;
	uint64_t len;
} str_v;

void print_str_v(str_v s);
void dbg_str_v(str_v s);

str_v num_to_str_v(uint64_t);
str_v str_to_str_v(char *in);

#define STRV
#endif
