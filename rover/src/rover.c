#include "rover.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fill_grid(int *grid, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if ((i * 2 + j * 2) % 3 == 0) {
                grid[i * m + j] = 1;
                printf("S");
            } else {
                grid[i * m + j] = 0;
                printf(".");
            }
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    char *mode = "memoize";

    if (argc > 2) {
        fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
        return 1;
    }

    if (argc == 2) {
        if (strcmp(argv[1], "--mode=recurse") == 0) {
            mode = "recurse";
        } else if (strcmp(argv[1], "--mode=memoize") == 0) {
            mode = "memoize";
        } else if (strcmp(argv[1], "--mode=dp") == 0) {
            mode = "dp";
        } else {
            fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp]\n");
            return 1;
        }
    }

    int n = 0, m = 0;
    printf("Δωσε μου τις διαστασεις που πρεπει να ψαξει το ρομποτ.Με n για γραμμες και m για στηλες.\n");
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m <= 0) {
        fprintf(stderr, "Input error!\n");
        return 1;
    }

    int total_size = n * m;
    printf("Το συνολικο μεγεθος της περιοχης ειναι: %d\n", total_size);

    int *grid = malloc((size_t)total_size * sizeof(int));
    if (grid == NULL) {
        fprintf(stderr, "Input error!\n");
        return 1;
    }

    fill_grid(grid, n, m);

    if (strcmp(mode, "recurse") == 0) {
        int result = solve_recurse(grid, n, m);
        printf("Maximum number of samples to pick up is: %d\n", result);
    } else if (strcmp(mode, "memoize") == 0) {
        solve_memoize(grid, n, m);
    } else if (strcmp(mode, "dp") == 0) {
     /*DP(grid, n, m); */
    }

    free(grid);
    return 0;
}