.SILENT:
.PHONY: all clean

CC = gcc
CFLAGS = -g -Wall -std=c99 -pedantic

PROGS = yitcc-tok yitcc-parse
CSOURCE = main.c str_v.c tokenize.c token_d_arr.c parsing.c symbol_table.c
CHEADERS = str_v.h tokenize.h token_d_arr.h parsing.h symbol_table.h
COBJS = $(patsubst %.c, %.o, $(CSOURCE))

all: $(PROGS)

clean:
	rm -f $(COBJS) $(PROGS)

yitcc-tok: $(COBJS) Makefile
	echo "Linking..."
	$(CC) $(CFLAGS) $(COBJS) -o yitcc-tok

yitcc-parse: $(COBJS) Makefile
	echo "Linking..."
	$(CC) $(CFLAGS) $(COBJS) -o yitcc-parse

%.o: %.c Makefile $(HEADERS)
	echo "Compiling $*.c..."
	$(CC) $(CFLAGS) $*.c -c
