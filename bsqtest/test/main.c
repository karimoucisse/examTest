#include "bsq.h"

// === Main ===
int main(int argc, char **argv)
{
    if (argc == 1) {
        t_map *map = read_map(NULL);
        if (!map || !solve_bsq(map)) map_error();
        else print_map(map);
        free_map(map);
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        t_map *map = read_map(argv[i]);
        if (!map || !solve_bsq(map)) map_error();
        else print_map(map);
        if (i < argc - 1) fputc('\n', stdout);
        free_map(map);
    }
    return 0;
}
