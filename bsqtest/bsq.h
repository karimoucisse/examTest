#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_map
{
	int map_height;
	int map_width;
	char **maps;
	char *file_name;
	char *first_line;
	FILE *file;

	int nbr_line_map;
	char empty_char;
	char obstacle_char;
	char full_char;
} t_map;
