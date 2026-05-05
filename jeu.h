/**
 * @file jeu.h
 * @brief Déclarations des structures et fonctions du jeu de plateformes SDL2.
 * @author Amine
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient toutes les déclarations de types, structures et fonctions
 * utilisées dans le jeu : gestion du background, des personnages, du temps,
 * du HUD, du guide d'aide et du menu des scores.
 */

#ifndef JEU_H
#define JEU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/* ============================================================
 *  PLATEFORMES
 * ============================================================ */

/**
 * @brief Enumération des types de plateformes disponibles dans le jeu.
 */
typedef enum {
    PLATEFORME_FIXE,         /**< Plateforme statique, ne se déplace pas. */
    PLATEFORME_MOBILE,       /**< Plateforme qui se déplace horizontalement. */
    PLATEFORME_DESTRUCTIBLE  /**< Plateforme qui disparaît au contact du joueur. */
} TypePlateforme;

/**
 * @struct Plateforme
 * @brief Représente une plateforme dans le niveau.
 */
typedef struct {
    SDL_Rect       rect;    /**< Rectangle définissant la position et la taille. */
    TypePlateforme type;    /**< Type de la plateforme (fixe, mobile, destructible). */
    int            active;  /**< Indique si la plateforme est active (1) ou détruite (0). */
    int            dx;      /**< Vitesse de déplacement horizontal (pour mobile). */
    int            dirX;    /**< Direction courante : 1 = droite, -1 = gauche. */
    int            rangeX;  /**< Amplitude de déplacement en pixels. */
    int            originX; /**< Position X d'origine pour le déplacement. */
} Plateforme;


/* ============================================================
 *  MODE D'AFFICHAGE
 * ============================================================ */

/**
 * @brief Enumération des modes d'affichage de la fenêtre.
 */
typedef enum {
    MODE_MONO,  /**< Mode vue unique pour un seul joueur. */
    MODE_MULTI  /**< Mode écran partagé pour deux joueurs. */
} ModeAffichage;


/* ============================================================
 *  BACKGROUND
 * ============================================================ */

/** @brief Nombre maximum de plateformes par niveau. */
#define MAX_PLATEFORMES 20

/**
 * @struct Background
 * @brief Représente le fond du jeu avec sa caméra et ses plateformes.
 */
typedef struct {
    SDL_Texture *image;                       /**< Texture de l'image de fond. */
    SDL_Rect     camera;                      /**< Caméra du joueur 1. */
    SDL_Rect     camera2;                     /**< Caméra du joueur 2 (mode multi). */
    int          largeur;                     /**< Largeur totale du background en pixels. */
    int          hauteur;                     /**< Hauteur totale du background en pixels. */
    int          niveau;                      /**< Numéro du niveau actif. */
    Plateforme   plateformes[MAX_PLATEFORMES];/**< Tableau des plateformes du niveau. */
    int          nbPlateformes;               /**< Nombre de plateformes actives. */
} Background;

/**
 * @brief Initialise le background avec une image et les plateformes du niveau.
 * @param bg       Pointeur vers la structure Background à initialiser.
 * @param renderer Rendu SDL utilisé pour créer la texture.
 * @param path     Chemin vers le fichier image BMP du fond.
 * @param niveau   Numéro du niveau (1 ou 2) définissant les plateformes.
 * @return Nothing
 */
void initBackground(Background *bg, SDL_Renderer *renderer,
                    const char *path, int niveau);

/**
 * @brief Affiche le background et ses plateformes selon le mode d'affichage.
 * @param bg       Structure Background à afficher.
 * @param renderer Rendu SDL cible.
 * @param mode     Mode d'affichage (MODE_MONO ou MODE_MULTI).
 * @return Nothing
 */
void afficher(Background bg, SDL_Renderer *renderer, ModeAffichage mode);

/**
 * @brief Déplace la caméra du background dans une direction donnée.
 * @param bg        Pointeur vers le Background.
 * @param direction 0=droite, 1=gauche, 2=haut, 3=bas.
 * @param pas       Nombre de pixels de déplacement.
 * @return Nothing
 */
void scrolling(Background *bg, int direction, int pas);

/**
 * @brief Met à jour la position des plateformes mobiles.
 * @param bg Pointeur vers le Background contenant les plateformes.
 * @return Nothing
 */
void updatePlateformes(Background *bg);

/**
 * @brief Désactive une plateforme destructible.
 * @param bg    Pointeur vers le Background.
 * @param index Indice de la plateforme à détruire dans le tableau.
 * @return Nothing
 */
void detruirePlateforme(Background *bg, int index);


