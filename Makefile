run: build
	./main

build: main.c lib/*.c
	gcc main.c lib/*.c -o main -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -std=c2x

