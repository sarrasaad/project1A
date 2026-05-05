/**
 * @file jeu.c
 * @brief Implémentation des fonctions du jeu de plateformes SDL2.
 * @author Amine
 * @version 1.0
 * @date 2024
 *
 * Contient l'implémentation de toutes les fonctions déclarées dans jeu.h :
 * gestion du background, scrolling, plateformes, personnages, temps, HUD,
 * guide d'aide et menu des scores.
 */

#include "jeu.h"


/* ============================================================
 *  BACKGROUND
 * ============================================================ */

/**
 * @brief Initialise le background avec une image BMP et les plateformes du niveau.
 * @param bg       Pointeur vers la structure Background à initialiser.
 * @param renderer Rendu SDL utilisé pour créer la texture.
 * @param path     Chemin vers le fichier image BMP du fond.
 * @param niveau   Numéro du niveau (1 ou 2) définissant les plateformes.
 * @return Nothing
 */
void initBackground(Background *bg, SDL_Renderer *renderer,
                    const char *path, int niveau)
{
    SDL_Surface *surf = SDL_LoadBMP(path);
    if (!surf) { printf("Erreur background: %s\n", SDL_GetError()); return; }

    bg->image   = SDL_CreateTextureFromSurface(renderer, surf);
    bg->largeur = surf->w;
    bg->hauteur = surf->h;
    SDL_FreeSurface(surf);

    bg->niveau  = niveau;
    bg->camera  = (SDL_Rect){0, 0, 800, 600};
    bg->camera2 = (SDL_Rect){0, 0, 800, 600};

    bg->nbPlateformes = 0;
    memset(bg->plateformes, 0, sizeof(bg->plateformes));

    /* Définition des plateformes selon le niveau */
    if (niveau == 1) {
        bg->plateformes[0] = (Plateforme){{100,450,200,20}, PLATEFORME_FIXE,        1,0,0,0,0};
        bg->plateformes[1] = (Plateforme){{400,350,180,20}, PLATEFORME_FIXE,        1,0,0,0,0};
        bg->plateformes[2] = (Plateforme){{620,300,160,20}, PLATEFORME_MOBILE,      1,3,1,120,620};
        bg->nbPlateformes  = 3;
    }
    else if (niveau == 2) {
        bg->plateformes[0] = (Plateforme){{ 50,500,150,20}, PLATEFORME_FIXE,        1,0,0,0,0};
        bg->plateformes[1] = (Plateforme){{300,400,140,20}, PLATEFORME_MOBILE,      1,4,1,150,300};
        bg->plateformes[2] = (Plateforme){{550,350,130,20}, PLATEFORME_DESTRUCTIBLE,1,0,0,0,0};
        bg->plateformes[3] = (Plateforme){{200,280,100,20}, PLATEFORME_DESTRUCTIBLE,1,0,0,0,0};
        bg->plateformes[4] = (Plateforme){{700,250,120,20}, PLATEFORME_MOBILE,      1,2,-1,100,700};
        bg->nbPlateformes  = 5;
    }
}

/**
 * @brief Déplace la caméra du background dans une direction donnée.
 * @param bg        Pointeur vers le Background.
 * @param direction 0=droite, 1=gauche, 2=haut, 3=bas.
 * @param pas       Nombre de pixels de déplacement.
 * @return Nothing
 */
void scrolling(Background *bg, int direction, int pas)
{
    if (direction == 0) bg->camera.x += pas;
    if (direction == 1) bg->camera.x -= pas;
    if (direction == 2) bg->camera.y -= pas;
    if (direction == 3) bg->camera.y += pas;

    /* Clamp de la caméra dans les limites du monde */
    if (bg->camera.x < 0) bg->camera.x = 0;
    if (bg->camera.y < 0) bg->camera.y = 0;
    if (bg->camera.x + bg->camera.w > bg->largeur) bg->camera.x = bg->largeur - bg->camera.w;
    if (bg->camera.y + bg->camera.h > bg->hauteur) bg->camera.y = bg->hauteur - bg->camera.h;
}

/**
 * @brief Met à jour la position des plateformes mobiles (aller-retour horizontal).
 * @param bg Pointeur vers le Background contenant les plateformes.
 * @return Nothing
 */
