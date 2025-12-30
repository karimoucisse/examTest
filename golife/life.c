#include "life.h"

char **initMap(int w, int h)
{
	char **map = calloc(h, sizeof(char *));

	if(!map)
		return NULL;
	for(int i = 0; i < h; ++i)
	{
		map[i] = calloc(w, sizeof(char));
		if(!map[i])
			return NULL;
		for (int j = 0; j < w; ++j)
		{
			map[i][j] = ' ';
		}
	}
	return map;
}

void printMap(t_map lst)
{
	for(int i = 0; i < lst.h; ++i)
	{
		for(int j = 0; j < lst.w; ++j)
		{
			putchar(lst.map[i][j]);
		}
		putchar('\n');
	}
}

void check(t_map *lst, int y, int x)
{
	if(x < 0 || x > lst->w)
		return;
	if(y < 0 || y > lst->h)
		return;
	lst->x = x;
	lst->y = y;
	if(lst->is_pen)
		lst->map[lst->y][lst->x] = '0';
}

void up(t_map *lst) //w
{
	check(lst, lst->y -1, lst->x);
}

void bottom(t_map *lst) //s
{
	check(lst, lst->y + 1, lst->x);
}

void left(t_map *lst) //a
{
	check(lst, lst->y, lst->x -1);
}

void right(t_map *lst) //d
{
	check(lst, lst->y, lst->x +1);
}

void pen(t_map *lst) //x
{
	lst->is_pen = !lst->is_pen ? 1 : 0;
	check(lst, lst->y, lst->x);
}

int fill_map(t_map *lst)
{
	char *buf;
	size_t len;
	while(read(0, buf, 1) > 0 && *buf != '\n')
	{
		switch (*buf)
		{
			case 'w':
				up(lst);
				break;
			case 's':
				bottom(lst);
				break;
			case 'a':
				left(lst);
				break;
			case 'd':
				right(lst);
				break;
			case 'x':
				pen(lst);
			break;
		}
	}
}

int countNeighbours(t_map *lst, int y, int x)
{
	int nx = 0;
	int ny = 0;
	int count = 0;
	for(int i = -1; i <= 1; ++i)
	{
		for(int j = -1; j <= 1; ++j)
		{
			if(i == 0 && j == 0) continue;
			nx = x + j;
			ny = y + i;
			if(nx >= 0 && nx < lst->w && ny >= 0 && ny < lst->h)
			{
				if(lst->map[ny][nx] == '0')
					count++;
			}
		}
	}
	return count;
}

void handlegame(t_map *lst)
{
	int count = 0;
	char **newgrid = initMap(lst->w, lst->h);
	for(int i = 0; i < lst->h; ++i)
	{
		for(int j = 0; j < lst->w; ++j)
		{
			count = countNeighbours(lst, i, j);
			if(lst->map[i][j] == '0' && (count < 2 || count > 3))
				newgrid[i][j] = ' ';
			else if(lst->map[i][j] == ' ' && count == 3)
				newgrid[i][j] = '0';
			else
				newgrid[i][j] = lst->map[i][j];
		}
	}
	lst->map = newgrid;
}

int gameOfLife(int w, int h, int it)
{
	t_map lst;
	lst.map = initMap(w, h);
	if(!lst.map)
		return 0;
	lst.h = h;
	lst.w = w;
	lst.it = it;
	lst.is_pen = 0;
	lst.x = 0;
	lst.y = 0;
	fill_map(&lst);
	for (int i = 0; i < it; i++)
	{
		handlegame(&lst);
	}
	printMap(lst);
}
