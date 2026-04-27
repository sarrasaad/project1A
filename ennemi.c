#include "ennemi.h"
#include <stdio.h>


void initEnnemi(Ennemi *e, SDL_Renderer *renderer) {

    SDL_Texture *right = IMG_LoadTexture(renderer, "images/right.png");
    SDL_Texture *left  = IMG_LoadTexture(renderer, "images/left.png");
    SDL_Texture *blesse  = IMG_LoadTexture(renderer, "images/blesse.png");

    if (!right || !left) {
        printf("IMG_LoadTexture Error: %s\n", IMG_GetError());
    }

    e->pos.x = 500;
    e->pos.y = 300;
    e->pos.w = 50;
    e->pos.h = 50;

    e->vitesse = 6;
    e->direction = 0;
    e->level = 1;


    initAnimation(&e->animRight, right, 123, 130, 7, 6);
    initAnimation(&e->animLeft,  left,  123, 130, 7, 6);
    initAnimation(&e->animBlesse,  blesse,  123, 130, 3, 6);

    e->maxHealth = 3;
    e->health = 3;
    e->blesse = 0;


    e->heartFull  = IMG_LoadTexture(renderer, "images/heart/full.png");
    e->heartEmpty = IMG_LoadTexture(renderer, "images/heart/empty.png");
    e->heart1     = IMG_LoadTexture(renderer, "images/heart/1full.png");
    e->heart2     = IMG_LoadTexture(renderer, "images/heart/2full.png");

    if (!e->heartFull || !e->heartEmpty || !e->heart1 || !e->heart2) {
        printf("Heart texture error: %s\n", IMG_GetError());
    }
}


void deplacerEnnemiAi(Ennemi *e, SDL_Rect joueur){

    if(e->health <= 0 || e->blesse) return;

    int diffX = e->pos.x - joueur.x;
    int diffY = e->pos.y - joueur.y;
    
    int distance = abs(diffX) + abs(diffY);
    
    if(distance < 150 && e->pos.x >= 200 && e->pos.x <= 600){
        
        int minDistance = 60;
        
        if(distance > minDistance){
            
            if(abs(diffX) > 10){
                if(diffX > 0){
                    e->pos.x -= e->vitesse;
                    e->direction = 1;
                    updateAnimation(&e->animLeft);
                }else{
                    e->pos.x += e->vitesse;
                    e->direction = 0;
                    updateAnimation(&e->animRight);
                }
            }
            
            if(abs(diffY) > 10){
                if(diffY > 0){
                    e->pos.y -= e->vitesse;
                }else{
                    e->pos.y += e->vitesse;
                }
            }
            
        }
    }else{
        deplacerEnnemi(e);
    }
}

void deplacerEnnemi(Ennemi *e) {
    
    if(e->level == 1)
    {
        if (e->pos.x <= 200) e->direction = 0;
        if (e->pos.x >= 600 - e->pos.w) e->direction = 1;

        if (e->direction == 0)
            e->pos.x += e->vitesse;
        else
            e->pos.x -= e->vitesse;


        if (e->direction == 0)
            updateAnimation(&e->animRight);
        else
            updateAnimation(&e->animLeft);    
    }else if(e->level == 2){
        if (e->pos.y <= 200) e->direction = 0;
        if (e->pos.y >= 600 - e->pos.h) e->direction = 1;

        if (e->direction == 0)
            e->pos.y += e->vitesse;
        else
            e->pos.y -= e->vitesse;


        if (e->direction == 0)
            updateAnimation(&e->animRight);
        else
            updateAnimation(&e->animLeft); 
    }
    
}

void afficherEnnemi(Ennemi e, SDL_Renderer *renderer) {

    if(e.health <= 0) return;
    
    Animation anim;

    if(e.blesse == 0) {
        anim = (e.direction == 0) ? e.animRight : e.animLeft;
    } else {
        anim = e.animBlesse;
    }
    
    SDL_Rect src;
    src.x = anim.currentFrame * anim.frameWidth;
    src.y = 0;
    src.w = anim.frameWidth;
    src.h = anim.frameHeight;

    SDL_RenderCopy(renderer, anim.texture, &src, &e.pos);
    afficherVieEnnemi(e, renderer);
    
}

int collision(SDL_Rect a, SDL_Rect b) {
    if (a.x + a.w < b.x) return 0;
    if (a.x > b.x + b.w) return 0;
    if (a.y + a.h < b.y) return 0;
    if (a.y > b.y + b.h) return 0;
    return 1;
}

void initAnimation(Animation *anim, SDL_Texture *texture, int fw, int fh, int maxF, int speed) {
    anim->texture = texture;
    anim->frameWidth = fw;
    anim->frameHeight = fh;
    anim->maxFrames = maxF;
    anim->currentFrame = 0;
    anim->frameSpeed = speed;
    anim->frameCounter = 0;
}

void updateAnimation(Animation *anim) {
    anim->frameCounter++;
    if (anim->frameCounter >= anim->maxFrames) {
        anim->frameCounter = 0;
        anim->currentFrame = (anim->currentFrame + 1) % anim->maxFrames;
    }
}


void afficherVieEnnemi(Ennemi e, SDL_Renderer *renderer)
{
    SDL_Rect heartPos;
    heartPos.y = e.pos.y - 40;
    heartPos.w = 40;
    heartPos.h = 40;
    heartPos.x = e.pos.x;

    if (e.health == 3)
        SDL_RenderCopy(renderer, e.heartFull, NULL, &heartPos);
    else if (e.health == 2)
        SDL_RenderCopy(renderer, e.heart2, NULL, &heartPos);
    else if (e.health == 1)
        SDL_RenderCopy(renderer, e.heart1, NULL, &heartPos);
    else
        SDL_RenderCopy(renderer, e.heartEmpty, NULL, &heartPos);
}

void initHeartpick(heartpick *h, SDL_Renderer *renderer, int x, int y) {
    SDL_Texture *texture = IMG_LoadTexture(renderer, "images/pickup/heart.png");
    if (!texture) {
        printf("Heartpick texture error: %s\n", IMG_GetError());
    }


    initAnimation(&h->anim, texture, 179, 220, 6, 10);

    h->pos.x = x;
    h->pos.y = y;
    h->pos.w = 60;
    h->pos.h = 40;
    h->show = 1;
}

void afficherHeartpick(heartpick h, SDL_Renderer *renderer){
    SDL_Rect src;
    src.x = h.anim.currentFrame * h.anim.frameWidth;
    src.y = 0;
    src.w = h.anim.frameWidth;
    src.h = h.anim.frameHeight;

    if(h.show){
        SDL_RenderCopy(renderer, h.anim.texture, &src, &h.pos);
    }
}
