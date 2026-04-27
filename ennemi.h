#ifndef ENNEMI_H
#define ENNEMI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


typedef struct {
    SDL_Texture *texture;
    int frameWidth;
    int frameHeight;
    int maxFrames;
    int currentFrame;
    int frameSpeed;
    int frameCounter;
} Animation;


typedef struct {
    SDL_Rect pos;

    Animation animRight;
    Animation animLeft;
    Animation animBlesse;

    int vitesse;
    int direction; // 0 = right, 1 = left
    int level;


    int health;
    int maxHealth;
    int blesse; 
    
    SDL_Texture *heartFull;
    SDL_Texture *heartEmpty;
    SDL_Texture *heart1;
    SDL_Texture *heart2;
} Ennemi;

typedef struct{
    SDL_Rect pos;
    Animation anim;
    int show;
}heartpick;


void initEnnemi(Ennemi *e, SDL_Renderer *renderer);
void deplacerEnnemi(Ennemi *e);
void deplacerEnnemiAi(Ennemi *e, SDL_Rect jouer);
void afficherEnnemi(Ennemi e, SDL_Renderer *renderer);
int collision(SDL_Rect a, SDL_Rect b);
void initAnimation(Animation *anim, SDL_Texture *texture, int fw, int fh, int maxF, int speed);
void updateAnimation(Animation *anim);
void afficherVieEnnemi(Ennemi e, SDL_Renderer *renderer);


void initHeartpick(heartpick *h, SDL_Renderer *renderer ,int x, int y);
void afficherHeartpick(heartpick h, SDL_Renderer *renderer);


#endif
