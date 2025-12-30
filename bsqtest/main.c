
#include "bsq.h"

int ft_strlen(char * str)
{
	int len = 0;
	while(str[len])len++;
	return len;
}

int is_number(char n)
{
	char *str_numbers = "0123456789";
	for(int i = 0; str_numbers[i]; ++i)
	{
		if(n == str_numbers[i])
			return 1;
	}
	return 0;
}

int check_firstline(t_map *map, int len)
{
	if(len != 7)
		return 0;
	for(int i = 0; map->first_line[i]; ++i)
	{
		if(i % 2 == 0 && map->first_line[i] == ' ')
			return 0;
		if(i % 2 == 1 && map->first_line[i] != ' ')
			return 0;
	}
	if(is_number(map->first_line[0]))
		map->nbr_line_map = map->first_line[0] - '0';
	map->empty_char = map->first_line[2];
	map->obstacle_char = map->first_line[4];
	map->full_char = map->first_line[6];
	if(map->empty_char == map->obstacle_char || map->empty_char == map->full_char || map->obstacle_char == map->full_char)
		return 0;
	// check_is_printable

	return 1;
}

void ft_strcpy(char *str, char *cpy)
{
	for(int i = 0; cpy[i]; ++i)
	{
		str[i] = cpy[i];
	}
	str[ft_strlen(cpy)] = '\0';
}

int fill_map(t_map *map)
{
	ssize_t read;
	size_t len = 0;
	char *line = NULL;
	int count = 0;
	if((read = getline(&line, &len, map->file)) == -1)
	{
		free(line);
		return 0;
	}
	else
	{
		line[read -1] = '\0';
		read--;
		map->first_line = line;
	}
	if(!check_firstline(map, (int)read))
		return 0;
	while((read = getline(&line, &len, map->file)) != -1)
	{
		if(read > 0 && line[read -1] == '\n')
		{
			line[read - 1] = '\0';
			read--;
		}
		char **tmp = realloc(map->maps, sizeof(char **) * (count + 1));
		if(!tmp)
		{
			// free(maps);
			return(free(line), 0);
		}
		map->maps = tmp;
		map->maps[count] = malloc(sizeof(char *) * ft_strlen(line) + 1);
		if(!map->maps[count])
		{
			// free(maps);
			return(free(line), 0);
		}
		ft_strcpy(map->maps[count], line);
		count++;
	}
	map->map_height = count;
	return 1;
}

int map_init(t_map *map, FILE *file)
{
	map->map_height = 0;
	map->map_width = 0;
	// map->file_name = file_name;
	map->first_line = NULL;
	// map->file = fopen( file_name, "r");
	// if(!map->file)
	// 	return 0;
	map->file = file;
	map->maps = malloc(sizeof(char **) * map->map_height);
	if(!map->maps)
		return 0;
	return 1;
}

void bsq(FILE *file)
{
	t_map map;
	if(!map_init(&map, file))
		return;
	if(!fill_map(&map))
		return;
	if(map.map_height != map.nbr_line_map)
		return;
	if (map.map_height < 1)
		return;
	printf("map->map_height = %d\n",map.map_height);
	printf("map.map_width = %d\n",map.map_width);
	printf("map->nbr_line_map = %d\n",map.nbr_line_map);
	printf("map->map_height = %d\n",map.map_height);
	map.map_width = ft_strlen(map.maps[0]);
	for(int i = 1; i < map.map_height; ++i)
	{
		if(map.map_width != ft_strlen(map.maps[i]))
			return;
		// printf("%s\n", map.maps[i]);
	}
}

int main(int ac, char **av)
{
	if(ac >= 2)
		for(int i = 1; i < ac; ++i)
		{
			FILE *file = fopen(av[i], "r");
			if(!file) continue;
			else bsq(file);
		}
	else
	{
		FILE *file = stdin;
		if(!file)
			return 0;
		bsq(file);

	}
		return 0;
}
