void find_biggest_square(int **map, int rows, int cols, char **char_map, char full)
{
    int **dp = malloc(sizeof(int *) * rows);
    for (int i = 0; i < rows; i++)
        dp[i] = malloc(sizeof(int) * cols);

    int max_size = 0;
    int max_i = 0, max_j = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (map[i][j] == 0) {
                dp[i][j] = 0;
            } else if (i == 0 || j == 0) {
                dp[i][j] = 1;
            } else {
                dp[i][j] = 1 + ft_min3(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]);
            }

			if (dp[i][j] > max_size ||
				(dp[i][j] == max_size && i < max_i) ||
				(dp[i][j] == max_size && i == max_i && j < max_j))
			{
				max_size = dp[i][j];
				max_i = i;
				max_j = j;
			}

        }
    }

    // Remplissage du carré dans la carte originale
    for (int i = max_i - max_size + 1; i <= max_i; i++)
        for (int j = max_j - max_size + 1; j <= max_j; j++)
            char_map[i][j] = full;

    // Libération de la mémoire
    for (int i = 0; i < rows; i++)
        free(dp[i]);
    free(dp);
}