void updatePlateformes(Background *bg)
{
    for (int i = 0; i < bg->nbPlateformes; i++) {
        Plateforme *p = &bg->plateformes[i];
        if (!p->active || p->type != PLATEFORME_MOBILE) continue;
        p->rect.x += p->dx * p->dirX;
        if (p->rect.x >= p->originX + p->rangeX) p->dirX = -1;
        if (p->rect.x <= p->originX)              p->dirX =  1;
    }
}

/**
 * @brief Désactive une plateforme destructible en la marquant inactive.
 * @param bg    Pointeur vers le Background.
 * @param index Indice de la plateforme à détruire dans le tableau.
 * @return Nothing
 */
void detruirePlateforme(Background *bg, int index)
{
    if (index < 0 || index >= bg->nbPlateformes) return;
    if (bg->plateformes[index].type == PLATEFORME_DESTRUCTIBLE)
        bg->plateformes[index].active = 0;
}

/**
 * @brief Fonction interne : dessine le fond et les plateformes pour une vue donnée.
 * @param bg       Structure Background source.
 * @param renderer Rendu SDL cible.
 * @param cam      Rectangle caméra définissant la portion du monde à afficher.
 * @param ecran    Rectangle de destination sur la fenêtre.
 * @return Nothing
 */
static void dessinerVue(Background bg, SDL_Renderer *renderer,
                        SDL_Rect cam, SDL_Rect ecran)
{
    SDL_RenderSetClipRect(renderer, &ecran);
    SDL_RenderCopy(renderer, bg.image, &cam, &ecran);

    for (int i = 0; i < bg.nbPlateformes; i++) {
        const Plateforme *p = &bg.plateformes[i];
        if (!p->active) continue;

        /* Projection monde -> écran */
        int sx = ecran.x + (p->rect.x - cam.x) * ecran.w / cam.w;
        int sy = ecran.y + (p->rect.y - cam.y) * ecran.h / cam.h;
        int sw = p->rect.w * ecran.w / cam.w;
        int sh = p->rect.h * ecran.h / cam.h;
        SDL_Rect dst = {sx, sy, sw, sh};

        switch (p->type) {
            case PLATEFORME_FIXE:         SDL_SetRenderDrawColor(renderer, 80,  80,  200, 255); break;
            case PLATEFORME_MOBILE:       SDL_SetRenderDrawColor(renderer, 80,  200, 80,  255); break;
            case PLATEFORME_DESTRUCTIBLE: SDL_SetRenderDrawColor(renderer, 200, 100, 50,  255); break;
        }
        SDL_RenderFillRect(renderer, &dst);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &dst);
    }
    SDL_RenderSetClipRect(renderer, NULL);
}

/**
 * @brief Affiche le background et les plateformes selon le mode (mono ou multi).
 * @param bg       Structure Background à afficher.
 * @param renderer Rendu SDL cible.
 * @param mode     Mode d'affichage (MODE_MONO ou MODE_MULTI).
 * @return Nothing
 */
void afficher(Background bg, SDL_Renderer *renderer, ModeAffichage mode)
{
    if (mode == MODE_MONO) {
        SDL_Rect ecran = {0, 0, 800, 600};
        dessinerVue(bg, renderer, bg.camera, ecran);
    } else {
        /* Vue gauche : joueur 1 */
        SDL_Rect ecran1 = {0,   0, 400, 600};
        SDL_Rect cam1   = {bg.camera.x,  bg.camera.y,  400, 600};
        dessinerVue(bg, renderer, cam1, ecran1);

        /* Ligne de séparation */
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_RenderDrawLine(renderer, 400, 0, 400, 600);

        /* Vue droite : joueur 2 */
        SDL_Rect ecran2 = {400, 0, 400, 600};
        SDL_Rect cam2   = {bg.camera2.x, bg.camera2.y, 400, 600};
        dessinerVue(bg, renderer, cam2, ecran2);
    }
}


/* ============================================================
 *  PERSONNAGE
 * ============================================================ */

/** @brief Vitesse de déplacement du joueur en pixels par frame. */
#define VITESSE 6

/** @brief Marge en pixels avant de déclencher le scrolling de la caméra. */
#define MARGE   150

