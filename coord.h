
#ifndef COORD_H
#define COORD_H

#include <stdbool.h>


typedef struct {
    int x;
    int y;
} coord_t;


coord_t creer_coord(int x, int y);


int get_x(coord_t c);
int get_y(coord_t c);


void set_x(coord_t *c, int x);
void set_y(coord_t *c, int y);


bool memes_coord(coord_t c1, coord_t c2);


coord_t translation(coord_t c, int dx, int dy);

float distance_euclidienne(coord_t c1, coord_t c2);

#endif
