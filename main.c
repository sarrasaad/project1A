/**
 * @file main.c
 * @brief Point d'entrée principal du jeu de plateformes SDL2 « LOT 2 ».
 * @author Amine
 * @version 1.0
 * @date 2024
 *
 * Ce fichier initialise SDL2, crée la fenêtre et le rendu, instancie tous les
 * sous-systèmes du jeu (background, personnages, chronomètre, HUD, guide, scores)
 * et gère la boucle principale d'événements et d'affichage.
 *
 * Contrôles :
 * - ZQSD        : déplacer le joueur 1
 * - Flèches     : déplacer le joueur 2 (mode multi)
 * - M           : basculer entre mode mono et multi
 * - 1 / 2       : changer de niveau
 * - H           : afficher/masquer le guide
 * - ECHAP       : ouvrir le menu des scores
 */

#include <SDL2/SDL.h>
#include "jeu.h"

/**
 * @brief Point d'entrée du programme.
 * @param argc Nombre d'arguments de la ligne de commande.
 * @param argv Tableau des arguments de la ligne de commande.
 * @return 0 en cas de succès.
 */
int main(int argc, char *argv[])
{
    (void)argc; (void)argv;

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow(
        "LOT 2", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    /* Déclaration des composants du jeu */
    Background bg;
    Perso      j1, j2;
    Temps      t;
    HUD        hud;
    Guide      guide;
    MenuScore  menuScore;

    ModeAffichage mode   = MODE_MONO;
    int           niveau = 1;

    /* Initialisation de tous les sous-systèmes */
    initBackground(&bg, renderer, "assets/background.bmp", niveau);
    initPerso(&j1, renderer, "assets/hero.bmp", 100, 300);
    initPerso(&j2, renderer, "assets/hero.bmp", 400, 300);
    initTemps(&t);
    initHUD(&hud);
    initGuide(&guide);
    initMenuScore(&menuScore);

    /* Etats des touches directionnelles pour chaque joueur */
    int j1_haut=0, j1_bas=0, j1_gauche=0, j1_droite=0;
    int j2_haut=0, j2_bas=0, j2_gauche=0, j2_droite=0;
    int quit = 0;
    SDL_Event event;

    /* ── Boucle principale ── */
    while (!quit)
    {
        /* Traitement des événements */
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) { quit = 1; break; }

            /* Délégation au menu des scores si actif */
            if (menuScore.visible) {
                if (gererEvenementScore(&menuScore, &event, getTemps(t)))
                    quit = 1;
                continue;
            }

            if (event.type == SDL_KEYDOWN && !event.key.repeat)
            {
                switch (event.key.keysym.sym)
                {
                    case SDLK_ESCAPE:
                        /* Ouvrir le menu des scores et réinitialiser la saisie */
                        menuScore.visible    = 1;
                        menuScore.etat       = SCORE_SAISIE;
                        menuScore.nomSaisi[0] = '\0';
                        menuScore.longueurNom = 0;
                        break;
                    case SDLK_z:     j1_haut   = 1; break;
                    case SDLK_s:     j1_bas    = 1; break;
                    case SDLK_q:     j1_gauche = 1; break;
                    case SDLK_d:     j1_droite = 1; break;
                    case SDLK_UP:    j2_haut   = 1; break;
                    case SDLK_DOWN:  j2_bas    = 1; break;
                    case SDLK_LEFT:  j2_gauche = 1; break;
                    case SDLK_RIGHT: j2_droite = 1; break;
                    case SDLK_m:
                        mode = (mode == MODE_MONO) ? MODE_MULTI : MODE_MONO; break;
                    case SDLK_h: toggleGuide(&guide); break;
                    case SDLK_1:
                        niveau = 1;
                        initBackground(&bg, renderer, "assets/background.bmp", 1); break;
                    case SDLK_2:
                        niveau = 2;
                        initBackground(&bg, renderer, "assets/background2.bmp", 2); break;
                    default: break;
                }
            }
            if (event.type == SDL_KEYUP)
            {
                switch (event.key.keysym.sym)
                {
                    case SDLK_z:     j1_haut   = 0; break;
                    case SDLK_s:     j1_bas    = 0; break;
                    case SDLK_q:     j1_gauche = 0; break;
                    case SDLK_d:     j1_droite = 0; break;
                    case SDLK_UP:    j2_haut   = 0; break;
                    case SDLK_DOWN:  j2_bas    = 0; break;
                    case SDLK_LEFT:  j2_gauche = 0; break;
                    case SDLK_RIGHT: j2_droite = 0; break;
                    default: break;
                }
            }
        }

        /* Mise à jour de la logique uniquement hors menu */
        if (!menuScore.visible) {
            updateTemps(&t);
            updatePlateformes(&bg);

            if (mode == MODE_MONO) {
                bg.camera.w = 800; bg.camera.h = 600;
                deplacerJoueur(&j1, &bg, j1_haut, j1_bas, j1_gauche, j1_droite,
                               &bg.camera, 800, 600);
            } else {
                bg.camera.w  = 400; bg.camera.h  = 600;
                bg.camera2.w = 400; bg.camera2.h = 600;
                deplacerJoueur(&j1, &bg, j1_haut, j1_bas, j1_gauche, j1_droite,
                               &bg.camera, 400, 600);
                deplacerJoueur(&j2, &bg, j2_haut, j2_bas, j2_gauche, j2_droite,
                               &bg.camera2, 400, 600);
            }
        }

        /* ── Rendu ── */
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        afficher(bg, renderer, mode);

        if (mode == MODE_MONO) {
            SDL_Rect ecran = {0, 0, 800, 600};
            afficherPerso(j1, renderer, bg.camera, ecran);
        } else {
            SDL_Rect ecran1 = {0,   0, 400, 600};
            SDL_Rect ecran2 = {400, 0, 400, 600};
            afficherPerso(j1, renderer, bg.camera,  ecran1);
            afficherPerso(j2, renderer, bg.camera2, ecran2);
        }

        char bufTemps[16];
        afficherTemps(t, bufTemps, sizeof(bufTemps));
        afficherHUD(hud, renderer, getTemps(t));
        afficherGuide(guide, renderer);
        afficherMenuScore(&menuScore, renderer, getTemps(t));

        SDL_RenderPresent(renderer);
        SDL_Delay(16); /* ~60 FPS */
    }

    /* Libération des ressources */
    libererMenuScore(&menuScore);
    libererGuide(&guide);
    libererHUD(&hud);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