/**
 * @brief Initialise un personnage avec son image BMP et sa position de départ.
 * @param p        Pointeur vers le Perso à initialiser.
 * @param renderer Rendu SDL utilisé pour créer la texture.
 * @param path     Chemin vers le fichier image BMP du personnage.
 * @param startX   Position X de départ dans le monde.
 * @param startY   Position Y de départ dans le monde.
 * @return Nothing
 */
void initPerso(Perso *p, SDL_Renderer *renderer,
               const char *path, int startX, int startY)
{
    SDL_Surface *surf = SDL_LoadBMP(path);
    if (!surf) { printf("Erreur hero: %s\n", SDL_GetError()); return; }
    p->image = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    p->pos = (SDL_Rect){startX, startY, 60, 80};
}

/**
 * @brief Affiche un personnage à l'écran en le projetant selon la caméra.
 * @param p        Structure Perso à afficher.
 * @param renderer Rendu SDL cible.
 * @param camera   Rectangle caméra définissant la vue.
 * @param ecran    Rectangle de la zone d'affichage sur la fenêtre.
 * @return Nothing
 */
void afficherPerso(Perso p, SDL_Renderer *renderer,
                   SDL_Rect camera, SDL_Rect ecran)
{
    int sx = ecran.x + (p.pos.x - camera.x) * ecran.w / camera.w;
    int sy = ecran.y + (p.pos.y - camera.y) * ecran.h / camera.h;
    int sw = p.pos.w * ecran.w / camera.w;
    int sh = p.pos.h * ecran.h / camera.h;
    SDL_Rect dst = {sx, sy, sw, sh};

    if (sx + sw > ecran.x && sx < ecran.x + ecran.w &&
        sy + sh > ecran.y && sy < ecran.y + ecran.h)
    {
        SDL_RenderSetClipRect(renderer, &ecran);
        SDL_RenderCopy(renderer, p.image, NULL, &dst);
        SDL_RenderSetClipRect(renderer, NULL);
    }
}

/**
 * @brief Détecte si deux rectangles se chevauchent (collision AABB).
 * @param a Premier rectangle.
 * @param b Deuxième rectangle.
 * @return 1 si collision, 0 sinon.
 */
static int rectCollide(SDL_Rect a, SDL_Rect b)
{
    return !(a.x + a.w <= b.x || b.x + b.w <= a.x ||
             a.y + a.h <= b.y || b.y + b.h <= a.y);
}

/**
 * @brief Déplace un joueur, gère le scrolling et résout les collisions avec les plateformes.
 * @param j          Pointeur vers le Perso (joueur).
 * @param bg         Pointeur vers le Background (monde et plateformes).
 * @param haut       1 si la touche haut est enfoncée, 0 sinon.
 * @param bas        1 si la touche bas est enfoncée, 0 sinon.
 * @param gauche     1 si la touche gauche est enfoncée, 0 sinon.
 * @param droite     1 si la touche droite est enfoncée, 0 sinon.
 * @param camera     Pointeur vers la caméra associée à ce joueur.
 * @param camLargeur Largeur de la caméra en pixels.
 * @param camHauteur Hauteur de la caméra en pixels.
 * @return Nothing
 */
