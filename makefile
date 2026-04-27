all :
	gcc main.c ennemi.c -o ennemi -lSDL2 -lSDL2_image



run:
	./ennemi


clean:
	rm -f ennemi