/* ============================================================
 *  PERSONNAGE
 * ============================================================ */

/**
 * @struct Perso
 * @brief Représente un personnage joueur.
 */
typedef struct {
    SDL_Texture *image; /**< Texture du sprite du personnage. */
    SDL_Rect     pos;   /**< Position et dimensions du personnage dans le monde. */
} Perso;

/**
 * @brief Initialise un personnage avec son image et sa position de départ.
 * @param p        Pointeur vers le Perso à initialiser.
 * @param renderer Rendu SDL utilisé pour créer la texture.
 * @param path     Chemin vers le fichier image BMP du personnage.
 * @param startX   Position X de départ dans le monde.
 * @param startY   Position Y de départ dans le monde.
 * @return Nothing
 */
void initPerso(Perso *p, SDL_Renderer *renderer,
               const char *path, int startX, int startY);

/**
 * @brief Affiche le personnage à l'écran en tenant compte de la caméra.
 * @param p        Structure Perso à afficher.
 * @param renderer Rendu SDL cible.
 * @param camera   Rectangle caméra définissant la vue.
 * @param ecran    Rectangle de la zone d'affichage sur l'écran.
 * @return Nothing
 */
void afficherPerso(Perso p, SDL_Renderer *renderer,
                   SDL_Rect camera, SDL_Rect ecran);

/**
 * @brief Déplace un joueur, gère la caméra et les collisions avec les plateformes.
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
                    SDL_Rect *camera, int camLargeur, int camHauteur);


/* ============================================================
 *  TEMPS
 * ============================================================ */

/**
 * @struct Temps
 * @brief Gère le chronométrage du jeu.
 */
typedef struct {
    Uint32 start;   /**< Tick SDL au démarrage du chronomètre. */
    Uint32 current; /**< Tick SDL à la dernière mise à jour. */
} Temps;

/**
 * @brief Initialise le chronomètre en enregistrant le tick de départ.
 * @param t Pointeur vers la structure Temps.
 * @return Nothing
 */
void initTemps(Temps *t);

/**
 * @brief Met à jour le tick courant du chronomètre.
 * @param t Pointeur vers la structure Temps.
 * @return Nothing
 */
void updateTemps(Temps *t);

/**
 * @brief Retourne le temps écoulé en secondes depuis le démarrage.
 * @param t Structure Temps.
 * @return Nombre de secondes écoulées (entier).
 */
int  getTemps(Temps t);

/**
 * @brief Remplit un buffer avec le temps formaté "MM:SS".
 * @param t      Structure Temps.
 * @param buffer Tableau de caractères de destination.
 * @param size   Taille du buffer.
 * @return Nothing
 */
void afficherTemps(Temps t, char *buffer, int size);


/* ============================================================
 *  HUD
 * ============================================================ */

/**
 * @struct HUD
 * @brief Affichage tête haute (chronomètre visible à l'écran).
 */
typedef struct {
    TTF_Font  *font;  /**< Police TTF utilisée pour le texte du HUD. */
    SDL_Color  color; /**< Couleur du texte affiché. */
} HUD;

/**
 * @brief Initialise le HUD en chargeant la police et définissant la couleur.
 * @param h Pointeur vers la structure HUD.
 * @return Nothing
 */
void initHUD(HUD *h);

/**
 * @brief Affiche le chronomètre à l'écran via le HUD.
 * @param h        Structure HUD.
 * @param renderer Rendu SDL cible.
 * @param temps    Temps en secondes à afficher.
 * @return Nothing
 */
void afficherHUD(HUD h, SDL_Renderer *renderer, int temps);

/**
 * @brief Libère les ressources du HUD (ferme la police TTF).
 * @param h Pointeur vers la structure HUD.
 * @return Nothing
 */
void libererHUD(HUD *h);


/* ============================================================
 *  GUIDE D'AIDE
 * ============================================================ */

/** @brief Nombre maximum de lignes dans le guide d'aide. */
#define MAX_LIGNES_GUIDE 10

/**
 * @struct Guide
 * @brief Panneau d'aide affichant les contrôles du jeu.
 */
typedef struct {
    TTF_Font  *font;                            /**< Police TTF du guide. */
    SDL_Color  couleurTexte;                    /**< Couleur du texte. */
    SDL_Color  couleurFond;                     /**< Couleur de fond du panneau. */
    SDL_Rect   zone;                            /**< Zone de rendu du guide à l'écran. */
    char       lignes[MAX_LIGNES_GUIDE][64];    /**< Lignes de texte à afficher. */
    int        nbLignes;                        /**< Nombre de lignes valides. */
    int        visible;                         /**< 1 si le guide est affiché, 0 sinon. */
} Guide;

