#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "minimap.h"


void initPlayer(Player* p, SDL_Renderer* renderer, const char* spritePath, int nbl, int nbc) {
    SDL_Surface* surface = IMG_Load(spritePath);
    if (!surface) {
        printf("Error loading sprite sheet: %s\n", IMG_GetError());
        surface = SDL_CreateRGBSurface(0, 50, 50, 32, 255, 0, 0, 0);
    }

    p->spriteSheet = SDL_CreateTextureFromSurface(renderer, surface);
    int spriteWidth = surface->w;
    int spriteHeight = surface->h;

    p->nbl = nbl;
    p->nbc = nbc;
    p->posSprite.w = spriteWidth / nbc;
    p->posSprite.h = spriteHeight / nbl;
    p->posSprite.x = 0;
    p->posSprite.y = 0;

    p->posScreen.x = 200;
    p->posScreen.y = 400;
    p->posScreen.w = p->posSprite.w;
    p->posScreen.h = p->posSprite.h;

    p->direction = 0;
    p->frameCount = 0;

    SDL_FreeSurface(surface);
}

void animatePlayer(Player* p) {
    p->frameCount++;
    if (p->frameCount % 8 != 0) return;

    p->posSprite.y = p->direction * p->posSprite.h;

    if (p->posSprite.x >= (p->nbc - 1) * p->posSprite.w) {
        p->posSprite.x = 0;
    } else {
        p->posSprite.x += p->posSprite.w;
    }
}

void blitPlayer(SDL_Renderer* renderer, Player* p) {
    if (p->spriteSheet) {
        SDL_RenderCopy(renderer, p->spriteSheet, &p->posSprite, &p->posScreen);
    }
}

void libererPlayer(Player* p) {
    if (p->spriteSheet) {
        SDL_DestroyTexture(p->spriteSheet);
        p->spriteSheet = NULL;
    }
}


void initBackground(Background* bg, SDL_Renderer* renderer, const char* img, const char* mask) {
    bg->texture = NULL;
    bg->maskSurface = NULL;
    bg->width = 0;
    bg->height = 0;
    bg->camera_pos.x = 0;
    bg->camera_pos.y = 0;
    bg->camera_pos.w = 800;
    bg->camera_pos.h = 600;
    bg->direction = 0;

    SDL_Surface* surface = IMG_Load(img);
    if (!surface) {
        printf("Error loading background: %s\n", IMG_GetError());
        return;
    }
    bg->texture = SDL_CreateTextureFromSurface(renderer, surface);
    bg->width = surface->w;
    bg->height = surface->h;
    SDL_FreeSurface(surface);

    bg->maskSurface = IMG_Load(mask);
    if (!bg->maskSurface) {
        printf("Error loading mask: %s\n", IMG_GetError());
    }
}

void scrolling(Background* bg, int direction, int dx, int dy) {
    bg->direction = direction;
    switch(direction) {
        case 0:
            if (bg->camera_pos.x + bg->camera_pos.w + dx <= bg->width)
                bg->camera_pos.x += dx;
            break;
        case 1:
            if (bg->camera_pos.x - dx >= 0)
                bg->camera_pos.x -= dx;
            break;
        case 2:
            if (bg->camera_pos.y - dy >= 0)
                bg->camera_pos.y -= dy;
            break;
        case 3:
            if (bg->camera_pos.y + bg->camera_pos.h + dy <= bg->height)
                bg->camera_pos.y += dy;
            break;
    }
}

void afficherBackground(Background bg, SDL_Renderer* renderer) {
    if (bg.texture) {
        SDL_RenderCopy(renderer, bg.texture, &bg.camera_pos, NULL);
    }
}

void libererBackground(Background* bg) {
    if (bg->texture) SDL_DestroyTexture(bg->texture);
    if (bg->maskSurface) SDL_FreeSurface(bg->maskSurface);
    bg->texture = NULL;
    bg->maskSurface = NULL;
}


