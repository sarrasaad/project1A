#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include "ennemi.h"

int main() {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Horror Game 👻",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          800, 600,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }


    SDL_Texture *background = IMG_LoadTexture(renderer, "background.bmp");
    if (!background) {
        printf("IMG_LoadTexture Error: %s\n", IMG_GetError());
    }


    SDL_Texture *playerTex = IMG_LoadTexture(renderer, "joueur.png");
    if (!playerTex) {
        printf("IMG_LoadTexture Error: %s\n", IMG_GetError());
    }

    SDL_Rect joueur;
    joueur.x = 100;
    joueur.y = 100;
    joueur.w = 50; 
    joueur.h = 50; 


    Ennemi e;
    heartpick hp;
    initEnnemi(&e, renderer); 
    initHeartpick(&hp, renderer, 200, 100);
    SDL_Event event;
    int running = 1;
    int hitCooldown = 0;

    while (running) {        
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = 0;
        }

        const Uint8 *keystate = SDL_GetKeyboardState(NULL);
        if (keystate[SDL_SCANCODE_UP]) joueur.y -= 5;
        if (keystate[SDL_SCANCODE_DOWN]) joueur.y += 5;
        if (keystate[SDL_SCANCODE_LEFT]) joueur.x -= 5;
        if (keystate[SDL_SCANCODE_RIGHT]) joueur.x += 5;
        if (keystate[SDL_SCANCODE_P]) e.level = 2;
        if (keystate[SDL_SCANCODE_O]) e.level = 1;
        if (keystate[SDL_SCANCODE_Q]  && hitCooldown == 0) {
            e.health--;
            e.blesse = 1;
            hitCooldown = 5;
            if (e.health <= 0) {
                printf("ENEMY DEAD 💀\n");
            }
        };

        if (hitCooldown > 0) hitCooldown--; 


        SDL_RenderClear(renderer);

        updateAnimation(&hp.anim);
        
        SDL_RenderCopy(renderer, background, NULL, NULL); 
        SDL_RenderCopy(renderer, playerTex, NULL, &joueur);
        afficherEnnemi(e, renderer);
        afficherHeartpick(hp, renderer);
        SDL_RenderPresent(renderer);


        deplacerEnnemiAi(&e, joueur);


        if (collision(joueur, e.pos)) {
            //running = 0;
            printf("GAME OVER 💀\n");
        }

        if (collision(joueur, hp.pos) && hp.show){
            hp.show = 0;
            printf("9alb");
        }

        if(e.blesse == 1)
        {
            SDL_Delay(200);
            e.blesse = 0;
        }

        SDL_Delay(16);
    }


    SDL_DestroyTexture(background);
    SDL_DestroyTexture(playerTex);
    SDL_DestroyTexture(e.animRight.texture);
    SDL_DestroyTexture(e.animLeft.texture);
    SDL_DestroyTexture(e.heartFull);
    SDL_DestroyTexture(e.heartEmpty);
    SDL_DestroyTexture(e.heart1);
    SDL_DestroyTexture(e.heart2);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
