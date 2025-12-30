#include "life.h"

int main(int ac, char **av)
{
	if(ac != 4)
		return EXIT_FAILURE;
	int w = atoi(av[1]);
	int h = atoi(av[2]);
	int i = atoi(av[3]);
	gameOfLife(w, h, i);
}
