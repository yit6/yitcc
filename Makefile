.SILENT:
.PHONY: all clean

all: yitcc-tok

clean:
	rm -f $(COBJS) yitcc-tok

CC = gcc
CFLAGS = -g -Wall -std=c99 -pedantic

CSOURCE = main.c str_v.c tokenize.c token_d_arr.c
CHEADERS = str_v.h tokenize.h token_d_arr.h
COBJS = $(patsubst %.c, %.o, $(CSOURCE))

yitcc-tok: $(COBJS) Makefile
	echo "Linking..."
	$(CC) $(CFLAGS) $(COBJS) -o yitcc-tok

%.o: %.c Makefile $(HEADERS)
	echo "Compiling $*.c..."
	$(CC) $(CFLAGS) $*.c -c