/**
 * @brief Initialise le guide d'aide avec son contenu et ses paramètres graphiques.
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void initGuide(Guide *g);

/**
 * @brief Affiche le guide d'aide si celui-ci est visible.
 * @param g        Structure Guide.
 * @param renderer Rendu SDL cible.
 * @return Nothing
 */
void afficherGuide(Guide g, SDL_Renderer *renderer);

/**
 * @brief Libère la police TTF du guide.
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void libererGuide(Guide *g);

/**
 * @brief Bascule la visibilité du guide (afficher/masquer).
 * @param g Pointeur vers la structure Guide.
 * @return Nothing
 */
void toggleGuide(Guide *g);


/* ============================================================
 *  SCORES
 * ============================================================ */

/** @brief Nombre maximum de scores conservés. */
#define MAX_SCORES     10

/** @brief Longueur maximale d'un nom de joueur. */
#define MAX_NOM        32

/** @brief Nom du fichier de sauvegarde des scores. */
#define FICHIER_SCORES "scores.txt"

/**
 * @struct Score
 * @brief Représente une entrée dans le tableau des scores.
 */
typedef struct {
    char nom[MAX_NOM]; /**< Nom du joueur. */
    int  temps;        /**< Temps réalisé en secondes. */
} Score;

/**
 * @struct TableauScores
 * @brief Contient la liste des meilleurs scores.
 */
typedef struct {
    Score scores[MAX_SCORES]; /**< Tableau des scores enregistrés. */
    int   nb;                 /**< Nombre de scores valides dans le tableau. */
} TableauScores;

/**
 * @brief Enumération des états du menu des scores.
 */
typedef enum {
    SCORE_SAISIE,    /**< Etat de saisie du nom du joueur. */
    SCORE_AFFICHAGE  /**< Etat d'affichage du classement. */
} EtatScore;

/**
 * @struct MenuScore
 * @brief Gère l'interface complète du menu des scores (saisie + classement).
 */
typedef struct {
    TTF_Font      *font;               /**< Police normale du menu. */
    TTF_Font      *fontTitre;          /**< Police titre (plus grande). */
    SDL_Color      couleurTexte;       /**< Couleur du texte standard. */
    SDL_Color      couleurFond;        /**< Couleur de fond du panneau. */
    SDL_Color      couleurTitre;       /**< Couleur du titre. */
    SDL_Color      couleurSaisie;      /**< Couleur du nom en cours de saisie. */
    char           nomSaisi[MAX_NOM];  /**< Nom saisi par le joueur. */
    int            longueurNom;        /**< Longueur actuelle du nom saisi. */
    EtatScore      etat;               /**< Etat courant du menu (saisie/affichage). */
    TableauScores  tableau;            /**< Tableau des meilleurs scores chargé. */
    int            visible;            /**< 1 si le menu est affiché, 0 sinon. */
} MenuScore;

/**
 * @brief Initialise le menu des scores (polices, couleurs, chargement des scores).
 * @param ms Pointeur vers la structure MenuScore.
 * @return Nothing
 */
void initMenuScore(MenuScore *ms);

/**
 * @brief Affiche le menu des scores (saisie du nom ou classement).
 * @param ms         Pointeur vers la structure MenuScore.
 * @param renderer   Rendu SDL cible.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return Nothing
 */
void afficherMenuScore(MenuScore *ms, SDL_Renderer *renderer, int tempsFinal);

/**
 * @brief Traite les événements clavier dans le menu des scores.
 * @param ms         Pointeur vers la structure MenuScore.
 * @param event      Pointeur vers l'événement SDL à traiter.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return 1 si le jeu doit se terminer, 0 sinon.
 */
int  gererEvenementScore(MenuScore *ms, SDL_Event *event, int tempsFinal);

/**
 * @brief Sauvegarde le score courant dans le fichier et trie le tableau.
 * @param ms         Pointeur vers la structure MenuScore.
 * @param tempsFinal Temps final de la partie en secondes.
 * @return Nothing
 */
void sauvegarderScore(MenuScore *ms, int tempsFinal);

/**
 * @brief Charge les scores depuis le fichier FICHIER_SCORES.
 * @param t Pointeur vers le TableauScores à remplir.
 * @return Nothing
 */
void chargerScores(TableauScores *t);

/**
 * @brief Libère les polices TTF du menu des scores.
 * @param ms Pointeur vers la structure MenuScore.
 * @return Nothing
 */
void libererMenuScore(MenuScore *ms);

#endif
