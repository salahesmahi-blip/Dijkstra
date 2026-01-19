#include "coord.h"


#include "coord.h"
#include <math.h>

coord_t creer_coord(int x, int y) {
    coord_t c;
    c.x = x;
    c.y = y;
    return c;
}


int get_x(coord_t c) {
    return c.x;
}

int get_y(coord_t c) {
    return c.y;
}


void set_x(coord_t *c, int x) {
    c->x = x;
}

void set_y(coord_t *c, int y) {
    c->y = y;
}


bool memes_coord(coord_t c1, coord_t c2) {
    return (c1.x == c2.x) && (c1.y == c2.y);
}


coord_t translation(coord_t c, int dx, int dy) {
    coord_t resultat;
    resultat.x = c.x + dx;
    resultat.y = c.y + dy;
    return resultat;
}


float distance_euclidienne(coord_t c1, coord_t c2) {
    int dx = c2.x - c1.x;
    int dy = c2.y - c1.y;
    return sqrtf((float)(dx * dx + dy * dy));
}
