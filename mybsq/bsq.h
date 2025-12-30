#ifndef BSQ_H
#define BSQ_H

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

typedef struct s_map
{
	int w;
	int h;
	char **data;
	char empty;
	char obstacle;
	char full;
} t_map;


#endif
