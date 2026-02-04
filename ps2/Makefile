CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wconversion
LDLIBS=-lm
OUTPUT=ps2

all: $(OUTPUT)

$(OUTPUT): main.o k.o hof.o ui.o
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

k.o: k.c
	$(CC) $(CFLAGS) -c $< -o $@

hof.o: hof.c
	$(CC) $(CFLAGS) -c $< -o $@

ui.o: ui.c
	$(CC) $(CFLAGS) -c $< -o $@

cppcheck:
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 main.c k.c hof.c ui.c

clean:
	rm -rf *.o $(OUTPUT)