void deplacerJoueur(Perso *j, Background *bg,
                    int haut, int bas, int gauche, int droite,
                    SDL_Rect *camera, int camLargeur, int camHauteur)
{
    int i;

    if (droite) {
        if (j->pos.x + j->pos.w < camera->x + camLargeur - MARGE) j->pos.x += VITESSE;
        else scrolling(bg, 0, VITESSE);
        for (i = 0; i < bg->nbPlateformes; i++) {
            if (!bg->plateformes[i].active) continue;
            if (rectCollide(j->pos, bg->plateformes[i].rect))
                j->pos.x = bg->plateformes[i].rect.x - j->pos.w;
        }
    }
    if (gauche) {
        if (j->pos.x > camera->x + MARGE) j->pos.x -= VITESSE;
        else scrolling(bg, 1, VITESSE);
        for (i = 0; i < bg->nbPlateformes; i++) {
            if (!bg->plateformes[i].active) continue;
            if (rectCollide(j->pos, bg->plateformes[i].rect))
                j->pos.x = bg->plateformes[i].rect.x + bg->plateformes[i].rect.w;
        }
    }
    if (bas) {
        if (j->pos.y + j->pos.h < camera->y + camHauteur - MARGE) j->pos.y += VITESSE;
        else scrolling(bg, 3, VITESSE);
        for (i = 0; i < bg->nbPlateformes; i++) {
            if (!bg->plateformes[i].active) continue;
            if (rectCollide(j->pos, bg->plateformes[i].rect))
                j->pos.y = bg->plateformes[i].rect.y - j->pos.h;
        }
    }
    if (haut) {
        if (j->pos.y > camera->y + MARGE) j->pos.y -= VITESSE;
        else scrolling(bg, 2, VITESSE);
        for (i = 0; i < bg->nbPlateformes; i++) {
            if (!bg->plateformes[i].active) continue;
            if (rectCollide(j->pos, bg->plateformes[i].rect))
                j->pos.y = bg->plateformes[i].rect.y + bg->plateformes[i].rect.h;
        }
    }

    /* Clamp du joueur dans les limites du monde */
    if (j->pos.x < 0) j->pos.x = 0;
    if (j->pos.y < 0) j->pos.y = 0;
    if (j->pos.x + j->pos.w > bg->largeur) j->pos.x = bg->largeur - j->pos.w;
    if (j->pos.y + j->pos.h > bg->hauteur) j->pos.y = bg->hauteur - j->pos.h;

    /* Centrage de la caméra sur le joueur */
    camera->x = j->pos.x + j->pos.w / 2 - camLargeur / 2;
    camera->y = j->pos.y + j->pos.h / 2 - camHauteur / 2;
    if (camera->x < 0) camera->x = 0;
    if (camera->y < 0) camera->y = 0;
    if (camera->x + camLargeur > bg->largeur) camera->x = bg->largeur - camLargeur;
    if (camera->y + camHauteur > bg->hauteur) camera->y = bg->hauteur - camHauteur;
}


/* ============================================================
 *  TEMPS
 * ============================================================ */

/**
 * @brief Initialise le chronomètre en enregistrant le tick SDL de départ.
 * @param t Pointeur vers la structure Temps.
 * @return Nothing
 */
void initTemps(Temps *t)
{
    t->start   = SDL_GetTicks();
    t->current = t->start;
}

/**
 * @brief Met à jour le tick courant du chronomètre avec SDL_GetTicks.
 * @param t Pointeur vers la structure Temps.
 * @return Nothing
 */
void updateTemps(Temps *t)
{
    t->current = SDL_GetTicks();
}

/**
 * @brief Retourne le temps écoulé en secondes depuis l'initialisation.
 * @param t Structure Temps.
 * @return Nombre entier de secondes écoulées.
 */
int getTemps(Temps t)
{
    return (int)((t.current - t.start) / 1000);
}

/**
 * @brief Formate le temps écoulé en "MM:SS" dans un buffer fourni.
 * @param t      Structure Temps source.
 * @param buffer Tableau de caractères de destination.
 * @param size   Taille maximale du buffer.
 * @return Nothing
 */
void afficherTemps(Temps t, char *buffer, int size)
{
    int total = getTemps(t);
    snprintf(buffer, size, "%02d:%02d", total / 60, total % 60);
}


/* ============================================================
 *  HUD
 * ============================================================ */

/**
 * @brief Initialise le HUD : chargement de la police TTF et couleur blanche.
 * @param h Pointeur vers la structure HUD.
 * @return Nothing
 */
void initHUD(HUD *h)
{
    TTF_Init();
    h->font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
    if (!h->font) printf("Erreur police HUD: %s\n", TTF_GetError());
    h->color = (SDL_Color){255, 255, 255, 255};
}

/**
 * @brief Rend le chronomètre formaté "Temps: MM:SS" en haut à gauche de l'écran.
 * @param h        Structure HUD contenant la police et la couleur.
 * @param renderer Rendu SDL cible.
 * @param temps    Temps en secondes à afficher.
 * @return Nothing
 */
