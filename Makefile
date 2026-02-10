run: build
	./main

build: main.c
	gcc main.c -o main -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -std=c2x

