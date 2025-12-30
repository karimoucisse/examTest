#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
typedef struct s_map
{
	int rows;
	int cols;
	char **data;
	char empty;
	char obstacle;
	char full;
} t_map;
