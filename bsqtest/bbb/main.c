#include "bsq.h"

int ft_strlen(char *str)
{
	int l;
	while(str[l] != '\0')
		l++;
	return l;
}

char *ft_strdup(char *s)
{
	int n = ft_strlen(s);
	char *cpy = calloc(n, sizeof(char));
	if(!cpy)
		return NULL;
	for(int i = 0; i < n; ++i)
	{
		cpy[i] = s[i];
	}
	return cpy;
}

int solve_bsq(t_map *map)
{
	int **int_map = calloc(map->rows, sizeof(int *));
	if(!int_map) return 0;
	for(int i = 0; i < map->cols; ++i)
	{
		int_map[i] = calloc(map->cols, sizeof(int));
	}
	int max = 0, max_i = 0, max_j = 0;
	for(int i = 0; i < map->rows; i++)
	{
		for(int j = 0; j < map->cols; j++)
		{
			if(map->data[i][j] == map->empty)
			{
				if(i == 0 || j == 0)
					int_map[i][j] = 1;
				else
				{
					int min = int_map[i - 1][j];
					
				}
			}
		}
	}
}

int fill_map(char *fileName)
{
	t_map map;
	FILE *file = fileName ? fopen(fileName, "r") : stdin;
	if(!file)
		return 0;
	char *line = NULL;
	size_t n = 0;
	if(fscanf(file, "%d %c %c %c", &map.rows, &map.empty, &map.obstacle, &map.full) != 4)
		return 0;
	char *dummy = NULL;
	size_t dlen = 0;
	getline(&dummy, &dlen, file); // lit le \n resté après fscanf
	free(dummy);
	map.data = calloc(map.rows, sizeof(char *));
	if(!map.data)
		return 0;
	fprintf(stdout, "map.rows = %d\n", map.rows);
	int row = 0;
	ssize_t read;
	while((read = getline(&line, &n, file)) != -1)
	{
		if(line[read -1] == '\n')
			line[read - 1] = '\0';
		if(row == 0)
			map.cols = ft_strlen(line);
		if(map.cols != ft_strlen(line))
			return (free(line), 0);
		map.data[row] = ft_strdup(line);
		row++;
	}
	free(line);
	if(fileName) fclose(file);
	if(row != map.rows)
		return 0;
	solve_bsq(&map);
}


int main (int ac, char **av)
{
	if(ac == 1)
	{
		if(!fill_map(NULL))
			return EXIT_FAILURE;
		return EXIT_SUCCESS;
	}

	for(int i = 1; i < ac; ++i)
	{
		fill_map(av[i]);
	}
}
