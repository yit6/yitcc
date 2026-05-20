#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "str_v.h"

void print_str_v(str_v s) {
	for (int i = 0; i < s.len; i++) {
		putchar(s.start[i]);
	}
}

void dbg_str_v(str_v s) {
	if (s.len < 0) {
		fprintf(stderr, "Negative length :(\n");
		return;
	}

	printf("len: %ld, \"", s.len);
	print_str_v(s);
	printf("\"\n");
}

str_v num_to_str_v(uint64_t num) {
	str_v out;
	out.start = (char *) malloc(30);
	snprintf(out.start, 30, "%ld", num);
	out.start = realloc(out.start, strlen(out.start));
	out.len = strlen(out.start);

	return out;
}

str_v str_to_str_v(char *in) {
	str_v out;
	out.len = strlen(in);
	out.start = in;

	return out;
}

str_v trim(str_v sv) {
	
	// trim front
	while(isspace(*sv.start) && sv.len > 0) {
		sv.start++;
		sv.len--;
	}

	// trim back
	while(isspace(sv.start[sv.len-1]) && sv.len > 0) {
		sv.len--;
	}

	return sv;
}

uint8_t str_v_eq(str_v a, str_v b) {
	if (a.len != b.len) { return 0; }
	
	for (int i = 0; i < a.len; i++) {
		if (a.start[i] != b.start[i]) {
			return 0;
		}
	}

	return 1;
}

uint8_t str_v_eq_no_case(str_v a, str_v b) {
	if (a.len != b.len) { return 0; }
	
	for (int i = 0; i < a.len; i++) {
		if ((a.start[i]|0x20) != (b.start[i]|0x20)) {
			return 0;
		}
	}

	return 1;
}
