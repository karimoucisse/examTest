#include "bsq.h"

// === Affichage d'erreur ===
void map_error(void)
{
    fprintf(stderr, "map error\n");
}

// === Libère la mémoire ===
void free_map(t_map *map)
{
    if (!map) return;
    for (int i = 0; i < map->rows; i++)
        free(map->data[i]);
    free(map->data);
    free(map);
}

// === Vérifie la validité de la carte ===
int check_map_validity(t_map *map)
{
    if (!map || map->rows <= 0)
        return 0;

    // Caractères identiques
    if (map->empty == map->obstacle || map->empty == map->full || map->obstacle == map->full)
        return 0;

    // Taille minimale
    if (map->cols <= 0)
        return 0;

    // Vérification du contenu et des longueurs
    for (int i = 0; i < map->rows; i++) {
        if ((int)strlen(map->data[i]) != map->cols)
            return 0;
        for (int j = 0; j < map->cols; j++) {
            char c = map->data[i][j];
            if (c != map->empty && c != map->obstacle)
                return 0;
        }
    }

    return 1;
}

// === Lecture de la carte ===
t_map *read_map(const char *filename)
{
    FILE *file = filename ? fopen(filename, "r") : stdin;
    if (!file)
        return NULL;

    t_map *map = calloc(1, sizeof(t_map));
    if (!map)
        return NULL;

    char *line = NULL;
    size_t len = 0;

    // Lecture de la 1ère ligne : nombre lignes + symboles
    if (getline(&line, &len, file) == -1) {
        free(map);
        return NULL;
    }

    if (sscanf(line, "%d %c %c %c", &map->rows, &map->empty, &map->obstacle, &map->full) != 4) {
        free(line);
        free(map);
        return NULL;
    }

    // Allocation du tableau
    map->data = calloc(map->rows, sizeof(char *));
    if (!map->data) {
        free(line);
        free(map);
        return NULL;
    }

    // Lecture du contenu de la carte
    int row = 0;
    ssize_t read;
    while ((read = getline(&line, &len, file)) != -1 && row < map->rows)
    {
        if (line[read - 1] == '\n')
            line[read - 1] = '\0';
        if (row == 0)
            map->cols = strlen(line);
        map->data[row] = strdup(line);
        row++;
    }

    free(line);
    if (filename) fclose(file);

    // Vérifie que toutes les lignes ont été lues
    if (row != map->rows) {
        free_map(map);
        return NULL;
    }

    // Validation de la carte
    if (!check_map_validity(map)) {
        free_map(map);
        return NULL;
    }

    return map;
}

// === Algorithme BSQ (programmation dynamique) ===
int solve_bsq(t_map *map)
{
    int **dp = calloc(map->rows, sizeof(int *));
    if (!dp) return 0;
    for (int i = 0; i < map->rows; i++)
        dp[i] = calloc(map->cols, sizeof(int));

    int max = 0, max_i = 0, max_j = 0;

    for (int i = 0; i < map->rows; i++) {
        for (int j = 0; j < map->cols; j++) {
            if (map->data[i][j] == map->empty) {
                if (i == 0 || j == 0)
                    dp[i][j] = 1;
                else {
                    int min = dp[i-1][j];
                    if (dp[i][j-1] < min) min = dp[i][j-1];
                    if (dp[i-1][j-1] < min) min = dp[i-1][j-1];
                    dp[i][j] = 1 + min;
                }

                if (dp[i][j] > max) {
                    max = dp[i][j];
                    max_i = i;
                    max_j = j;
                }
            }
        }
    }

    // Remplissage du plus grand carré
    for (int i = max_i; i > max_i - max; i--)
        for (int j = max_j; j > max_j - max; j--)
            map->data[i][j] = map->full;

    for (int i = 0; i < map->rows; i++)
        free(dp[i]);
    free(dp);
    return 1;
}

// === Affichage de la carte ===
void print_map(t_map *map)
{
    for (int i = 0; i < map->rows; i++)
        fputs(map->data[i], stdout), fputc('\n', stdout);
}


