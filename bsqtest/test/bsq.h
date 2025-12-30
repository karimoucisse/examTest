#ifndef BSQ_H
#define BSQ_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct s_map {
    int rows;
    int cols;
    char empty;
    char obstacle;
    char full;
    char **data;
} t_map;

t_map *read_map(const char *filename);
void free_map(t_map *map);
int solve_bsq(t_map *map);
void print_map(t_map *map);
void map_error(void);

#endif
