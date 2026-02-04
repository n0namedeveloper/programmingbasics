OUTPUT=ps1
CC=gcc 
CFLAGS=-Wall -Werror -std=c11 
LDLIBS=-lm
SOURSES=main.c bmp.c playfair.c

all: ps1

cppcheck:
	cppcheck .

$(OUTPUT): $(SOURSES)
	$(CC) $(CFLAGS) -o $(OUTPUT) $(SOURSES) $(LDFLAGS) $(LDLIBS)

main.o: main.c
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

bmp.o: bmp.c
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

playfair.o: playfair.c
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

clean:
	rm -rf *.o $(OUTPUT)

push:
	git commit -m "update"
	git push