void initMinimap(Minimap* m, SDL_Renderer* renderer) {
    m->minimapPosition = (SDL_Rect){600, 20, 180, 120};
    SDL_Surface* player = IMG_Load("images/player.png");
    if (!player) player = SDL_CreateRGBSurface(0, 10, 10, 32, 0, 0, 255, 0);

    m->playerTexture = SDL_CreateTextureFromSurface(renderer, player);
    m->playerPosition = (SDL_Rect){0, 0, 0, 0};

    initBackground(&m->backfirstLevel, renderer, "images/background1.png","images/back-mask.png");
    initBackground(&m->backsecondLevel, renderer, "images/background2.png","images/back-mask2.png");

    if (m->backfirstLevel.camera_pos.w > 0 && m->backfirstLevel.camera_pos.h > 0) {
        m->ratioX = (float)m->minimapPosition.w / m->backfirstLevel.camera_pos.w;
        m->ratioY = (float)m->minimapPosition.h / m->backfirstLevel.camera_pos.h;
    } else {
        m->ratioX = 0.225f;
        m->ratioY = 0.2f;
    }
    m->level = 1;
    SDL_FreeSurface(player);
}

void MAJMinimap(SDL_Rect posJoueur, Minimap* m) {

    int posAbsX;
    int posAbsY;

    if(m->level == 1){
        posAbsX = posJoueur.x;
        posAbsY = posJoueur.y;
    } else {
        posAbsX = posJoueur.x;
        posAbsY = posJoueur.y;

    }
    m->playerPosition.x = m->minimapPosition.x + (posAbsX * m->ratioX);
    m->playerPosition.y = m->minimapPosition.y + (posAbsY * m->ratioY);
    m->playerPosition.w = posJoueur.w * m->ratioX;
    m->playerPosition.h = posJoueur.h * m->ratioY;
}

void afficherMinimap(SDL_Renderer* renderer, Minimap m) {
    if(m.level == 1){
        SDL_RenderCopy(renderer, m.backfirstLevel.texture,  &m.backfirstLevel.camera_pos, &m.minimapPosition);
    } else {
        SDL_RenderCopy(renderer, m.backsecondLevel.texture, &m.backsecondLevel.camera_pos, &m.minimapPosition);

    }
    if (m.playerTexture) {
        SDL_RenderCopy(renderer, m.playerTexture, NULL, &m.playerPosition);
    }
}

void LibererMinimap(Minimap* m) {
    libererBackground(&m->backfirstLevel);
    libererBackground(&m->backsecondLevel);
    if (m->playerTexture) {
        SDL_DestroyTexture(m->playerTexture);
        m->playerTexture = NULL;
    }
}


SDL_Color GetPixel(SDL_Surface *surface, int x, int y) {
    SDL_Color color = {255, 255, 255, 255};
    if (!surface || x < 0 || x >= surface->w || y < 0 || y >= surface->h)
        return color;

    Uint8 *pPosition = (Uint8*)surface->pixels + (y * surface->pitch) + 
                       (x * surface->format->BytesPerPixel);
    Uint32 pixel_value = 0;
    memcpy(&pixel_value, pPosition, surface->format->BytesPerPixel);
    SDL_GetRGB(pixel_value, surface->format, &color.r, &color.g, &color.b);
    return color;
}

int CollisionParfaite(SDL_Surface *mask, SDL_Rect posPerso, int direction) {
    if (!mask) return 0;
    SDL_Color pixel;
    int collision = 0;
    int i = 0;
    int points[8][2];
    points[0][0] = posPerso.x;                    points[0][1] = posPerso.y;
    points[1][0] = posPerso.x + posPerso.w/2;     points[1][1] = posPerso.y;
    points[2][0] = posPerso.x + posPerso.w;       points[2][1] = posPerso.y;
    points[3][0] = posPerso.x;                    points[3][1] = posPerso.y + posPerso.h/2;
    points[4][0] = posPerso.x;                    points[4][1] = posPerso.y + posPerso.h;
    points[5][0] = posPerso.x + posPerso.w/2;     points[5][1] = posPerso.y + posPerso.h;
    points[6][0] = posPerso.x + posPerso.w;       points[6][1] = posPerso.y + posPerso.h;
    points[7][0] = posPerso.x + posPerso.w;       points[7][1] = posPerso.y + posPerso.h/2;

    int testPoints[8] = {0,1,2,3,4,5,6,7};
    if (direction == 0) {
        testPoints[0]=2; testPoints[1]=7; testPoints[2]=6;
    } else if (direction == 1) {
        testPoints[0]=0; testPoints[1]=3; testPoints[2]=4;
    } else if (direction == 2) {
        testPoints[0]=0; testPoints[1]=1; testPoints[2]=2;
    } else if (direction == 3) {
        testPoints[0]=4; testPoints[1]=5; testPoints[2]=6;
    }

    while (i < 8 && !collision) {
        int idx = testPoints[i];
        pixel = GetPixel(mask, points[idx][0], points[idx][1]);
        if (pixel.r == 0 && pixel.g == 0 && pixel.b == 0) {
            collision = 1;
        }
        i++;
    }
    return collision;
}


