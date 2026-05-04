#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "tokenize.h"
#include "str_v.h"

struct token parse_str_v(str_v s) {

	struct token t;

	if (s.len == 0) {
		fprintf(stderr, "What?\n");
		exit(1);
	}

	switch (s.start[0]) {
		case '}':
			t.type = CURLY_CLOSE;
			return t;
		case '{':
			t.type = CURLY_OPEN;
			return t;
		case ']':
			t.type = SQUARE_CLOSE;
			return t;
		case '[':
			t.type = SQUARE_OPEN;
			return t;
		case ')':
			t.type = PAREN_CLOSE;
			return t;
		case '(':
			t.type = PAREN_OPEN;
			return t;
		case ';':
			t.type = SEMI;
			return t;
	}

	if (isdigit(s.start[0])) {
		t.type = NUMBER;

		char *buf = malloc(s.len+1);
		memcpy(buf, s.start, s.len);
		buf[s.len] = 0;

		t.data.number = atoi(buf);

		free(buf);

		return t;
	}

	t.type = NAME;
	t.data.name = s;

	return t;
}

str_v stringify_token(struct token t) {
	str_v out, num_sv;

	switch (t.type) {
		case CURLY_CLOSE:
			out = str_to_str_v("CURLY_CLOSE");
			break;
		case CURLY_OPEN:
			out = str_to_str_v("CURLY_OPEN");
			break;
		case SQUARE_CLOSE:
			out = str_to_str_v("SQUARE_CLOSE");
			break;
		case SQUARE_OPEN:
			out = str_to_str_v("SQUARE_OPEN");
			break;
		case PAREN_CLOSE:
			out = str_to_str_v("PAREN_CLOSE");
			break;
		case PAREN_OPEN:
			out = str_to_str_v("PAREN_OPEN");
			break;
		case SEMI:
			out = str_to_str_v("SEMI");
			break;
		case NUMBER:
			num_sv = num_to_str_v(t.data.number);
			out.start = (char *) malloc(num_sv.len+8);
			out.len = num_sv.len + 8;
			memcpy(out.start, "Number: ", 8);
			memcpy(out.start+8, num_sv.start, num_sv.len);

			break;
		case NAME:
			out.start = malloc(6+t.data.name.len);
			memcpy(out.start, "Name: ",6);
			memcpy(out.start+6, t.data.name.start, t.data.name.len);
			out.len = t.data.name.len+6;
		case KEYWORD:
			switch (t.data.keyword) {
				case ELSE:
					out.start = (char *) malloc(7+6);
					memcpy(out.start, "Keyword: else", 7+6);
					out.len = 7+6;
					break;
				case FOR:
					out.start = (char *) malloc(7+5);
					memcpy(out.start, "Keyword: for", 7+5);
					out.len = 7+5;
					break;
				case IF:
					out.start = (char *) malloc(7+4);
					memcpy(out.start, "Keyword: if", 7+4);
					out.len = 7+4;
					break;
				case WHILE:
					out.start = (char *) malloc(7+7);
					memcpy(out.start, "Keyword: while", 7+7);
					out.len = 7+7;
					break;
			}
			break;

		default:
			break;
	}

	return out;
}
