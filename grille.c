#define _GNU_SOURCE
#include "grille.h"
#include <stdlib.h>
#include <math.h>


static size_t coord_lin(grille_t grille, coord_t position) {
    return (size_t)position.y * grille.largeur + (size_t)position.x;
}

grille_t creer_grille(int largeur, int profondeur) {
    grille_t g;
    g.largeur = largeur;
    g.profondeur = profondeur;
    g.hauteur = calloc((size_t)largeur * profondeur, sizeof(float));
    return g;
}

void detruire_grille(grille_t grille) {
    free(grille.hauteur);
}

bool dans_les_bornes(grille_t grille, coord_t position) {
    return position.x >= 0 &&
           position.y >= 0 &&
           position.x < grille.largeur &&
           position.y < grille.profondeur;
}

int get_largeur(grille_t grille) {
    return grille.largeur;
}

int get_profondeur(grille_t grille) {
    return grille.profondeur;
}

coord_t inferieur_gauche(grille_t grille) {
    (void)grille;
    return creer_coord(0, 0);
}

coord_t superieur_droit(grille_t grille) {
    return creer_coord(grille.largeur - 1, grille.profondeur - 1);
}

void set_hauteur(grille_t grille, coord_t position, float hauteur) {
    if (!dans_les_bornes(grille, position)) return;
    grille.hauteur[coord_lin(grille, position)] = hauteur;
}

float get_hauteur(grille_t grille, coord_t position) {
    if (!dans_les_bornes(grille, position)) return 0.0f;
    return grille.hauteur[coord_lin(grille, position)];
}

size_t get_voisins(grille_t grille, coord_t position, float seuil, coord_t** voisins) {
    *voisins = NULL;

    
    if (!dans_les_bornes(grille, position)) {
        return 0;
    }

    coord_t tmp[4];
    size_t n = 0;

    coord_t v;
    float h0 = get_hauteur(grille, position);

   
    v = creer_coord(position.x - 1, position.y);
    if (dans_les_bornes(grille, v) &&
        fabsf(get_hauteur(grille, v) - h0) <= seuil) {
        tmp[n++] = v;
    }

    
    v = creer_coord(position.x + 1, position.y);
    if (dans_les_bornes(grille, v) &&
        fabsf(get_hauteur(grille, v) - h0) <= seuil) {
        tmp[n++] = v;
    }

  
    v = creer_coord(position.x, position.y - 1);
    if (dans_les_bornes(grille, v) &&
        fabsf(get_hauteur(grille, v) - h0) <= seuil) {
        tmp[n++] = v;
    }

   
    v = creer_coord(position.x, position.y + 1);
    if (dans_les_bornes(grille, v) &&
        fabsf(get_hauteur(grille, v) - h0) <= seuil) {
        tmp[n++] = v;
    }

    if (n == 0) return 0;

    *voisins = malloc(n * sizeof(coord_t));
    for (size_t i = 0; i < n; i++) {
        (*voisins)[i] = tmp[i];
    }

    return n;
}

