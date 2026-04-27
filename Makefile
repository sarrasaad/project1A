game:main.o minimap.o
	gcc main.o minimap.o -o game -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -g
main.o:main.c
	gcc -c main.c -g
minimap.o:minimap.c
	gcc -c minimap.c -g
