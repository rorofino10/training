CC = gcc
CFLAGS = -pedantic -g
CODEDIRS = src



CFILES=$(foreach D,$(CODEDIRS),$(wildcard $(D)/*.c))
OBJECTS=$(patsubst %.c,%.o,$(CFILES))
BINARY = bin/main.exe


all: ${BINARY}

${BINARY}: ${OBJECTS}
	${CC} -o $@ $^

clean:
	rm -rf ${BINARY} ${OBJECTS}