void afficherHUD(HUD h, SDL_Renderer *renderer, int temps)
{
    if (!h.font) return;
    char texte[32];
    snprintf(texte, sizeof(texte), "Temps: %02d:%02d", temps / 60, temps % 60);
    SDL_Surface *surf = TTF_RenderText_Solid(h.font, texte, h.color);
    if (!surf) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect pos = {20, 20, surf->w, surf->h};
    SDL_RenderCopy(renderer, tex, NULL, &pos);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

/**
 * @brief Libère les ressources du HUD et ferme TTF.
 * @param h Pointeur vers la structure HUD.
 * @return Nothing
 */
void libererHUD(HUD *h)
{
    if (h->font) TTF_CloseFont(h->font);
    TTF_Quit();
}


/* ============================================================
 *  GUIDE
 * ============================================================ */

/**
 * @brief Initialise le guide d'aide avec son contenu textuel et ses paramètres visuels.
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void initGuide(Guide *g)
{
    g->font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 15);
    if (!g->font) printf("Erreur police Guide: %s\n", TTF_GetError());

    g->couleurTexte = (SDL_Color){255, 255, 200, 255};
    g->couleurFond  = (SDL_Color){20,  20,  20,  210};
    g->zone         = (SDL_Rect){555, 10, 235, 200};
    g->visible      = 0;

    const char *contenu[] = {
        "=== GUIDE DU JEU ===",
        "ZQSD : joueur 1",
        "Fleches : joueur 2",
        "M : mono <-> multi",
        "1 / 2 : niveau",
        "H : guide on/off",
        "ECHAP : scores",
        "Bleu=fixe Vert=mobile",
        "Orange=destructible"
    };
    int n = (int)(sizeof(contenu) / sizeof(contenu[0]));
    if (n > MAX_LIGNES_GUIDE) n = MAX_LIGNES_GUIDE;
    for (int i = 0; i < n; i++) {
        strncpy(g->lignes[i], contenu[i], 63);
        g->lignes[i][63] = '\0';
    }
    g->nbLignes = n;
}

/**
 * @brief Dessine le panneau d'aide à l'écran si le guide est visible.
 * @param g        Structure Guide à afficher.
 * @param renderer Rendu SDL cible.
 * @return Nothing
 */
void afficherGuide(Guide g, SDL_Renderer *renderer)
{
    if (!g.visible || !g.font) return;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, g.couleurFond.r, g.couleurFond.g,
                           g.couleurFond.b, g.couleurFond.a);
    SDL_RenderFillRect(renderer, &g.zone);
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_RenderDrawRect(renderer, &g.zone);

    int y = g.zone.y + 8;
    for (int i = 0; i < g.nbLignes; i++) {
        if (!g.lignes[i][0]) { y += 6; continue; }
        SDL_Surface *surf = TTF_RenderText_Solid(g.font, g.lignes[i], g.couleurTexte);
        if (!surf) { y += 18; continue; }
        SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_Rect dst = {g.zone.x + 8, y, surf->w, surf->h};
        if (dst.y + dst.h < g.zone.y + g.zone.h)
            SDL_RenderCopy(renderer, tex, NULL, &dst);
        SDL_FreeSurface(surf);
        SDL_DestroyTexture(tex);
        y += 18;
    }
}

/**
 * @brief Libère la police TTF du guide.
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void libererGuide(Guide *g) { if (g->font) TTF_CloseFont(g->font); }

/**
 * @brief Bascule la visibilité du guide entre affiché et masqué.
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void toggleGuide(Guide *g)  { g->visible = !g->visible; }


/* ============================================================
 *  SCORES
 * ============================================================ */

/**
 * @brief Charge les scores depuis le fichier FICHIER_SCORES dans le tableau.
 * @param t Pointeur vers le TableauScores à remplir.
 * @return Nothing
 */
void chargerScores(TableauScores *t)
{
    t->nb = 0;
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (!f) return;
    while (t->nb < MAX_SCORES) {
        Score s;
        if (fscanf(f, "%31s %d", s.nom, &s.temps) != 2) break;
        t->scores[t->nb++] = s;
    }
    fclose(f);
}

/**
 * @brief Trie le tableau des scores par ordre croissant de temps (tri à bulles).
 * @param t Pointeur vers le TableauScores à trier.
 * @return Nothing
 */
static void trierScores(TableauScores *t)
{
    for (int i = 0; i < t->nb - 1; i++)
        for (int j = i + 1; j < t->nb; j++)
            if (t->scores[j].temps < t->scores[i].temps) {
                Score tmp    = t->scores[i];
                t->scores[i] = t->scores[j];
                t->scores[j] = tmp;
            }
}

