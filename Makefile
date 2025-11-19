build:
	gcc -o tema2 main.c structs.c -g -std=c99 -std=gnu99

run:
	./tema2

clean:
	rm tema2

valgrind:
	valgrind --leak-check=full --track-origins=yes ./tema2