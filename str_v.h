#ifndef STRV

#include <stdint.h>

typedef struct string_view {
	char *start;
	int64_t len;
} str_v;

void print_str_v(str_v s);
void dbg_str_v(str_v s);

str_v num_to_str_v(uint64_t);
str_v str_to_str_v(char *in);

str_v trim(str_v in);
uint8_t str_v_eq(str_v a, str_v b);
uint8_t str_v_eq_no_case(str_v a, str_v b);

#define STRV
#endif
