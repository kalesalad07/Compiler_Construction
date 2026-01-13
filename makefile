#Group Number: 41
#Ishaan Kale - 2022A7PS0084P
#Adithya Chittem - 2022A7PS0012P
#Deepan Roy - 2022A7PS0004P
#Ashish Goel - 2022A7PS0009P
#Aryan Raju Mandapati - 2022A7PS0158P
#Vandit Shah - 2022A7PS0153P

CC = gcc

SRCS = driver.c double_buffer.c hash_tables.c lexer.c grammar_parser.c parse_table.c parser.c
OBJS = $(SRCS:.c=.o)

stage1exe: $(OBJS)
	$(CC) -o stage1exe $(OBJS) -lm

%.o: %.c
	$(CC) -c $< -o $@

clean:
	rm -f $(OBJS) stage1exe