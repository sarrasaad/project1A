#ifndef MINIMAP_H
#define MINIMAP_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


typedef struct {
    SDL_Texture* spriteSheet;
    SDL_Rect posScreen;
    SDL_Rect posSprite;
    int direction;
    int nbl, nbc;
    int frameCount;
} Player;


typedef struct {
    SDL_Texture* texture;
    SDL_Surface* maskSurface;
    SDL_Rect camera_pos;
    int direction;
    int width, height;
} Background;


typedef struct {
    SDL_Rect rect;
    SDL_Texture* texture;
    int speed;
    int direction;
    int range;
    int startPos;
    int destructible;
    int active;
    int moving;
    int falling;
    int shakeTimer;
    int initialY;
    int level;
} Platform;


typedef struct {
    Background backfirstLevel;
    Background backsecondLevel;
    SDL_Rect minimapPosition;
    SDL_Texture* playerTexture;
    SDL_Rect playerPosition;
    float ratioX, ratioY;
    int level;
} Minimap;


void initPlayer(Player* p, SDL_Renderer* renderer, const char* spritePath, int nbl, int nbc);
void animatePlayer(Player* p);
void blitPlayer(SDL_Renderer* renderer, Player* p);
void libererPlayer(Player* p);

void initBackground(Background* bg, SDL_Renderer* renderer, const char* img, const char* mask);
void scrolling(Background* bg, int direction, int dx, int dy);
void afficherBackground(Background bg, SDL_Renderer* renderer);
void libererBackground(Background* bg);

void initMinimap(Minimap* m, SDL_Renderer* renderer);
void MAJMinimap(SDL_Rect posJoueur, Minimap* m);
void afficherMinimap(SDL_Renderer* renderer, Minimap m);
void LibererMinimap(Minimap* m);

SDL_Color GetPixel(SDL_Surface *surface, int x, int y);
int CollisionParfaite(SDL_Surface *mask, SDL_Rect posPerso, int direction);


int CollisionBB(SDL_Rect rect1, SDL_Rect rect2);
void initPlatform(Platform* plat, SDL_Renderer* renderer, int x, int y, 
                  int speed, int direction, int range, int destructible, 
                  int lvl, const char* img);
void updatePlatform(Platform* plat);
void blitPlatform(SDL_Renderer* renderer, Platform* plat, SDL_Rect camera);
void libererPlatform(Platform* plat);


void animateBackground(Background* bg, int collision);

#endif
