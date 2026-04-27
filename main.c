#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "minimap.h"

#define MAX_PLATFORMS 4

int main(int argc, char* argv[]) { 
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));

    SDL_Window* window = SDL_CreateWindow("Jeu - Collision BB + Animation",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Minimap mini;
    Player joueur;
    Platform platforms[MAX_PLATFORMS];
    int vitesse = 5;
    int quit = 0;
    int moving = 0;
    SDL_Event e;
    initMinimap(&mini, renderer);
    initPlayer(&joueur, renderer, "images/player_sprite.png", 4, 4);

   
    initPlatform(&platforms[0], renderer, 200, 200, 0, 0, 0, 0, 1, "images/platformer.png");
    initPlatform(&platforms[1], renderer, 400, 300, 0, 0, 0, 0, 1, "images/platformer.png");
    initPlatform(&platforms[2], renderer, 150, 250, 0, 0, 0, 0, 2, "images/platformer.png");
    initPlatform(&platforms[3], renderer, 500, 200, 0, 0, 0, 0, 2, "images/platformer.png");
    
    SDL_Surface* menu = IMG_Load("images/menu/menu.gif");
    SDL_Texture* menuTexture = SDL_CreateTextureFromSurface(renderer, menu);
    int isMenu = 1;
    int isQuitting = 0;
    SDL_Surface* menuQuit = IMG_Load("images/menu/save.gif");
    SDL_Texture* menuQuitTexture = SDL_CreateTextureFromSurface(renderer, menuQuit);
    
    while (!quit) {    
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                isQuitting = 1;
            };
        }

        if(isQuitting){
            SDL_Rect saveButton  = {255, 337, 135, 61};   
            SDL_Rect quitButton  = {508, 337, 135, 61};


            if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
            {    
                int mx = e.button.x;
                int my = e.button.y;
                if (mx >= saveButton.x && mx <= saveButton.x + saveButton.w &&
                    my >= saveButton.y && my <= saveButton.y + saveButton.h) {
                        
                        FILE* f = fopen("savegame.txt", "w");
                        if (f) {
                            fprintf(f, "%d\n", mini.level);
                            fprintf(f, "%d %d\n", joueur.posScreen.x, joueur.posScreen.y);
                            fprintf(f, "%d\n", joueur.direction);
                            fprintf(f, "%d %d\n", mini.backfirstLevel.camera_pos.x, mini.backfirstLevel.camera_pos.y);
                            fprintf(f, "%d %d\n", mini.backsecondLevel.camera_pos.x, mini.backsecondLevel.camera_pos.y);
                            fclose(f);
                            printf("Game saved to savegame.txt\n");
                            quit = 1;
                        } else {
                            printf("Failed to save game!\n");
                        }
                }
                if (mx >= quitButton.x && mx <= quitButton.x + quitButton.w &&
                        my >= quitButton.y && my <= quitButton.y + quitButton.h) {
                    quit = 1;
                }
            }

            SDL_RenderClear(renderer);
            SDL_RenderCopy(renderer, menuQuitTexture,  NULL, NULL);
            SDL_RenderPresent(renderer);
        }else
        {
            if(isMenu){
                SDL_Rect loadGame  = {400, 291, 192, 61};   
                SDL_Rect newGame  = {400, 376, 192, 61};
                
                if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
                {    
                    int mx = e.button.x;
                    int my = e.button.y;
                    if (mx >= newGame.x && mx <= newGame.x + newGame.w &&
                        my >= newGame.y && my <= newGame.y + newGame.h) {
                        isMenu = 0;
                    }
                    if (mx >= loadGame.x && mx <= loadGame.x + loadGame.w &&
                            my >= loadGame.y && my <= loadGame.y + loadGame.h) {
                        FILE* f = fopen("savegame.txt", "r");
                        if (f) {
                            int lvl, px, py, dir, c1x, c1y, c2x, c2y;
                            fscanf(f, "%d", &lvl);
                            fscanf(f, "%d %d", &px, &py);
                            fscanf(f, "%d", &dir);
                            fscanf(f, "%d %d", &c1x, &c1y);
                            fscanf(f, "%d %d", &c2x, &c2y);
                            fclose(f);

                            mini.level = lvl;
                            joueur.posScreen.x = px;
                            joueur.posScreen.y = py;
                            joueur.direction = dir;
                            mini.backfirstLevel.camera_pos.x = c1x;
                            mini.backfirstLevel.camera_pos.y = c1y;
                            mini.backsecondLevel.camera_pos.x = c2x;
                            mini.backsecondLevel.camera_pos.y = c2y;

                            printf("Game loaded!\n");
                            isMenu = 0;  // Start game
                        } else {
                            printf("No save file found!\n");
                        }
                    }
                }
                SDL_RenderClear(renderer);
                SDL_RenderCopy(renderer, menuTexture,  NULL, NULL);
                SDL_RenderPresent(renderer);

            }else{       
                int oldX = joueur.posScreen.x;
                int oldY = joueur.posScreen.y;
                int oldCamX;
                int oldCamY;

                if(mini.level == 1){
                    oldCamX = mini.backfirstLevel.camera_pos.x;
                    oldCamY = mini.backfirstLevel.camera_pos.y;
                }else {
                    oldCamX = mini.backsecondLevel.camera_pos.x;
                    oldCamY = mini.backsecondLevel.camera_pos.y;
                }


                const Uint8* keystate = SDL_GetKeyboardState(NULL);
                moving = 0;

                if (keystate[SDL_SCANCODE_P]) {
                        mini.level = 2;
                }
                if (keystate[SDL_SCANCODE_O]) {
                        mini.level = 1;
                }

            
                static int previousLevel = 1;
                if (mini.level != previousLevel) {
                    for (int i = 0; i < MAX_PLATFORMS; i++) {
                        if (platforms[i].level == mini.level) {
                            platforms[i].active = 1;
                            platforms[i].falling = 0;
                            platforms[i].shakeTimer = 0;
                            platforms[i].rect.y = platforms[i].initialY;
                        }
                    }
                    previousLevel = mini.level;
                }

                if (keystate[SDL_SCANCODE_RIGHT]) {
                    joueur.direction = 0;
                    joueur.posScreen.x += vitesse;
                    moving = 1;

                    if(mini.level == 1){
                        if (joueur.posScreen.x >= 400 && joueur.direction == 0 && mini.backfirstLevel.camera_pos.x + mini.backfirstLevel.camera_pos.w < mini.backfirstLevel.width) 
                        {
                            scrolling(&mini.backfirstLevel, 0, vitesse, 0);
                            joueur.posScreen.x = oldX;
                        }
                    }else {
                        if (joueur.posScreen.x >= 400 && joueur.direction == 0 && mini.backsecondLevel.camera_pos.x + mini.backsecondLevel.camera_pos.w < mini.backsecondLevel.width) 
                        {
                            scrolling(&mini.backsecondLevel, 0, vitesse, 0);
                            joueur.posScreen.x = oldX;
                        }
                        
                    }
                    
                }
                else if (keystate[SDL_SCANCODE_LEFT]) {
                    joueur.direction = 1;
                    joueur.posScreen.x -= vitesse;
                    moving = 1;

                    if(mini.level == 1){
                        if (joueur.posScreen.x <= 200 && joueur.direction == 1 && mini.backfirstLevel.camera_pos.x > 0) {
                        scrolling(&mini.backfirstLevel, 1, vitesse, 0);
                        joueur.posScreen.x = oldX;
                        }
                    }else {
                        if (joueur.posScreen.x <= 200 && joueur.direction == 1 && mini.backsecondLevel.camera_pos.x > 0) {
                        scrolling(&mini.backsecondLevel, 1, vitesse, 0);
                        joueur.posScreen.x = oldX;
                        }
                        
                    }
                }
                else if (keystate[SDL_SCANCODE_UP]) {
                    joueur.direction = 2;
                    joueur.posScreen.y -= vitesse;
                    moving = 1;

                    if(mini.level == 1){
                    if (joueur.posScreen.y <= 100 && joueur.direction == 2 && mini.backfirstLevel.camera_pos.y > 0) {
                    scrolling(&mini.backfirstLevel, 2, 0, vitesse);
                    joueur.posScreen.y = oldY;
                    }

                    }else {
                    if (joueur.posScreen.y <= 100 && joueur.direction == 2 && mini.backsecondLevel.camera_pos.y > 0) {
                    scrolling(&mini.backsecondLevel, 2, 0, vitesse);
                    joueur.posScreen.y = oldY;
                    }
                        
                    }
                }
                else if (keystate[SDL_SCANCODE_DOWN]) {
                    joueur.direction = 3;
                    joueur.posScreen.y += vitesse;
                    moving = 1;


                    if(mini.level == 1){
                    if (joueur.posScreen.y >= 500 && joueur.direction == 3 && 
                        mini.backfirstLevel.camera_pos.y + mini.backfirstLevel.camera_pos.h < mini.backfirstLevel.height) {
                    scrolling(&mini.backfirstLevel, 3, 0, vitesse);
                    joueur.posScreen.y = oldY;
                    }

                    }else {
                    if (joueur.posScreen.y >= 500 && joueur.direction == 3 && 
                        mini.backsecondLevel.camera_pos.y + mini.backsecondLevel.camera_pos.h < mini.backsecondLevel.height) {
                    scrolling(&mini.backsecondLevel, 3, 0, vitesse);
                    joueur.posScreen.y = oldY;
                    }
                        
                    }
                }

                
            
                SDL_RenderClear(renderer);
                if(mini.level == 1){
                    afficherBackground(mini.backfirstLevel, renderer);
                }else {
                    afficherBackground(mini.backsecondLevel, renderer);

                }
                for (int i = 0; i < MAX_PLATFORMS; i++) {
                    if (platforms[i].level == mini.level) {
                        SDL_Rect cam = (mini.level == 1) ? mini.backfirstLevel.camera_pos 
                                                    : mini.backsecondLevel.camera_pos;
                        blitPlatform(renderer, &platforms[i], cam);
                    }
                }
                blitPlayer(renderer, &joueur);
                afficherMinimap(renderer, mini);
                SDL_RenderPresent(renderer);
                

                
                if(mini.level== 1){
                SDL_Rect posAbsolue = {
                    joueur.posScreen.x + mini.backfirstLevel.camera_pos.x,
                    joueur.posScreen.y + mini.backfirstLevel.camera_pos.y,
                    joueur.posScreen.w,
                    joueur.posScreen.h
                };
                if (CollisionParfaite(mini.backfirstLevel.maskSurface, posAbsolue, joueur.direction)) {
                    joueur.posScreen.x = oldX;
                    joueur.posScreen.y = oldY;
                    mini.backfirstLevel.camera_pos.x = oldCamX;
                    mini.backfirstLevel.camera_pos.y = oldCamY;
                }
            } else{
                    SDL_Rect posAbsolue = {
                    joueur.posScreen.x + mini.backsecondLevel.camera_pos.x,
                    joueur.posScreen.y + mini.backsecondLevel.camera_pos.y,
                    joueur.posScreen.w,
                    joueur.posScreen.h
                };
                if (CollisionParfaite(mini.backsecondLevel.maskSurface, posAbsolue, joueur.direction)) {
                    joueur.posScreen.x = oldX;
                    joueur.posScreen.y = oldY;
                    mini.backsecondLevel.camera_pos.x = oldCamX;
                    mini.backsecondLevel.camera_pos.y = oldCamY;

                }
            }


                
                SDL_Rect cam = (mini.level == 1) ? mini.backfirstLevel.camera_pos 
                                        : mini.backsecondLevel.camera_pos;
                int worldWidth = (mini.level == 1) ? mini.backfirstLevel.width 
                                        : mini.backsecondLevel.width;
                int worldHeight = (mini.level == 1) ? mini.backfirstLevel.height 
                                                : mini.backsecondLevel.height;
                
                
                int playerWorldX = joueur.posScreen.x + cam.x;
                int playerWorldY = joueur.posScreen.y + cam.y;
                
                
                if (playerWorldX < 0) playerWorldX = 0;
                if (playerWorldX > worldWidth - joueur.posScreen.w) playerWorldX = worldWidth - joueur.posScreen.w;
                if (playerWorldY < 0) playerWorldY = 0;
                if (playerWorldY > worldHeight - joueur.posScreen.h) playerWorldY = worldHeight -joueur.posScreen.h;
                
                
                joueur.posScreen.x = playerWorldX - cam.x;
                joueur.posScreen.y = playerWorldY - cam.y;

                if (moving) animatePlayer(&joueur);

                for (int i = 0; i < MAX_PLATFORMS; i++) {
                    if (platforms[i].level == mini.level && platforms[i].active) {
                        SDL_Rect cam = (mini.level == 1) ? mini.backfirstLevel.camera_pos 
                                                    : mini.backsecondLevel.camera_pos;
                        SDL_Rect platScreen = platforms[i].rect;
                        platScreen.x -= cam.x;
                        platScreen.y -= cam.y;
                        
                        if (CollisionBB(joueur.posScreen, platScreen) && !platforms[i].falling) {
                            if (joueur.posScreen.y + joueur.posScreen.h <= platScreen.y + 10) {
                                platforms[i].falling = 1;
                                platforms[i].shakeTimer = 20;
                                if (mini.level == 1)
                                    animateBackground(&mini.backfirstLevel, 1);
                                else
                                    animateBackground(&mini.backsecondLevel, 1);
                            }
                        }
                        updatePlatform(&platforms[i]);
                    }
                }

                MAJMinimap(joueur.posScreen, &mini);

                SDL_Delay(16);

            }
        }
    }

    SDL_DestroyTexture(menuQuitTexture);
    SDL_FreeSurface(menuQuit);
    SDL_DestroyTexture(menuTexture);
    SDL_FreeSurface(menu);
    libererPlayer(&joueur);
    libererBackground(&mini.backfirstLevel);
    libererBackground(&mini.backsecondLevel);
    LibererMinimap(&mini);
    for (int i = 0; i < MAX_PLATFORMS; i++)
        libererPlatform(&platforms[i]);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
