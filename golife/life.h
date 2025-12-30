#ifndef LIFE_H
#define LIFE_H


#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

typedef struct s_map
{
	int w;
	int h;
	int it;
	char **map;
	int is_pen;
	int x;
	int y;
} t_map;

int gameOfLife(int w, int h, int i);

#endif