/**
 * @brief Ajoute le score courant au tableau, le trie et le sauvegarde dans le fichier.
 * @param ms         Pointeur vers le MenuScore contenant le nom saisi.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return Nothing
 */
void sauvegarderScore(MenuScore *ms, int tempsFinal)
{
    if (ms->tableau.nb < MAX_SCORES) {
        Score nouveau;
        strncpy(nouveau.nom, ms->nomSaisi, MAX_NOM - 1);
        nouveau.nom[MAX_NOM - 1] = '\0';
        nouveau.temps = tempsFinal;
        ms->tableau.scores[ms->tableau.nb++] = nouveau;
    }
    trierScores(&ms->tableau);
    if (ms->tableau.nb > MAX_SCORES) ms->tableau.nb = MAX_SCORES;

    FILE *f = fopen(FICHIER_SCORES, "w");
    if (!f) return;
    for (int i = 0; i < ms->tableau.nb; i++)
        fprintf(f, "%s %d\n", ms->tableau.scores[i].nom, ms->tableau.scores[i].temps);
    fclose(f);
}

/**
 * @brief Initialise le MenuScore : polices, couleurs et chargement des scores existants.
 * @param ms Pointeur vers la structure MenuScore.
 * @return Nothing
 */
void initMenuScore(MenuScore *ms)
{
    ms->font      = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 20);
    ms->fontTitre = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 28);
    ms->couleurTexte  = (SDL_Color){255, 255, 255, 255};
    ms->couleurFond   = (SDL_Color){10,  10,  40,  230};
    ms->couleurTitre  = (SDL_Color){255, 215, 0,   255};
    ms->couleurSaisie = (SDL_Color){100, 220, 100, 255};
    ms->nomSaisi[0]   = '\0';
    ms->longueurNom   = 0;
    ms->etat          = SCORE_SAISIE;
    ms->visible       = 0;
    chargerScores(&ms->tableau);
}

/**
 * @brief Fonction interne : dessine un texte centré horizontalement à une position donnée.
 * @param r   Rendu SDL cible.
 * @param f   Police TTF à utiliser.
 * @param txt Chaîne de caractères à afficher.
 * @param c   Couleur du texte.
 * @param x   Centre horizontal du texte.
 * @param y   Position verticale du texte.
 * @return Nothing
 */
static void drawText(SDL_Renderer *r, TTF_Font *f,
                     const char *txt, SDL_Color c, int x, int y)
{
    if (!f || !txt || !txt[0]) return;
    SDL_Surface *s = TTF_RenderText_Solid(f, txt, c);
    if (!s) return;
    SDL_Texture *t = SDL_CreateTextureFromSurface(r, s);
    SDL_Rect dst = {x - s->w / 2, y, s->w, s->h};
    SDL_RenderCopy(r, t, NULL, &dst);
    SDL_FreeSurface(s);
    SDL_DestroyTexture(t);
}

/**
 * @brief Affiche le menu des scores (saisie du nom ou tableau du classement).
 * @param ms         Pointeur vers la structure MenuScore.
 * @param renderer   Rendu SDL cible.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return Nothing
 */
