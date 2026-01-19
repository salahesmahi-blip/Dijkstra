#define _GNU_SOURCE
#include "liste_noeud.h"

#include <stdlib.h>
#include <math.h>
#include <stdbool.h>



typedef struct cellule {
    coord_t noeud;
    float cout;
    coord_t precedent;
    struct cellule* suivante;
} cellule;

struct liste_noeud_t {
    cellule* tete;
};



static coord_t coord_invalide(void) {
    return creer_coord(-1, -1);
}

static cellule* trouver_cellule(const liste_noeud_t* liste, coord_t noeud) {
    cellule* cur = liste->tete;
    while (cur != NULL) {
        if (memes_coord(cur->noeud, noeud)) {
            return cur;
        }
        cur = cur->suivante;
    }
    return NULL;
}

/**
 * creer_liste : crée une liste de noeuds, initialement vide
 *
 * Post-conditions : `r = creer_liste()` => `r != NULL`, `est_vide_liste(r)`
 * @return liste nouvellement créée (de type liste_noeud_t)
 */
liste_noeud_t* creer_liste(void) {
    liste_noeud_t* l = (liste_noeud_t*)malloc(sizeof(*l));
    if (l == NULL) return NULL;
    l->tete = NULL;
    return l;
}

/**
 * detruire_liste : détruit la liste passée en paramètre
 *
 * Pré-conditions : liste_ptr != NULL
 * Post-conditions : *liste_ptr == NULL
 *
 * @param liste_ptr pointeur sur la liste à détruire
 */
void detruire_liste(liste_noeud_t** liste_ptr) {
    if (liste_ptr == NULL || *liste_ptr == NULL) return;

    cellule* courant = (*liste_ptr)->tete;
    while (courant != NULL) {
        cellule* suivant = courant->suivante;
        free(courant);
        courant = suivant;
    }

    free(*liste_ptr);
    *liste_ptr = NULL;
}

/**
 * est_vide_liste : test si la liste passée en paramètre est vide
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in] liste à tester
 * @return vrai ssi la liste ne contient aucun élément
 */
bool est_vide_liste(const liste_noeud_t* liste) {
    return (liste->tete == NULL);
}

/**
 * contient_noeud_liste : test si le noeud donné appartient à la liste donnée.
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in] liste à parcourir
 * @param noeud noeud à rechercher
 * @return vrai ssi noeud est dans liste
 */
bool contient_noeud_liste(const liste_noeud_t* liste, coord_t coord) {
    return (trouver_cellule(liste, coord) != NULL);
}

/**
 * contient_arrete_liste : test si l'arrête donnée appartient à la liste donnée.
 * L'arrête (source, destination) appartient à la liste ssi source et destination appartiennent
 * à liste et si prec(destination) == source.
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in] liste à parcourir
 * @param source noeud source de l'arrête
 * @param destination noeud destination de l'arrête
 * @return vrai ssi l'arrête (source,destination) est dans liste
 */
bool contient_arrete_liste(const liste_noeud_t* liste, coord_t source, coord_t destination) {
    cellule* c = trouver_cellule(liste, destination);
    if (c == NULL) return false;
    return memes_coord(c->precedent, source);
}

/**
 * cout_noeud_liste : récupère le coût associé au noeud donné dans la liste donnée.
 * Si le noeud n'existe pas dans la liste, retourne `INFINITY`.
 *
 * Pré-conditions : liste != NULL
 * Post-conditions : `contient_noeud_liste(liste, noeud)` <=> `cout_noeud_liste(liste, noeud) != INFINITY`
 *
 * @param liste [in] liste à parcourir
 * @param noeud noeud dont on veut la distance
 * @return coût associé à noeud dans liste ou INFINITY si noeud n'est pas dans liste
 */
float cout_noeud_liste(const liste_noeud_t* liste, coord_t coord) {
    cellule* c = trouver_cellule(liste, coord);
    if (c == NULL) return INFINITY;
    return c->cout;
}

/**
 * precedent_noeud_liste : récupère le noeud précédent associé au noeud donné dans la liste donnée.
 * Si le noeud n'existe pas, retourne des coordonnées négatives.
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in] liste à parcourir
 * @param noeud noeud dont on veut le précédent
 * @return précédent associé au noeud dans la liste (ou coordonnées négatives si le noeud n'existe pas)
 */
coord_t precedent_noeud_liste(const liste_noeud_t* liste, coord_t coord) {
    cellule* c = trouver_cellule(liste, coord);
    if (c == NULL) return coord_invalide();
    return c->precedent;
}

/**
 * min_noeud_liste : trouve le (un) noeud de la liste dont le coût associé est le plus petit.
 *
 * Pré-conditions : liste non NULL, liste non vide
 *
 * @param liste [in] liste à parcourir
 * @return noeud qui minimise le coût
 */
coord_t min_noeud_liste(const liste_noeud_t* liste) {
   
    cellule* cur = liste->tete;

    coord_t best_noeud = cur->noeud;
    float best_cout = cur->cout;

    cur = cur->suivante;
    while (cur != NULL) {
        if (cur->cout < best_cout) {
            best_cout = cur->cout;
            best_noeud = cur->noeud;
        }
        cur = cur->suivante;
    }
    return best_noeud;
}

/**
 * inserer_noeud_liste : modifie les valeurs associées au noeud donné dans la liste donnée, et ajoute
 * le noeud s'il n'existe pas déjà.
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in,out] liste à modifier
 * @param noeud noeud à modifier
 * @param precedent nouveau noeud précédent pour noeud
 * @param cout nouveau coût pour noeud
 */
void inserer_noeud_liste(liste_noeud_t* liste, coord_t coordonnees, coord_t precedent, float cout) {
    cellule* c = trouver_cellule(liste, coordonnees);
    if (c != NULL) {
        c->precedent = precedent;
        c->cout = cout;
        return;
    }

    cellule* n = (cellule*)malloc(sizeof(*n));
    if (n == NULL) return;

    n->noeud = coordonnees;
    n->precedent = precedent;
    n->cout = cout;

    n->suivante = liste->tete;
    liste->tete = n;
}

/**
 * supprimer_noeud_liste : supprime le noeud donné de la liste. Si le noeud n'est pas dans la liste,
 * ne fait rien.
 *
 * Pré-conditions : liste != NULL
 *
 * @param liste [in,out] liste à modifier
 * @param noeud noeud à supprimer de liste
 */
void supprimer_noeud_liste(liste_noeud_t* liste, coord_t coord) {
    cellule* prec = NULL;
    cellule* cur = liste->tete;

    while (cur != NULL) {
        if (memes_coord(cur->noeud, coord)) {
            if (prec == NULL) {
                liste->tete = cur->suivante;
            } else {
                prec->suivante = cur->suivante;
            }
            free(cur);
            return;
        }
        prec = cur;
        cur = cur->suivante;
    }
}

