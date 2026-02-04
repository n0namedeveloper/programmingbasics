CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wconversion
LDLIBS=-lm
OUTPUT=ps4

all: $(OUTPUT)

$(OUTPUT): main.o bmp.o transformations.o
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

bmp.o: bmp.c
	$(CC) $(CFLAGS) -c $< -o $@

transformations.o: transformations.c
	$(CC) $(CFLAGS) -c $< -o $@

cppcheck:
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 main.c bmp.c transformations.c

clean:
	rm -rf *.o $(OUTPUT)