void afficherMenuScore(MenuScore *ms, SDL_Renderer *renderer, int tempsFinal)
{
    if (!ms->visible) return;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, ms->couleurFond.r, ms->couleurFond.g,
                           ms->couleurFond.b, ms->couleurFond.a);
    SDL_Rect fond = {150, 80, 500, 440};
    SDL_RenderFillRect(renderer, &fond);
    SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
    SDL_RenderDrawRect(renderer, &fond);

    if (ms->etat == SCORE_SAISIE) {
        drawText(renderer, ms->fontTitre, "PARTIE TERMINEE !", ms->couleurTitre, 400, 110);

        char bufTemps[32];
        snprintf(bufTemps, sizeof(bufTemps), "Votre temps : %02d:%02d",
                 tempsFinal / 60, tempsFinal % 60);
        drawText(renderer, ms->font, bufTemps,              ms->couleurTexte, 400, 160);
        drawText(renderer, ms->font, "Entrez votre nom :",  ms->couleurTexte, 400, 210);

        SDL_Rect zone = {250, 245, 300, 40};
        SDL_SetRenderDrawColor(renderer, 30, 30, 80, 255);
        SDL_RenderFillRect(renderer, &zone);
        SDL_SetRenderDrawColor(renderer, 100, 220, 100, 255);
        SDL_RenderDrawRect(renderer, &zone);

        char affNom[MAX_NOM + 2];
        snprintf(affNom, sizeof(affNom), "%s_", ms->nomSaisi);
        drawText(renderer, ms->font, affNom,                        ms->couleurSaisie, 400, 252);
        drawText(renderer, ms->font, "ENTREE : confirmer",          ms->couleurTexte,  400, 320);
        drawText(renderer, ms->font, "ECHAP  : quitter sans sauvegarder", ms->couleurTexte, 400, 355);
    } else {
        drawText(renderer, ms->fontTitre, "MEILLEURS SCORES", ms->couleurTitre, 400, 100);
        SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
        SDL_RenderDrawLine(renderer, 170, 140, 630, 140);

        SDL_Color gris = {180, 180, 180, 255};
        drawText(renderer, ms->font, "#",     gris, 195, 150);
        drawText(renderer, ms->font, "NOM",   gris, 330, 150);
        drawText(renderer, ms->font, "TEMPS", gris, 560, 150);
        SDL_RenderDrawLine(renderer, 170, 178, 630, 178);

        for (int i = 0; i < ms->tableau.nb && i < 8; i++) {
            int y = 188 + i * 30;
            SDL_Color c = ms->couleurTexte;
            if (strcmp(ms->tableau.scores[i].nom, ms->nomSaisi) == 0 &&
                ms->tableau.scores[i].temps == tempsFinal)
                c = ms->couleurSaisie;

            char num[4]; snprintf(num, sizeof(num), "%d.", i + 1);
            drawText(renderer, ms->font, num, c, 195, y);
            drawText(renderer, ms->font, ms->tableau.scores[i].nom, c, 350, y);

            char tStr[16];
            snprintf(tStr, sizeof(tStr), "%02d:%02d",
                     ms->tableau.scores[i].temps / 60,
                     ms->tableau.scores[i].temps % 60);
            drawText(renderer, ms->font, tStr, c, 570, y);
        }
        SDL_RenderDrawLine(renderer, 170, 430, 630, 430);
        drawText(renderer, ms->font, "ECHAP : quitter le jeu", ms->couleurTexte, 400, 445);
    }
}

/**
 * @brief Traite les événements clavier dans le menu des scores (saisie nom / quitter).
 * @param ms         Pointeur vers la structure MenuScore.
 * @param event      Pointeur vers l'événement SDL à traiter.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return 1 si le jeu doit se terminer, 0 sinon.
 */
int gererEvenementScore(MenuScore *ms, SDL_Event *event, int tempsFinal)
{
    if (!ms->visible || event->type != SDL_KEYDOWN) return 0;

    if (ms->etat == SCORE_SAISIE) {
        SDL_Keycode k = event->key.keysym.sym;
        if (ms->longueurNom < MAX_NOM - 1) {
            if (k >= SDLK_a && k <= SDLK_z) {
                ms->nomSaisi[ms->longueurNom++] = (char)(k - SDLK_a + 'A');
                ms->nomSaisi[ms->longueurNom]   = '\0';
            } else if (k >= SDLK_0 && k <= SDLK_9) {
                ms->nomSaisi[ms->longueurNom++] = (char)('0' + k - SDLK_0);
                ms->nomSaisi[ms->longueurNom]   = '\0';
            }
        }
        if (k == SDLK_BACKSPACE && ms->longueurNom > 0)
            ms->nomSaisi[--ms->longueurNom] = '\0';
        if (k == SDLK_RETURN && ms->longueurNom > 0) {
            sauvegarderScore(ms, tempsFinal);
            ms->etat = SCORE_AFFICHAGE;
        }
        if (k == SDLK_ESCAPE) return 1;
    } else {
        if (event->key.keysym.sym == SDLK_ESCAPE) return 1;
    }
    return 0;
}

/**
 * @brief Libère les polices TTF du menu des scores.
 * @param ms Pointeur vers la structure MenuScore.
 * @return Nothing
 */
void libererMenuScore(MenuScore *ms)
{
    if (ms->font)      TTF_CloseFont(ms->font);
    if (ms->fontTitre) TTF_CloseFont(ms->fontTitre);
}
