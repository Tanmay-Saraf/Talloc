CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c17

TARGET  = output

all : ${TARGET}

output : malloc.o
		${CC} ${CFLAGS} -o ${TARGET} malloc.o
malloc.o : malloc.c
			${CC} ${CFLAGS} -c malloc.c
clean : 
		rm -f malloc.o ${TARGET}
.PHONY : all clean