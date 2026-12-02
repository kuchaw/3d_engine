build:
	gcc -Wall -std=c99 src/*.c -lm -o renderer $(shell pkg-config --cflags --libs sdl2)
run: 
	./renderer
clean:
	rm -f renderer