int CollisionBB(SDL_Rect rect1, SDL_Rect rect2) {
    if (rect1.x + rect1.w < rect2.x) return 0;
    if (rect1.x > rect2.x + rect2.w) return 0;
    if (rect1.y + rect1.h < rect2.y) return 0;
    if (rect1.y > rect2.y + rect2.h) return 0;
    return 1;
}

void initPlatform(Platform* plat, SDL_Renderer* renderer, int x, int y, 
                  int speed, int direction, int range, int destructible, 
                  int lvl, const char* img) {
    plat->rect.x = x;
    plat->rect.y = y;
    plat->rect.w = 80;
    plat->rect.h = 20;
    plat->speed = speed;
    plat->direction = direction;
    plat->range = range;
    plat->destructible = destructible;
    plat->active = 1;
    plat->moving = 1;
    plat->startPos = (direction == 0) ? x : y;
    plat->falling = 0;
    plat->shakeTimer = 0;
    plat->initialY = y;
    plat->level = lvl;

    SDL_Surface* surface = IMG_Load(img);
    if (!surface) {
        surface = SDL_CreateRGBSurface(0, 80, 20, 32, 100, 255, 100, 0);
    }
    plat->texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
}

void updatePlatform(Platform* plat) {
    if (!plat->active) return;
    if (plat->falling) {
        if (plat->shakeTimer > 0) {
            plat->shakeTimer--;
            int offset = (rand() % 5) - 2; 
            plat->rect.y += offset;
        } else {
            plat->rect.y += 3;
        }
        if (plat->rect.y > 650) {
            plat->active = 0;
        }
        return;
    }
    if (plat->direction == 0) {
        plat->rect.x += plat->speed;
        if (plat->rect.x > plat->startPos + plat->range || plat->rect.x < plat->startPos)
            plat->speed = -plat->speed;
    } else {
        plat->rect.y += plat->speed;
        if (plat->rect.y > plat->startPos + plat->range || plat->rect.y < plat->startPos)
            plat->speed = -plat->speed;
    }
}

void blitPlatform(SDL_Renderer* renderer, Platform* plat, SDL_Rect camera) {
    if (!plat->active || !plat->texture) return;
    
    SDL_Rect drawRect = plat->rect;
    drawRect.x -= camera.x;
    drawRect.y -= camera.y;
    
    SDL_RenderCopy(renderer, plat->texture, NULL, &drawRect);
}

void libererPlatform(Platform* plat) {
    if (plat->texture) {
        SDL_DestroyTexture(plat->texture);
        plat->texture = NULL;
    }
}



static int shakeDuration = 0;
static int shakeIntensity = 5;

void animateBackground(Background* bg, int collision) {
    if (collision) shakeDuration = 10;
    if (shakeDuration > 0) {
        shakeDuration--;
        int offsetX = (rand() % (shakeIntensity * 2)) - shakeIntensity;
        int offsetY = (rand() % (shakeIntensity * 2)) - shakeIntensity;
        bg->camera_pos.x += offsetX;
        bg->camera_pos.y += offsetY;
        if (bg->camera_pos.x < 0) bg->camera_pos.x = 0;
        if (bg->camera_pos.y < 0) bg->camera_pos.y = 0;
        if (bg->camera_pos.x + bg->camera_pos.w > bg->width)
            bg->camera_pos.x = bg->width - bg->camera_pos.w;
        if (bg->camera_pos.y + bg->camera_pos.h > bg->height)
            bg->camera_pos.y = bg->height - bg->camera_pos.h;
    }
}
