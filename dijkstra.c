#include <stdlib.h>
#include <math.h>
#include <float.h>
#include "dijkstra.h"
#include "animation.h"
#include "liste_noeud.h"
#include "grille.h"
#include "coord.h"


static float cout(grille_t grille, coord_t courant, coord_t suivant) {
    float h1 = get_hauteur(grille, courant);
    float h2 = get_hauteur(grille, suivant);
    return 1.0f + fmaxf(h2 - h1, 0.0f);
}


static void construire_chemin_vers(
    const liste_noeud_t* visites,
    coord_t source,
    coord_t n,
    liste_noeud_t* chemin
) {
    if (memes_coord(n, source)) {
        return;
    }
    coord_t prec = precedent_noeud_liste(visites, n);
    construire_chemin_vers(visites, source, prec, chemin);
    float d = cout_noeud_liste(visites, n);
    inserer_noeud_liste(chemin, n, prec, d);
}

float dijkstra(
    grille_t grille,
    coord_t source,
    coord_t destination,
    float seuil,
    liste_noeud_t** chemin
) {
    liste_noeud_t* AVisiter = creer_liste();
    liste_noeud_t* Visites  = creer_liste();

    inserer_noeud_liste(AVisiter, source, source, 0.0f);

    while (!est_vide_liste(AVisiter)) {
        coord_t courant = min_noeud_liste(AVisiter);
        float cout_courant = cout_noeud_liste(AVisiter, courant);
        coord_t prec_courant = precedent_noeud_liste(AVisiter, courant);

        inserer_noeud_liste(
            Visites,
            courant,
            prec_courant,
            cout_courant
        );
        supprimer_noeud_liste(AVisiter, courant);

        if (memes_coord(courant, destination)) {
            break;
        }

        coord_t* voisins = NULL;
        size_t nb_voisins = get_voisins(grille, courant, seuil, &voisins);

        for (size_t i = 0; i < nb_voisins; i++) {
            coord_t v = voisins[i];

            if (contient_noeud_liste(Visites, v)) {
                continue;
            }

            float alt = cout_courant + cout(grille, courant, v);
            float dv  = cout_noeud_liste(AVisiter, v);

            if (alt < dv) {
                inserer_noeud_liste(AVisiter, v, courant, alt);
            }
        }
        free(voisins);
    }

    float cout_final = cout_noeud_liste(Visites, destination);

    if (chemin != NULL && cout_final < INFINITY) {
        *chemin = creer_liste();
        construire_chemin_vers(Visites, source, destination, *chemin);
        inserer_noeud_liste(*chemin, source, source, 0.0f);
    }

    detruire_liste(&AVisiter);
    detruire_liste(&Visites);

    return cout_final;
}

