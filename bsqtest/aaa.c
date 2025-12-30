int min3(int a, int b, int c)
{
    int m = a < b ? a : b;
    return m < c ? m : c;
}


int solve_bsq(t_map *map)
{
    int **int_map = calloc(map->rows, sizeof(int *));
    if (!int_map) return 0;

    for (int i = 0; i < map->rows; ++i)
    {
        int_map[i] = calloc(map->cols, sizeof(int));
        if (!int_map[i]) return 0;
    }

    int max = 0;
    int max_i = 0;
    int max_j = 0;

    for (int i = 0; i < map->rows; i++)
    {
        for (int j = 0; j < map->cols; j++)
        {
            if (map->data[i][j] == map->empty)
            {
                if (i == 0 || j == 0)
                    int_map[i][j] = 1;
                else
                {
                    int_map[i][j] = 1 + min3(
                        int_map[i - 1][j],
                        int_map[i][j - 1],
                        int_map[i - 1][j - 1]
                    );
                }

                if (int_map[i][j] > max)
                {
                    max = int_map[i][j];
                    max_i = i;
                    max_j = j;
                }
            }
            else
                int_map[i][j] = 0;
        }
    }

    // Remplissage du carré maximal avec l'obstacle "plein"
    for (int i = max_i; i > max_i - max; i--)
        for (int j = max_j; j > max_j - max; j--)
            map->data[i][j] = map->full;

    // Free
    for (int i = 0; i < map->rows; i++)
        free(int_map[i]);
    free(int_map);

    return 1;
}

