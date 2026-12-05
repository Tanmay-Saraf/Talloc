CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c17 -pedantic

TARGET  = talloc

all : ${TARGET}

${TARGET} : malloc.o
		${CC} ${CFLAGS} -o ${TARGET} malloc.o
malloc.o : malloc.c
			${CC} ${CFLAGS} -c malloc.c
clean : 
		rm -f malloc.o ${TARGET}
.PHONY : all clean