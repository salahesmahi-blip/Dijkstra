#ifndef LISTE_NOEUD_H
#define LISTE_NOEUD_H

#include <stdbool.h>
#include <math.h>
#include "coord.h"


typedef struct liste_noeud_t liste_noeud_t;

/**
 * creer_liste : crée une liste de noeuds, initialement vide
 *
 * @return liste nouvellement créée (non NULL)
 */
liste_noeud_t* creer_liste(void);

/**
 * detruire_liste : détruit la liste passée en paramètre
 *
 * @param liste_ptr pointeur sur la liste à détruire
 */
void detruire_liste(liste_noeud_t** liste_ptr);

/**
 * est_vide_liste : teste si la liste est vide
 *
 * @param l liste à tester
 * @return true ssi la liste est vide
 */
bool est_vide_liste(const liste_noeud_t* l);

/**
 * contient_noeud_liste : teste si un noeud appartient à la liste
 *
 * @param l liste à parcourir
 * @param noeud noeud recherché
 * @return true ssi noeud est dans la liste
 */
bool contient_noeud_liste(const liste_noeud_t* l, const coord_t coord);

/**
 * contient_arrete_liste : teste si l’arête (source, destination) est dans la liste
 *
 * @param l liste à parcourir
 * @param source noeud source
 * @param destination noeud destination
 * @return true ssi prec(destination) == source
 */
bool contient_arrete_liste(const liste_noeud_t* l,
                           const coord_t source,
                           const coord_t destination);

/**
 * cout_noeud_liste : retourne le coût associé à destination
 *
 * @param l liste à parcourir
 * @param source noeud précédent attendu
 * @param destination noeud dont on veut le coût
 * @return coût ou INFINITY si absent
 */
float cout_noeud_liste(const liste_noeud_t* l,
                        coord_t coord);

/**
 * precedent_noeud_liste : retourne le précédent d’un noeud
 *
 * @param l liste à parcourir
 * @param noeud noeud concerné
 * @return coord invalide si absent
 */
coord_t precedent_noeud_liste(const liste_noeud_t* liste,
                              const coord_t coord);

/**
 * min_noeud_liste : retourne le noeud de coût minimal
 *
 * @param l liste non vide
 * @return noeud minimisant le coût
 */
coord_t min_noeud_liste(const liste_noeud_t* liste);

/**
 * inserer_noeud_liste : insère ou met à jour un noeud
 *
 * @param l liste à modifier
 * @param noeud noeud concerné
 * @param precedent précédent du noeud
 * @param cout coût associé
 */
void inserer_noeud_liste(liste_noeud_t* liste,
                         const coord_t coordonnees,
                         const coord_t precedent,
                         float cout);

/**
 * supprimer_noeud_liste : supprime un noeud de la liste
 *
 * @param l liste à modifier
 * @param noeud noeud à supprimer
 */
void supprimer_noeud_liste(liste_noeud_t* liste,
                            const coord_t coord);

#endif /* LISTE_NOEUD_H */

