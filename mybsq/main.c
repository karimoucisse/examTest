#include "bsq.h"

int ft_strlen(char *s)
{
	int l = 0;
	while(s[l])
		l++;
	return l;
}

char *ft_strdup(char *l)
{
	char *cpy = calloc(ft_strlen(l), sizeof(char));
	if(!cpy)
		return NULL;
	for(int i = 0; i < ft_strlen(l); ++i)
	{
		cpy[i] = l[i];
	}
	return cpy;
}

int ft_min(int a, int b, int c)
{
	int min = a;
	if(min > b)
		min = b;
	if(min > c)
		return c;
	return min;
}

int solve_bsq(t_map *map)
{
	int **intData = calloc(map->h, sizeof(int *));
	if(!intData)
		return 0;
	for(int i = 0; i < map->h; ++i)
	{
		intData[i] = calloc(map->w, sizeof(int));
		if(!intData[i])	return 0;
	}
	int max = 0, max_i = 0, max_j = 0;
	for(int i = 0; i < map->h; ++i)
	{
		for(int j = 0; j < map->w; ++j)
		{
			if(map->data[i][j] == map->empty)
			{
				if(i == 0 || j == 0)
					intData[i][j] = 1;
				else
				{
					intData[i][j] = 1 + ft_min(intData[i][j - 1], intData[i - 1][j], intData[i - 1][j -  1]);
				}

				if(intData[i][j] > max)
				{
					max_i = i;
					max_j = j;
					max = intData[i][j];
				}
			}
			else
			{
				intData[i][j] = 0;
			}
		}
	}

	for(int i = max_i; i > max_i - max; --i)
	{
		for(int j = max_j; j > max_j - max; --j)
		{
			map->data[i][j] = map->full;
		}
	}
	return 1;
}

void printMap(t_map lst)
{
	for(int i = 0; i < lst.h; ++i)
	{
		for(int j = 0; j < lst.w; ++j)
		{
			putchar(lst.data[i][j]);
		}
		putchar('\n');
	}
}

int bsq(char *fileName)
{
	FILE *file = fileName ? fopen(fileName, "r") : stdin;
	if(!file)
		return 0;
	t_map map;
	if(fscanf(file, "%d %c %c %c", &map.h, &map.empty, &map.obstacle, &map.full) != 4)
		return 0;
	char *dummy = NULL;
	size_t dn = 0;
	if(getline(&dummy, &dn, file) == -1)
		return 0;
	map.data = calloc(map.h, sizeof(char *));
	if(!map.data)
		return 0;
	int row  = 0;
	char *line = NULL;
	size_t n = 0;
	ssize_t read = 0;
	while((read = getline(&line, &n, file)) != -1)
	{
		if(line[read - 1] == '\n')
			line[read - 1] = '\0';
		if(row == 0)
			map.w = ft_strlen(line);
		map.data[row] = ft_strdup(line);
		row++;
	}
	if(fileName) fclose(file);
	if(!solve_bsq(&map))
		return 0;
	printMap(map);
	return 1;
}

int main(int ac, char **av)
{
	if(ac == 1)
	{
		if(!bsq(NULL))
			return EXIT_FAILURE;
		return EXIT_SUCCESS;
	}
	for(int i = 1; i < ac; ++i)
	{
		bsq(av[i]);
	}
}
