CC = gcc
CFLAGS = -pedantic -g
CODEDIRS = src



CFILES=$(foreach D,$(CODEDIRS),$(wildcard $(D)/*.c))
OBJECTS=$(patsubst %.c,%.o,$(CFILES))
BINDIR = bin
BINNAME = main
BINARY = ${BINDIR}/${BINNAME}.exe


all: ${BINARY}

${BINARY}: ${OBJECTS} | ${BINDIR}
	${CC} -o $@ $^

${BINDIR}:
	mkdir -p ${BINDIR}

clean:
	rm -rf ${BINARY} ${OBJECTS}
